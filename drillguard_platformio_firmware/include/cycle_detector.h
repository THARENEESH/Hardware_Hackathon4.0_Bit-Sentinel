#pragma once
#include "config.h"
#include "types.h"

class CycleDetector {
public:
    void begin();
    void update(uint32_t nowMs, float currentAmps, float idleAmps, float spindleRpm);
    void setBaselineMs(float baselineMs);
    void resetStats();
    void clearNewCycleFlag() { _stats.newCycleCompleted = false; }
    CycleStats getStats() const { return _stats; }

private:
    enum class Phase : uint8_t {
        IDLE = 0,
        DRILLING = 1
    };

    Phase    _phase = Phase::IDLE;
    bool     _ir2Present = false;
    uint32_t _cycleStartMs = 0;
    uint32_t _lastDebounceMs = 0;
    bool     _debouncedIr2Active = false;
    bool     _rawPrevIr2 = false;

    // Running cycle statistics (Welford's online variance)
    double   _meanMs = 0.0;
    double   _m2Ms = 0.0;
    CycleStats _stats;

    bool readIr2Active();
    void recordCompletedCycle(uint32_t durationMs);
};
