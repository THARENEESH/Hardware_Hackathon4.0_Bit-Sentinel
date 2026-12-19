#pragma once
#include "config.h"
#include "types.h"

class SensorRPM {
public:
    void begin();
    void update(uint32_t nowMs);
    RpmStats getStats() const { return _stats; }

private:
    RpmStats _stats;
    uint32_t _lastCalcMs = 0;
    uint32_t _lastPulseCount = 0;
    float    _smoothedRpm = 0.0f;

    static void IRAM_ATTR isrHandler();
};
