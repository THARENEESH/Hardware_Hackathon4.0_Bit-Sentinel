/* Portable signal features and machine state; no SDK or shared mutable ownership. */
#include "drillguard.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

static const float dg_pi = 3.14159265358979323846F;

/* Restart calibration without discarding lifetime cycle counts. */
static void dg_zero_begin(dg_context_t *context)
{
    context->zero_count = 0U;
    context->zero_sum = 0.0F;
    context->zero_min = INFINITY;
    context->zero_max = -INFINITY;
    context->result.zero_ready = false;
    context->result.valid = false;
    context->count = 0U;
    context->baseline_active = false;
    context->result.baseline_ready = false;
}

void dg_init(dg_context_t *context)
{
    if (context == NULL) { return; }
    memset(context, 0, sizeof(*context));
    context->result.state = DG_ABNORMAL;
    dg_zero_begin(context);
}

/* Mean-remove each acceleration axis, then sum axis powers to avoid orientation bias. */
static void dg_features(dg_context_t *context)
{
    float means[3] = {0};
    float current_mean = 0.0F;
    float ac[3][APP_WINDOW_SIZE];
    float vibration_power = 0.0F, current_power = 0.0F;
    float peak = 0.0F, current_peak = 0.0F;
    float hann_power = 0.0F, best_power = 0.0F, spectral_sum = 0.0F;
    uint32_t best_bin = 0U;
    dg_result_t *result = &context->result;
    for (uint32_t n = 0U; n < APP_WINDOW_SIZE; ++n) {
        for (uint32_t axis = 0U; axis < 3U; ++axis) {
            means[axis] += context->window[n].acceleration_g[axis] / (float)APP_WINDOW_SIZE;
        }
        current_mean += APP_DIVIDER_RATIO * (context->window[n].gpio_mv - result->zero_gpio_mv)
                        / APP_ACS_MV_PER_A / (float)APP_WINDOW_SIZE;
    }
    for (uint32_t n = 0U; n < APP_WINDOW_SIZE; ++n) {
        float magnitude2 = 0.0F;
        float current = APP_DIVIDER_RATIO * (context->window[n].gpio_mv - result->zero_gpio_mv) / APP_ACS_MV_PER_A;
        for (uint32_t axis = 0U; axis < 3U; ++axis) {
            ac[axis][n] = context->window[n].acceleration_g[axis] - means[axis];
            magnitude2 += ac[axis][n] * ac[axis][n];
        }
        vibration_power += magnitude2 / (float)APP_WINDOW_SIZE;
        peak = fmaxf(peak, sqrtf(magnitude2));
        current_power += current * current / (float)APP_WINDOW_SIZE;
        current_peak = fmaxf(current_peak, fabsf(current));
        float hann = 0.5F - 0.5F * cosf(2.0F * dg_pi * (float)n / (float)(APP_WINDOW_SIZE - 1U));
        hann_power += hann * hann;
    }
    /* Bounded direct DFT: 64 points, bins 1..32; no dynamic FFT workspace/dependency. */
    for (uint32_t bin = 1U; bin <= APP_WINDOW_SIZE / 2U; ++bin) {
        float power = 0.0F;
        for (uint32_t axis = 0U; axis < 3U; ++axis) {
            float real = 0.0F, imaginary = 0.0F;
            for (uint32_t n = 0U; n < APP_WINDOW_SIZE; ++n) {
                float hann = 0.5F - 0.5F * cosf(2.0F * dg_pi * (float)n / (float)(APP_WINDOW_SIZE - 1U));
                float phase = 2.0F * dg_pi * (float)(bin * n) / (float)APP_WINDOW_SIZE;
                real += ac[axis][n] * hann * cosf(phase);
                imaginary -= ac[axis][n] * hann * sinf(phase);
            }
            power += real * real + imaginary * imaginary;
        }
        float weight = (bin == APP_WINDOW_SIZE / 2U) ? 1.0F : 2.0F;
        spectral_sum += weight * power;
        if (power > best_power) { best_power = power; best_bin = bin; }
    }
    result->vibration_variance_g2 = vibration_power;
    result->vibration_rms_g = sqrtf(vibration_power);
    result->vibration_peak_g = peak;
    result->dominant_hz = (float)(best_bin * APP_SAMPLE_HZ) / (float)APP_WINDOW_SIZE;
    result->spectral_energy_g2 = spectral_sum / ((float)APP_WINDOW_SIZE * hann_power);
    result->current_average_a = current_mean;
    result->current_peak_a = current_peak;
    result->current_rms_a = sqrtf(current_power);
    result->current_variance_a2 = fmaxf(0.0F, current_power - current_mean * current_mean);
    result->valid = true;
}

