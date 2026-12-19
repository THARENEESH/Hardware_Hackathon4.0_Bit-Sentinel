#include "local_alerts.h"

void LocalAlerts::begin() {
    pinMode(PIN_LED_GREEN, OUTPUT);
    pinMode(PIN_LED_RED, OUTPUT);
    pinMode(PIN_BUZZER_NPN, OUTPUT);
    setOutputs(false, false, false);
}

void LocalAlerts::setOutputs(bool greenOn, bool redOn, bool buzzerOn) {
    digitalWrite(PIN_LED_GREEN, greenOn ? HIGH : LOW);
    digitalWrite(PIN_LED_RED, redOn ? HIGH : LOW);
    digitalWrite(PIN_BUZZER_NPN, buzzerOn ? HIGH : LOW);
}

void LocalAlerts::selfTestChirp() {
    setOutputs(true, false, true);
    delay(70);
    setOutputs(true, false, false);
}

MachineCondition LocalAlerts::evaluateLocalCondition(const SystemState& state) const {
    if (!state.vib.ok || !state.curr.ok) {
        return MachineCondition::SENSOR_FAULT;
    }

    // Critical local safety thresholds (immediate protection regardless of laptop link)
    if (state.vib.rmsG >= LOCAL_VIB_CRIT_G ||
        state.curr.peakA >= LOCAL_CURR_CRIT_A ||
        (state.cycle.baselineCycleMs > 1.0f && state.cycle.pctIncrease >= LOCAL_CYCLE_CRIT_PCT)) {
        return MachineCondition::ABNORMAL;
    }

    // Warning thresholds
    if (state.vib.rmsG >= LOCAL_VIB_WARN_G ||
        state.curr.avgA >= LOCAL_CURR_WARN_A ||
        (state.cycle.baselineCycleMs > 1.0f && state.cycle.pctIncrease >= LOCAL_CYCLE_WARN_PCT)) {
        return MachineCondition::POSSIBLE_WEAR;
    }

    return MachineCondition::HEALTHY;
}

void LocalAlerts::update(uint32_t nowMs, MachineCondition activeCondition) {
    switch (activeCondition) {
        case MachineCondition::HEALTHY:
            setOutputs(true, false, false);
            break;

        case MachineCondition::POSSIBLE_WEAR:
            // Slow blink Red LED + brief chirp every 2s (500ms cadence)
            if ((nowMs - _lastToggleMs) >= 500) {
                _lastToggleMs = nowMs;
                _blinkState = !_blinkState;
            }
            setOutputs(false, _blinkState, false);
            break;

        case MachineCondition::ABNORMAL:
            // Fast alternating Red LED + pulsing critical buzzer (200ms cadence)
            if ((nowMs - _lastToggleMs) >= 200) {
                _lastToggleMs = nowMs;
                _blinkState = !_blinkState;
            }
            setOutputs(false, true, _blinkState);
            break;

        case MachineCondition::SENSOR_FAULT:
            // Double-indicator fast fault blink without continuous buzzer annoyance
            if ((nowMs - _lastToggleMs) >= 250) {
                _lastToggleMs = nowMs;
                _blinkState = !_blinkState;
            }
            setOutputs(_blinkState, !_blinkState, false);
            break;
    }
}
