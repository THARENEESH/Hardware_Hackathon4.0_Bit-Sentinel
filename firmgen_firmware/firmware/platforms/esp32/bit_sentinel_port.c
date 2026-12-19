/* Motion runtime: one acquisition task owns I2C and display; ISR owns pulse
 * timestamps under a spinlock. UART consumes copied snapshots from a queue. */
#include "drillguard_port.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "motion_metrics.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "app_config.h"
#include "board.h"
#include "driver/i2c_master.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

enum
{
    OLED_WIDTH = 128,
    OLED_PAGES = 8,
    OLED_GLYPH_WIDTH = 5,
    OLED_CHARACTER_PITCH = 6,
    OLED_DATA_CHUNK = 32,
    OLED_DATA_CONTROL = 0x40
};

typedef struct
{
    char character;
    uint8_t columns[OLED_GLYPH_WIDTH];
} oled_glyph_t;

static const char *TAG = "drillguard";
static bool has_started;
static uint8_t framebuffer[OLED_WIDTH * OLED_PAGES];
/* Column-major 5x7 glyphs, bit zero at the top; only the requested alphabet. */
static const oled_glyph_t glyphs[] = {
    {' ', {0x00U, 0x00U, 0x00U, 0x00U, 0x00U}},
    {'-', {0x08U, 0x08U, 0x08U, 0x08U, 0x08U}},
    {'.', {0x00U, 0x60U, 0x60U, 0x00U, 0x00U}},
    {'0', {0x3EU, 0x51U, 0x49U, 0x45U, 0x3EU}},
    {'1', {0x00U, 0x42U, 0x7FU, 0x40U, 0x00U}},
    {'4', {0x18U, 0x14U, 0x12U, 0x7FU, 0x10U}},
    {'5', {0x27U, 0x45U, 0x45U, 0x45U, 0x39U}},
    {'6', {0x3CU, 0x4AU, 0x49U, 0x49U, 0x30U}},
    {'7', {0x01U, 0x71U, 0x09U, 0x05U, 0x03U}},
    {'8', {0x36U, 0x49U, 0x49U, 0x49U, 0x36U}},
    {'9', {0x06U, 0x49U, 0x49U, 0x29U, 0x1EU}},
    {'V', {0x1FU, 0x20U, 0x40U, 0x20U, 0x1FU}},
    {'M', {0x7FU, 0x02U, 0x0CU, 0x02U, 0x7FU}},
    {'2', {0x42U, 0x61U, 0x51U, 0x49U, 0x46U}},
    {'3', {0x21U, 0x41U, 0x45U, 0x4BU, 0x31U}},
    {'A', {0x7EU, 0x11U, 0x11U, 0x11U, 0x7EU}},
    {'D', {0x7FU, 0x41U, 0x41U, 0x22U, 0x1CU}},
    {'E', {0x7FU, 0x49U, 0x49U, 0x49U, 0x41U}},
    {'G', {0x3EU, 0x41U, 0x49U, 0x49U, 0x7AU}},
    {'I', {0x00U, 0x41U, 0x7FU, 0x41U, 0x00U}},
    {'K', {0x7FU, 0x08U, 0x14U, 0x22U, 0x41U}},
    {'L', {0x7FU, 0x40U, 0x40U, 0x40U, 0x40U}},
    {'N', {0x7FU, 0x02U, 0x0CU, 0x10U, 0x7FU}},
    {'O', {0x3EU, 0x41U, 0x41U, 0x41U, 0x3EU}},
    {'P', {0x7FU, 0x09U, 0x09U, 0x09U, 0x06U}},
    {'R', {0x7FU, 0x09U, 0x19U, 0x29U, 0x46U}},
    {'S', {0x46U, 0x49U, 0x49U, 0x49U, 0x31U}},
    {'U', {0x3FU, 0x40U, 0x40U, 0x40U, 0x3FU}},
    {'W', {0x3FU, 0x40U, 0x38U, 0x40U, 0x3FU}}
};

