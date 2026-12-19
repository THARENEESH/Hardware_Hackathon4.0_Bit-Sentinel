#include "sensor_current.h"
#include <math.h>

void SensorCurrent::begin() {
    analogReadResolution(12);
    analogSetPinAttenuation(PIN_CURRENT_ADC, ADC_11db);
    pinMode(PIN_CURRENT_ADC, INPUT);
    _idx = 0;
    calibrateZero(128);
}

float SensorCurrent::readPinMilliVolts() {
    // Average 4 rapid conversions to suppress ADC switching noise
    uint32_t sum = 0;
    for (int i = 0; i < 4; ++i) {
        sum += analogReadMilliVolts(PIN_CURRENT_ADC);
    }
    return static_cast<float>(sum) * 0.25f;
}

float SensorCurrent::mvToAmps(float pinMv) const {
    // ACS712 Vout = 2.0 * V_GPIO1 (10k/10k divider)
    float sensorDeltaV = ((pinMv - _zeroOffsetMv) * CURRENT_DIVIDER_RATIO) / 1000.0f;
    return fabsf(sensorDeltaV / ACS712_SENSITIVITY_V_PER_A);
}

bool SensorCurrent::calibrateZero(uint16_t numSamples) {
    float sumMv = 0.0f;
    for (uint16_t i = 0; i < numSamples; ++i) {
        sumMv += readPinMilliVolts();
        delayMicroseconds(500);
    }
    float avgMv = sumMv / static_cast<float>(numSamples);
    _stats.rawPinMv = avgMv;

    if (avgMv < ACS712_FAULT_LOW_MV || avgMv > ACS712_FAULT_HIGH_MV) {
        _stats.ok = false;
        _zeroOffsetMv = ACS712_DEFAULT_ZERO_MV;
        _stats.zeroOffsetMv = _zeroOffsetMv;
        return false;
    }

    _zeroOffsetMv = avgMv;
    _stats.zeroOffsetMv = _zeroOffsetMv;
    _stats.ok = true;
    _idleBaselineA = 0.0f;
    return true;
}

void SensorCurrent::updateIdleBaseline(float amps) {
    // Exponential moving average when spindle is idle/no-load
    if (_idleBaselineA <= 0.001f) {
        _idleBaselineA = amps;
    } else {
        _idleBaselineA = 0.95f * _idleBaselineA + 0.05f * amps;
    }
}

bool SensorCurrent::sampleTick() {
    float pinMv = readPinMilliVolts();
    _stats.rawPinMv = pinMv;

    if (pinMv < ACS712_FAULT_LOW_MV || pinMv > ACS712_FAULT_HIGH_MV) {
        _stats.ok = false;
        return false;
    }
    _stats.ok = true;

    float amps = mvToAmps(pinMv);
    _lastInstantA = amps;
    _bufA[_idx++] = amps;

    if (_idx >= WINDOW_SAMPLES) {
        _idx = 0;
        float sum = 0.0f;
        float sumSq = 0.0f;
        float peak = 0.0f;
        for (uint16_t i = 0; i < WINDOW_SAMPLES; ++i) {
            float v = _bufA[i];
            sum += v;
            sumSq += v * v;
            if (v > peak) peak = v;
        }
        float avg = sum / static_cast<float>(WINDOW_SAMPLES);
        float rms = sqrtf(sumSq / static_cast<float>(WINDOW_SAMPLES));

        float varSum = 0.0f;
        for (uint16_t i = 0; i < WINDOW_SAMPLES; ++i) {
            float d = _bufA[i] - avg;
            varSum += d * d;
        }

        _stats.avgA = avg;
        _stats.peakA = peak;
        _stats.rmsA = rms;
        _stats.varianceA2 = varSum / static_cast<float>(WINDOW_SAMPLES);
        _stats.zeroOffsetMv = _zeroOffsetMv;
        return true;
    }
    return false;
}
