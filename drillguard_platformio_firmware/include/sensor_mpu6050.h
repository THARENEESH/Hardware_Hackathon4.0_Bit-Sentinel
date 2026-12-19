#pragma once
#include <Wire.h>
#include "config.h"
#include "types.h"

class SensorMPU6050 {
public:
    bool begin(TwoWire& wire = Wire);
    // Call at SAMPLE_INTERVAL_US (200 Hz); returns true when a full window is ready
    bool sampleTick();
    VibrationStats getStats() const { return _stats; }
    bool isConnected() const { return _connected; }
    void attemptReconnect();

private:
    TwoWire* _wire = nullptr;
    bool     _connected = false;
    uint8_t  _consecutiveErrors = 0;

    float    _bufMag[WINDOW_SAMPLES] = {0};
    uint16_t _idx = 0;
    float    _lastAxG = 0.0f;
    float    _lastAyG = 0.0f;
    float    _lastAzG = 0.0f;

    VibrationStats _stats;

    bool writeReg(uint8_t reg, uint8_t val);
    bool readAccelRaw(int16_t& ax, int16_t& ay, int16_t& az);
    void computeWindowFeatures();
};
