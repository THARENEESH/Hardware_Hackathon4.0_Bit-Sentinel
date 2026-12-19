#include "cycle_detector.h"
#include <math.h>

void CycleDetector::begin() {
    if (ENABLE_IR_CYCLE_SENSOR) {
        pinMode(PIN_IR_CYCLE, INPUT_PULLUP);
        // Check if an FC-51 sensor pulls line cleanly or is floating;
        // FC-51 idles HIGH (when no obstacle) and goes LOW when target is in front.
        // We assume IR2 is actively wired only if user connects GPIO6;
        // if GPIO6 stays pulled-up HIGH and never triggers, load_proxy remains safe backup.
        _ir2Present = true;
    } else {
        _ir2Present = false;
    }
    _phase = Phase::IDLE;
    _stats.source = _ir2Present ? "ir2_or_load" : "load_proxy";
}

bool CycleDetector::readIr2Active() {
    if (!ENABLE_IR_CYCLE_SENSOR) return false;
    int val = digitalRead(PIN_IR_CYCLE);
    return IR_CYCLE_ACTIVE_LOW ? (val == LOW) : (val == HIGH);
}

void CycleDetector::setBaselineMs(float baselineMs) {
    if (baselineMs > 50.0f) {
        _stats.baselineCycleMs = baselineMs;
        if (_stats.lastCycleMs > 0) {
            _stats.pctIncrease = ((static_cast<float>(_stats.lastCycleMs) - baselineMs) / baselineMs) * 100.0f;
        }
    }
}

void CycleDetector::resetStats() {
    _stats.cycleCount = 0;
    _stats.lastCycleMs = 0;
    _stats.avgCycleMs = 0.0f;
    _stats.pctIncrease = 0.0f;
    _stats.cycleStdMs = 0.0f;
    _stats.newCycleCompleted = false;
    _meanMs = 0.0;
    _m2Ms = 0.0;
}

void CycleDetector::recordCompletedCycle(uint32_t durationMs) {
    if (durationMs < CYCLE_MIN_VALID_MS || durationMs > CYCLE_MAX_VALID_MS) {
        return; // Reject contact bounce or stuck-sensor timeout
    }

    _stats.cycleCount++;
    _stats.lastCycleMs = durationMs;
    _stats.newCycleCompleted = true;

    // Online mean & standard deviation (Welford)
    double x = static_cast<double>(durationMs);
    double delta = x - _meanMs;
    _meanMs += delta / static_cast<double>(_stats.cycleCount);
    double delta2 = x - _meanMs;
    _m2Ms += delta * delta2;

    _stats.avgCycleMs = static_cast<float>(_meanMs);
    _stats.cycleStdMs = (_stats.cycleCount > 1)
        ? static_cast<float>(sqrt(_m2Ms / static_cast<double>(_stats.cycleCount - 1)))
        : 0.0f;

    // Establish initial baseline from first 3 valid cycles if not externally set
    if (_stats.baselineCycleMs <= 1.0f && _stats.cycleCount >= 3) {
        _stats.baselineCycleMs = _stats.avgCycleMs;
    }
    if (_stats.baselineCycleMs > 1.0f) {
        _stats.pctIncrease = ((static_cast<float>(durationMs) - _stats.baselineCycleMs) / _stats.baselineCycleMs) * 100.0f;
    }
}

void CycleDetector::update(uint32_t nowMs, float currentAmps, float idleAmps, float spindleRpm) {
    // 1. Debounce optional IR2 sensor on GPIO6
    bool rawIr2 = readIr2Active();
    if (rawIr2 != _rawPrevIr2) {
        _rawPrevIr2 = rawIr2;
        _lastDebounceMs = nowMs;
    } else if ((nowMs - _lastDebounceMs) >= CYCLE_DEBOUNCE_MS) {
        _debouncedIr2Active = rawIr2;
    }

    // 2. Hybrid detection: IR2 plunge trigger OR motor load envelope while spindle spins
    bool ir2Trigger = _ir2Present && _debouncedIr2Active;
    bool spindleSpinning = (spindleRpm >= SPINDLE_ACTIVE_MIN_RPM) || (currentAmps > idleAmps + 0.12f);
    float deltaA = currentAmps - idleAmps;

    if (_phase == Phase::IDLE) {
        bool startByLoad = spindleSpinning && (deltaA >= LOAD_CYCLE_START_DELTA_A);
        if (ir2Trigger) {
            _phase = Phase::DRILLING;
            _cycleStartMs = nowMs;
            _stats.inCycle = true;
            _stats.source = "ir2";
        } else if (startByLoad) {
            _phase = Phase::DRILLING;
            _cycleStartMs = nowMs;
            _stats.inCycle = true;
            _stats.source = "load_proxy";
        }
        _stats.activeDurationMs = 0;
    } else {
        _stats.activeDurationMs = nowMs - _cycleStartMs;
        bool endByIr2 = (strcmp(_stats.source, "ir2") == 0) && !_debouncedIr2Active;
        bool endByLoad = (strcmp(_stats.source, "load_proxy") == 0) && (deltaA <= LOAD_CYCLE_END_DELTA_A);
        bool timeout = (_stats.activeDurationMs > CYCLE_MAX_VALID_MS);

        if (endByIr2 || endByLoad || timeout) {
            _phase = Phase::IDLE;
            _stats.inCycle = false;
            if (!timeout) {
                recordCompletedCycle(_stats.activeDurationMs);
            }
            _stats.activeDurationMs = 0;
        }
    }
}