/* Reject unsupported text or coordinates rather than writing outside the frame. */
static bool oled_draw_line(const char *text, size_t page)
{
    if (text == NULL || page >= OLED_PAGES)
    {
        return false;
    }
    const size_t length = strlen(text);
    if (length == 0U || length > OLED_WIDTH / OLED_CHARACTER_PITCH)
    {
        return false;
    }
    const size_t width = length * OLED_CHARACTER_PITCH - 1U;
    const size_t left = (OLED_WIDTH - width) / 2U;
    for (size_t character = 0U; character < length; ++character)
    {
        const oled_glyph_t *glyph = NULL;
        for (size_t index = 0U; index < sizeof(glyphs) / sizeof(glyphs[0]); ++index)
        {
            if (glyphs[index].character == text[character])
            {
                glyph = &glyphs[index];
                break;
            }
        }
        if (glyph == NULL)
        {
            return false;
        }
        memcpy(&framebuffer[page * OLED_WIDTH + left + character * OLED_CHARACTER_PITCH],
            glyph->columns, sizeof(glyph->columns));
    }
    return true;
}


/* Single-owner I2C runtime; report queue isolates UART backpressure. */
typedef struct
{
    float acceleration[3], gyro[3], vibration, rpm;
    bool valid, vibration_valid, rpm_valid, ir_ready, oled_ready, saturated;
} motion_snapshot_t;
static QueueHandle_t reports;
static TaskHandle_t acquisition;
static portMUX_TYPE pulse_lock = portMUX_INITIALIZER_UNLOCKED;
static uint64_t last_pulse;
static uint32_t periods[4], period_count, period_index;
static bool pulse_seen;

/* Minimal falling-edge handler. Four bounded periods are shared under the lock. */
static void motion_pulse(void *argument)
{
    (void)argument;
    const uint64_t now = (uint64_t)esp_timer_get_time();
    portENTER_CRITICAL_ISR(&pulse_lock);
    const uint64_t elapsed = now - last_pulse;
    if (!pulse_seen || elapsed >= APP_RPM_GLITCH_US)
    {
        if (pulse_seen && elapsed < APP_RPM_TIMEOUT_US)
        {
            periods[period_index] = (uint32_t)elapsed;
            period_index = (period_index + 1U) % 4U;
            if (period_count < 4U)
            {
                period_count++;
            }
        }
        else
        {
            period_count = 0U;
            period_index = 0U;
        }
        last_pulse = now;
        pulse_seen = true;
    }
    portEXIT_CRITICAL_ISR(&pulse_lock);
}

/* Snapshot pulse periods before performing floating-point work. */
static void motion_rpm(motion_snapshot_t *snapshot)
{
    uint32_t sum = 0U, count;
    portENTER_CRITICAL(&pulse_lock);
    const uint64_t now = (uint64_t)esp_timer_get_time();
    const bool stopped = pulse_seen && now - last_pulse >= APP_RPM_TIMEOUT_US;
    count = stopped ? 0U : period_count;
    for (uint32_t index = 0U; index < count; ++index)
    {
        sum += periods[index];
    }
    portEXIT_CRITICAL(&pulse_lock);
    snapshot->rpm_valid = snapshot->ir_ready && (stopped || count > 0U);
    snapshot->rpm = !snapshot->rpm_valid ? NAN : (sum == 0U ? 0.0F :
        60000000.0F * (float)count / ((float)sum * (float)APP_PULSES_PER_REV));
}

/* Timer task only signals; synchronous I2C remains in the acquisition task. */
static void motion_tick(void *argument)
{
    (void)argument;
    xTaskNotifyGive(acquisition);
}

/* Explicit signed conversion from sensor big-endian two's complement. */
static int32_t motion_signed(const uint8_t *bytes)
{
    const uint32_t bits = ((uint32_t)bytes[0] << 8U) | bytes[1];
    return bits >= 32768U ? (int32_t)bits - 65536 : (int32_t)bits;
}

/* One register transaction per recovery tick: ID, PLL, filter, divider, ranges. */
static esp_err_t motion_configure(i2c_master_dev_handle_t device, unsigned int step)
{
    static const uint8_t registers[] = {0x6BU, 0x1AU, 0x19U, 0x1BU, 0x1CU};
    static const uint8_t values[] = {0x01U, 0x03U, 0x09U, 0x10U, 0x10U};
    if (step == 0U)
    {
        const uint8_t reg = 0x75U;
        uint8_t identity = 0U;
        const esp_err_t error = i2c_master_transmit_receive(device, &reg, 1U,
            &identity, 1U, APP_I2C_TIMEOUT_MS);
        if (error != ESP_OK)
        {
            return error;
        }
        return identity == 0x68U ? ESP_OK : ESP_ERR_INVALID_RESPONSE;
    }
    if (step > sizeof(registers))
    {
        return ESP_ERR_INVALID_ARG;
    }
    const uint8_t packet[] = {registers[step - 1U], values[step - 1U]};
    return i2c_master_transmit(device, packet, sizeof(packet), APP_I2C_TIMEOUT_MS);
}

