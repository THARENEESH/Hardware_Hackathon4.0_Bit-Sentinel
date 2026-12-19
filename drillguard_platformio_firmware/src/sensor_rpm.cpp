#include "sensor_rpm.h"

namespace {
volatile uint32_t g_pulseCount = 0;
volatile uint32_t g_lastEdgeUs = 0;
volatile uint32_t g_lastPeriodUs = 0;
portMUX_TYPE      g_rpmMux = portMUX_INITIALIZER_UNLOCKED;
}

void IRAM_ATTR SensorRPM::isrHandler() {
    uint32_t nowUs = micros();
    uint32_t dt = nowUs - g_lastEdgeUs;
    if (dt >= RPM_GLITCH_US) {
        g_lastPeriodUs = dt;
        g_lastEdgeUs = nowUs;
        g_pulseCount++;
    }
}

void SensorRPM::begin() {
    pinMode(PIN_IR_RPM, INPUT_PULLUP);
    int edgeMode = IR_RPM_ACTIVE_LOW ? FALLING : RISING;
    attachInterrupt(digitalPinToInterrupt(PIN_IR_RPM), isrHandler, edgeMode);
    _lastCalcMs = millis();
}

void SensorRPM::update(uint32_t nowMs) {
    uint32_t pulses = 0;
    uint32_t lastEdgeUs = 0;
    uint32_t lastPeriodUs = 0;

    portENTER_CRITICAL(&g_rpmMux);
    pulses = g_pulseCount;
    lastEdgeUs = g_lastEdgeUs;
    lastPeriodUs = g_lastPeriodUs;
    portEXIT_CRITICAL(&g_rpmMux);

    uint32_t nowUs = micros();
    uint32_t pulseAgeMs = (lastEdgeUs == 0) ? RPM_TIMEOUT_MS : ((nowUs - lastEdgeUs) / 1000UL);

    float instantRpm = 0.0f;
    if (pulseAgeMs >= RPM_TIMEOUT_MS || pulses == 0) {
        instantRpm = 0.0f;
        _smoothedRpm = 0.0f;
    } else {
        uint32_t dtMs = nowMs - _lastCalcMs;
        uint32_t dPulses = pulses - _lastPulseCount;
        if (dtMs >= 200 && dPulses >= 2) {
            float revs = static_cast<float>(dPulses) / static_cast<float>(PULSES_PER_REV);
            instantRpm = (revs * 60000.0f) / static_cast<float>(dtMs);
            _lastCalcMs = nowMs;
            _lastPulseCount = pulses;
        } else if (lastPeriodUs > 0) {
            // Instant period-based estimate for low RPM responsiveness
            instantRpm = 60000000.0f / (static_cast<float>(lastPeriodUs) * static_cast<float>(PULSES_PER_REV));
        }

        if (instantRpm > 0.0f) {
            _smoothedRpm = (_smoothedRpm <= 1.0f) ? instantRpm : (0.70f * _smoothedRpm + 0.30f * instantRpm);
        }
    }

    _stats.ok = true;
    _stats.rpm = _smoothedRpm;
    _stats.totalPulses = pulses;
    _stats.lastPulseAgeMs = pulseAgeMs;
}
