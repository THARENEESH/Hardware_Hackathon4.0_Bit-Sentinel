/* Portable DrillGuard analysis; a single processing task owns each context. */
#ifndef DRILLGUARD_H
#define DRILLGUARD_H
#include <stdbool.h>
#include <stdint.h>
#include "app_config.h"
typedef enum { DG_HEALTHY, DG_WARN, DG_ABNORMAL } dg_state_t;
typedef struct {
    uint32_t time_ms;
    float acceleration_g[3];
    float gpio_mv;
    float rpm;
    bool mpu_valid;
    bool adc_valid;
    bool ir2_low;
    bool timing_valid;
} dg_sample_t;
typedef struct {
    float vibration_rms_g, vibration_peak_g, vibration_variance_g2;
    float dominant_hz, spectral_energy_g2;
    float current_average_a, current_peak_a, current_rms_a, current_variance_a2;
    float rpm, zero_gpio_mv;
    uint32_t cycles, cycle_ms;
    bool valid, zero_ready, cycle_event, uses_ir2, baseline_ready;
    dg_state_t state;
} dg_result_t;
typedef struct {
    dg_sample_t window[APP_WINDOW_SIZE];
    uint32_t count, hop, previous_ms, zero_count, debounce_ms, cycle_start_ms;
    uint32_t baseline_start_ms, baseline_duration_ms, baseline_windows;
    float zero_sum, zero_min, zero_max, idle_a;
    float baseline_sum, baseline_rms_g;
    bool has_time, raw_low, stable_low, cycle_active, ir_candidate, baseline_active;
    dg_state_t requested_state;
    dg_result_t result;
} dg_context_t;
/** @brief Initializes an exclusively owned context, beginning stopped-spindle zero calibration.
 * @param[out] context Caller-owned storage; NULL is ignored. No resources allocated.
 */
void dg_init(dg_context_t *context);
/** @brief Consumes one timestamped sample and updates decisions; bounded CPU work, no I/O.
 * @param[in,out] context Initialized, exclusively owned context; NULL is ignored.
 * @param[in] sample Borrowed sample; NULL is ignored. Milliseconds wrap modulo 2^32;
 * successive samples must be less than 2^31 ms apart. Invalid samples reset the window.
 */
void dg_feed(dg_context_t *context, const dg_sample_t *sample);
/** @brief Applies an exact newline-stripped command, without bypassing safety arbitration.
 * @param[in,out] context Initialized context, exclusively owned by caller.
 * @param[in] command Borrowed NUL-terminated string, at most APP_COMMAND_BYTES-1 bytes.
 * @param[in] now_ms Current modulo-2^32 millisecond time.
 * @return Static borrowed acknowledgment or rejection text. NULL inputs return invalid_command.
 */
const char *dg_command(dg_context_t *context, const char *command, uint32_t now_ms);
#endif