/* UART has its own task so a slow console cannot delay acquisition. */
static void motion_publish(void *argument)
{
    (void)argument;
    motion_snapshot_t snapshot;
    for (;;)
    {
        if (xQueueReceive(reports, &snapshot, portMAX_DELAY) == pdTRUE)
        {
            ESP_LOGI(TAG, "IR=%d RPM=%.1f rpm_valid=%d MPU=%d OLED=%d saturated=%d accel_g=[%.3f,%.3f,%.3f] gyro_dps=[%.2f,%.2f,%.2f] vibration_g_rms=%.4f vib_valid=%d",
                snapshot.ir_ready, (double)snapshot.rpm, snapshot.rpm_valid,
                snapshot.valid, snapshot.oled_ready, snapshot.saturated,
                (double)snapshot.acceleration[0], (double)snapshot.acceleration[1],
                (double)snapshot.acceleration[2], (double)snapshot.gyro[0],
                (double)snapshot.gyro[1], (double)snapshot.gyro[2],
                (double)snapshot.vibration, snapshot.vibration_valid);
        }
    }
}

/* Bounded formatted lines fit the 128-column panel. */
static bool motion_frame(const motion_snapshot_t *snapshot)
{
    char rpm[22], vibration[22];
    const int r = snapshot->rpm_valid ? snprintf(rpm, sizeof(rpm), "RPM %.0f", (double)snapshot->rpm) :
        snprintf(rpm, sizeof(rpm), "RPM --");
    const int v = snapshot->vibration_valid ? snprintf(vibration, sizeof(vibration), "V %.3f G RMS", (double)snapshot->vibration) :
        snprintf(vibration, sizeof(vibration), "V -- G RMS");
    memset(framebuffer, 0, sizeof(framebuffer));
    return r > 0 && (size_t)r < sizeof(rpm) && v > 0 && (size_t)v < sizeof(vibration) &&
        oled_draw_line("DRILLGUARD", 0U) && oled_draw_line(rpm, 2U) &&
        oled_draw_line(vibration, 4U) && oled_draw_line(snapshot->valid ? "MPU OK" : "MPU ERROR", 6U);
}