/* Complete only qualified low/high pairs; ambiguous optional input remains load proxy. */
static void dg_cycle(dg_context_t *context, const dg_sample_t *sample, float current_a)
{
    dg_result_t *result = &context->result;
    if (sample->ir2_low != context->raw_low) {
        context->raw_low = sample->ir2_low;
        context->debounce_ms = sample->time_ms;
    }
    if ((uint32_t)(sample->time_ms - context->debounce_ms) >= APP_CYCLE_DEBOUNCE_MS &&
        context->stable_low != context->raw_low) {
        context->stable_low = context->raw_low;
        if (context->stable_low) {
            context->ir_candidate = true;
            context->cycle_start_ms = sample->time_ms;
            if (result->uses_ir2) { context->cycle_active = true; }
        } else if (context->ir_candidate) {
            uint32_t duration = sample->time_ms - context->cycle_start_ms;
            context->ir_candidate = false;
            if (duration >= APP_CYCLE_MIN_MS) {
                result->uses_ir2 = true;
                result->cycles++;
                result->cycle_ms = duration;
                result->cycle_event = true;
                context->cycle_active = false;
            }
        }
    }
    if (!result->uses_ir2 && !context->ir_candidate) {
        if (!context->cycle_active && sample->rpm > APP_LOAD_RPM_MIN && current_a > context->idle_a + APP_LOAD_ON_A) {
            context->cycle_active = true;
            context->cycle_start_ms = sample->time_ms;
        } else if (context->cycle_active && (current_a < context->idle_a + APP_LOAD_OFF_A || sample->rpm <= APP_LOAD_RPM_MIN)) {
            uint32_t duration = sample->time_ms - context->cycle_start_ms;
            context->cycle_active = false;
            if (duration >= APP_CYCLE_MIN_MS && sample->rpm > APP_LOAD_RPM_MIN) {
                result->cycles++;
                result->cycle_ms = duration;
                result->cycle_event = true;
            }
        }
    }
}

