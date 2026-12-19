#pragma once
#include "config.h"
#include "types.h"

class SensorCurrent {
public:
    void begin();
    // Reads one ADC sample; returns true when WINDOW_SAMPLES are accumulated
    bool sampleTick();
    bool calibrateZero(uint16_t numSamples = 128);
    CurrentStats getStats() const { return _stats; }
    float getInstantaneousAmps() const { return _lastInstantA; }
    float getIdleBaselineAmps() const { return _idleBaselineA; }
    void updateIdleBaseline(float amps);

private:
    float    _zeroOffsetMv = ACS712_DEFAULT_ZERO_MV;
    float    _idleBaselineA = 0.0f;
    float    _lastInstantA = 0.0f;
    float    _bufA[WINDOW_SAMPLES] = {0};
    uint16_t _idx = 0;
    CurrentStats _stats;

    float readPinMilliVolts();
    float mvToAmps(float pinMv) const;
};