/* Continuous runtime owns its handles until reset. Device failures are independent. */
static void motion_run(void *argument)
{
    (void)argument;
    motion_snapshot_t snapshot = {0};
    motion_window_t window = {0};
    const gpio_config_t input = {.pin_bit_mask = 1ULL << BOARD_RPM_GPIO,
        .mode = GPIO_MODE_INPUT, .pull_up_en = GPIO_PULLUP_ENABLE, .intr_type = GPIO_INTR_NEGEDGE};
    esp_err_t error = gpio_config(&input);
    if (error == ESP_OK)
    {
        error = gpio_install_isr_service(0);
        if (error == ESP_OK || error == ESP_ERR_INVALID_STATE)
        {
            error = gpio_isr_handler_add(BOARD_RPM_GPIO, motion_pulse, NULL);
        }
    }
    snapshot.ir_ready = error == ESP_OK;
    ESP_LOGI(TAG, "IR setup: %s", esp_err_to_name(error));
    i2c_master_bus_handle_t bus = NULL;
    i2c_master_dev_handle_t mpu = NULL, oled = NULL;
    const i2c_master_bus_config_t config = {.i2c_port = I2C_NUM_0,
        .sda_io_num = BOARD_I2C_SDA_GPIO, .scl_io_num = BOARD_I2C_SCL_GPIO,
        .clk_source = I2C_CLK_SRC_DEFAULT, .glitch_ignore_cnt = APP_I2C_GLITCH_CYCLES,
        .flags.enable_internal_pullup = true};
    error = i2c_new_master_bus(&config, &bus);
    if (error == ESP_OK)
    {
        i2c_device_config_t device = {.dev_addr_length = I2C_ADDR_BIT_LEN_7,
            .device_address = APP_MPU_ADDRESS, .scl_speed_hz = APP_I2C_FREQ_HZ};
        error = i2c_master_bus_add_device(bus, &device, &mpu);
        if (error != ESP_OK)
        {
            ESP_LOGE(TAG, "MPU registration: %s", esp_err_to_name(error));
        }
        device.device_address = APP_OLED_ADDRESS;
        error = i2c_master_bus_add_device(bus, &device, &oled);
    }
    if (error != ESP_OK)
    {
        ESP_LOGE(TAG, "I2C/OLED setup: %s; IR/UART continue", esp_err_to_name(error));
    }
    vTaskDelay(pdMS_TO_TICKS(APP_OLED_POWER_SETTLE_MS));
    esp_timer_handle_t timer = NULL;
    const esp_timer_create_args_t timer_config = {.callback = motion_tick,
        .name = "motion100", .skip_unhandled_events = true};
    error = esp_timer_create(&timer_config, &timer);
    if (error == ESP_OK)
    {
        error = esp_timer_start_periodic(timer, APP_MOTION_SAMPLE_US);
    }
    if (error != ESP_OK)
    {
        ESP_LOGE(TAG, "Timer startup failed: %s; reset required", esp_err_to_name(error));
        for (;;)
        {
            vTaskDelay(pdMS_TO_TICKS(APP_MOTION_REPORT_MS));
        }
    }
    unsigned int mpu_step = 0U;
    bool mpu_ready = false, oled_ready = false, oled_probed = false;
    uint32_t mpu_retry = 0U, oled_retry = 0U, reported = 0U;
    uint64_t previous = 0U;
    size_t offset = sizeof(framebuffer);
    bool addressed = false, enabled = false;
    static const uint8_t initialize[] = {0x00U, 0xAEU, 0xD5U, 0x80U,
        0xA8U, 0x3FU, 0xD3U, 0x00U, 0x40U, 0x8DU, 0x14U, 0x20U,
        0x00U, 0xA1U, 0xC8U, 0xDAU, 0x12U, 0x81U, 0x7FU, 0xD9U,
        0xF1U, 0xDBU, 0x40U, 0xA4U, 0xA6U, 0x2EU};
    for (;;)
    {
        const uint32_t notifications = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        const uint64_t now = (uint64_t)esp_timer_get_time();
        const uint32_t now_ms = (uint32_t)(now / 1000U);
        motion_rpm(&snapshot);
        snapshot.valid = false;
        snapshot.saturated = false;
        for (size_t axis = 0U; axis < 3U; ++axis)
        {
            snapshot.acceleration[axis] = NAN;
            snapshot.gyro[axis] = NAN;
        }
        if (notifications != 1U || (previous != 0U && now - previous > APP_MOTION_MAX_GAP_US))
        {
            motion_window_reset(&window);
            snapshot.vibration_valid = false;
        }
        previous = now;
        if (mpu_ready)
        {
            const uint8_t reg = 0x3AU;
            uint8_t bytes[15];
            /* INT_STATUS then accel/temp/gyro. Temperature bytes are discarded. */
            error = i2c_master_transmit_receive(mpu, &reg, 1U, bytes, sizeof(bytes), APP_I2C_TIMEOUT_MS);
            if (error == ESP_OK && (bytes[0] & 1U) != 0U)
            {
                bool saturated = false;
                for (size_t axis = 0U; axis < 3U; ++axis)
                {
                    const int32_t a = motion_signed(&bytes[1U + axis * 2U]);
                    const int32_t g = motion_signed(&bytes[9U + axis * 2U]);
                    snapshot.acceleration[axis] = (float)a / 4096.0F;
                    snapshot.gyro[axis] = (float)g / 32.8F;
                    saturated = saturated || a <= -32760 || a >= 32760 || g <= -32760 || g >= 32760;
                }
                snapshot.valid = true;
                snapshot.saturated = saturated;
                if (saturated)
                {
                    motion_window_reset(&window);
                    snapshot.vibration_valid = false;
                }
                else if (motion_window_add(&window, snapshot.acceleration, APP_MOTION_WINDOW_SAMPLES, &snapshot.vibration))
                {
                    snapshot.vibration_valid = true;
                }
            }
            else
            {
                motion_window_reset(&window);
                snapshot.vibration_valid = false;
                if (error != ESP_OK)
                {
                    ESP_LOGW(TAG, "MPU read failed: %s", esp_err_to_name(error));
                    mpu_ready = false;
                    mpu_step = 0U;
                    mpu_retry = now_ms;
                }
            }
        }
        if (!snapshot.vibration_valid)
        {
            snapshot.vibration = NAN;
        }
        if ((uint32_t)(now_ms - reported) >= APP_MOTION_REPORT_MS)
        {
            reported = now_ms;
            snapshot.oled_ready = oled_ready;
            if (xQueueOverwrite(reports, &snapshot) != pdPASS)
            {
                ESP_LOGE(TAG, "Report queue failed");
            }
            if (oled_ready && offset >= sizeof(framebuffer) && motion_frame(&snapshot))
            {
                offset = 0U;
                addressed = false;
            }
        }
        /* At 100 kHz a 33-byte packet takes about 3.1 ms; prioritize MPU reads. */
        if ((uint64_t)esp_timer_get_time() - now > 4000U)
        {
            continue;
        }
        if (mpu != NULL && !mpu_ready && (mpu_step > 0U ||
            (uint32_t)(now_ms - mpu_retry) >= APP_MOTION_RECOVERY_MS))
        {
            error = motion_configure(mpu, mpu_step);
            if (error == ESP_OK)
            {
                mpu_step++;
                if (mpu_step == 6U)
                {
                    mpu_ready = true;
                    ESP_LOGI(TAG, "MPU6050 ready 100Hz +/-8g +/-1000dps");
                }
            }
            else
            {
                ESP_LOGW(TAG, "MPU identity/config step=%u failed: %s", mpu_step, esp_err_to_name(error));
                mpu_step = 0U;
                mpu_retry = now_ms;
            }
        }
        else if (oled != NULL && !oled_ready && (uint32_t)(now_ms - oled_retry) >= APP_MOTION_RECOVERY_MS)
        {
            error = oled_probed ? i2c_master_transmit(oled, initialize, sizeof(initialize), APP_I2C_TIMEOUT_MS) :
                i2c_master_probe(bus, APP_OLED_ADDRESS, APP_I2C_TIMEOUT_MS);
            if (error == ESP_OK)
            {
                if (oled_probed)
                {
                    oled_ready = true;
                    enabled = false;
                    offset = sizeof(framebuffer);
                    ESP_LOGI(TAG, "OLED initialized at 0x3C");
                }
                oled_probed = true;
            }
            else
            {
                ESP_LOGW(TAG, "OLED probe/init: %s", esp_err_to_name(error));
                oled_retry = now_ms;
                oled_probed = false;
            }
        }
        else if (oled_ready && offset < sizeof(framebuffer))
        {
            static const uint8_t address[] = {0x00U, 0x21U, 0x00U, 0x7FU, 0x22U, 0x00U, 0x07U};
            if (!addressed)
            {
                error = i2c_master_transmit(oled, address, sizeof(address), APP_I2C_TIMEOUT_MS);
                addressed = error == ESP_OK;
            }
            else
            {
                uint8_t packet[OLED_DATA_CHUNK + 1U] = {OLED_DATA_CONTROL};
                memcpy(&packet[1], &framebuffer[offset], OLED_DATA_CHUNK);
                error = i2c_master_transmit(oled, packet, sizeof(packet), APP_I2C_TIMEOUT_MS);
                if (error == ESP_OK)
                {
                    offset += OLED_DATA_CHUNK;
                }
            }
            if (error != ESP_OK)
            {
                oled_ready = false;
                oled_probed = false;
                oled_retry = now_ms;
                ESP_LOGW(TAG, "OLED upload: %s", esp_err_to_name(error));
            }
        }
        else if (oled_ready && !enabled)
        {
            static const uint8_t enable[] = {0x00U, 0xAFU};
            error = i2c_master_transmit(oled, enable, sizeof(enable), APP_I2C_TIMEOUT_MS);
            enabled = error == ESP_OK;
            if (!enabled)
            {
                oled_ready = false;
                oled_probed = false;
                oled_retry = now_ms;
                ESP_LOGW(TAG, "OLED enable: %s", esp_err_to_name(error));
            }
        }
    }
}

void drillguard_port_start(void)
{
    if (has_started)
    {
        return;
    }
    has_started = true;
    reports = xQueueCreate(1U, sizeof(motion_snapshot_t));
    if (reports == NULL)
    {
        ESP_LOGE(TAG, "Report allocation failed; reset required");
        return;
    }
    TaskHandle_t publisher = NULL;
    if (xTaskCreate(motion_publish, "motion_uart", APP_MOTION_STACK_BYTES, NULL,
        APP_REPORT_TASK_PRIORITY, &publisher) != pdPASS)
    {
        vQueueDelete(reports);
        ESP_LOGE(TAG, "UART task allocation failed; reset required");
        return;
    }
    if (xTaskCreate(motion_run, "motion_io", APP_MOTION_STACK_BYTES, NULL,
        APP_MOTION_TASK_PRIORITY, &acquisition) != pdPASS)
    {
        vTaskDelete(publisher);
        vQueueDelete(reports);
        ESP_LOGE(TAG, "Acquisition allocation failed; reset required");
    }
}