void dg_feed(dg_context_t *context, const dg_sample_t *sample)
{
    if (context == NULL || sample == NULL) { return; }
    dg_result_t *result = &context->result;
    result->cycle_event = false;
    result->rpm = sample->rpm;
    bool finite = isfinite(sample->gpio_mv) && isfinite(sample->rpm);
    for (uint32_t axis = 0U; axis < 3U; ++axis) { finite = finite && isfinite(sample->acceleration_g[axis]); }
    bool contiguous = !context->has_time || (uint32_t)(sample->time_ms - context->previous_ms) <= 7U;
    context->has_time = true;
    context->previous_ms = sample->time_ms;
    if (!finite || !sample->adc_valid || !sample->mpu_valid || !sample->timing_valid || !contiguous ||
        sample->gpio_mv < (float)APP_ADC_MIN_MV || sample->gpio_mv > (float)APP_ADC_MAX_MV) {
        result->valid = false;
        result->state = DG_ABNORMAL;
        context->count = 0U;
        context->cycle_active = false;
        context->ir_candidate = false;
        if (!result->zero_ready) { dg_zero_begin(context); }
        if (context->baseline_active) { context->baseline_active = false; result->baseline_ready = false; }
        return;
    }
    if (!result->zero_ready) {
        if (sample->rpm > 0.0F || sample->ir2_low || sample->gpio_mv < APP_ZERO_MIN_MV || sample->gpio_mv > APP_ZERO_MAX_MV) {
            dg_zero_begin(context);
        } else {
            context->zero_min = fminf(context->zero_min, sample->gpio_mv);
            context->zero_max = fmaxf(context->zero_max, sample->gpio_mv);
            context->zero_sum += sample->gpio_mv;
            context->zero_count++;
            if (context->zero_max - context->zero_min > APP_ZERO_SPREAD_MV) { dg_zero_begin(context); }
            else if (context->zero_count >= APP_ZERO_SAMPLES) {
                result->zero_gpio_mv = context->zero_sum / (float)context->zero_count;
                result->zero_ready = true;
            }
        }
        result->state = DG_ABNORMAL;
        return;
    }
    float current = APP_DIVIDER_RATIO * (sample->gpio_mv - result->zero_gpio_mv) / APP_ACS_MV_PER_A;
    dg_cycle(context, sample, current);
    context->window[context->count++] = *sample;
    if (context->count == APP_WINDOW_SIZE) {
        dg_features(context);
        memmove(context->window, context->window + APP_WINDOW_HOP,
                (APP_WINDOW_SIZE - APP_WINDOW_HOP) * sizeof(context->window[0]));
        context->count -= APP_WINDOW_HOP;
        if (context->baseline_active) {
            context->baseline_sum += result->vibration_rms_g;
            context->baseline_windows++;
            if ((uint32_t)(sample->time_ms - context->baseline_start_ms) >= context->baseline_duration_ms) {
                context->baseline_rms_g = context->baseline_sum / (float)context->baseline_windows;
                result->baseline_ready = true;
                context->baseline_active = false;
            }
        }
    }
    result->state = context->requested_state;
    if (!result->valid || fabsf(current) >= APP_CURRENT_CRITICAL_A || result->vibration_rms_g >= APP_VIB_CRITICAL_G ||
        result->vibration_peak_g >= APP_PEAK_CRITICAL_G) { result->state = DG_ABNORMAL; }
    else if (result->state < DG_WARN && (result->current_peak_a >= APP_CURRENT_WARN_A ||
             result->vibration_rms_g >= APP_VIB_WARN_G || result->vibration_peak_g >= APP_PEAK_WARN_G ||
             (result->baseline_ready && result->vibration_rms_g > fmaxf(APP_VIB_WARN_G, context->baseline_rms_g * APP_BASELINE_RATIO)))) {
        result->state = DG_WARN;
    }
}

const char *dg_command(dg_context_t *context, const char *command, uint32_t now_ms)
{
    if (context == NULL || command == NULL) { return "invalid_command"; }
    if (strcmp(command, "PING") == 0) { return "PONG"; }
    if (strcmp(command, "RESET_CYCLES") == 0) { context->result.cycles = 0U; return "cycles_reset"; }
    if (strcmp(command, "CAL_ZERO") == 0) {
        if (context->result.rpm != 0.0F || context->stable_low) { return "not_idle"; }
        dg_zero_begin(context); return "zero_started";
    }
    if (strcmp(command, "SET_STATE:HEALTHY") == 0) { context->requested_state = DG_HEALTHY; return "state_requested"; }
    if (strcmp(command, "SET_STATE:WARN") == 0) { context->requested_state = DG_WARN; return "state_requested"; }
    if (strcmp(command, "SET_STATE:ABNORMAL") == 0) { context->requested_state = DG_ABNORMAL; return "state_requested"; }
    if (strncmp(command, "SET_BASELINE:", 13U) == 0) {
        uint32_t duration = 0U;
        const char *digits = command + 13U;
        if (*digits == '\0') { return "invalid_duration"; }
        for (size_t n = 0U; digits[n] != '\0'; ++n) {
            if (digits[n] < '0' || digits[n] > '9' || duration > APP_BASELINE_MAX_MS / 10U) { return "invalid_duration"; }
            duration = duration * 10U + (uint32_t)(digits[n] - '0');
            if (duration > APP_BASELINE_MAX_MS) { return "invalid_duration"; }
        }
        if (duration < APP_BASELINE_MIN_MS) { return "invalid_duration"; }
        if (!context->result.valid) { return "not_ready"; }
        context->baseline_start_ms = now_ms;
        context->baseline_duration_ms = duration;
        context->baseline_windows = 0U;
        context->baseline_sum = 0.0F;
        context->baseline_active = true;
        context->result.baseline_ready = false;
        return "baseline_started";
    }
    return "unknown_command";
}
