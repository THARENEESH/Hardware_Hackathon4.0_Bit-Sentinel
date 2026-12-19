#pragma once
#include <Arduino.h>

enum class MachineCondition : uint8_t {
    HEALTHY = 0,
    POSSIBLE_WEAR = 1,
    ABNORMAL = 2,
    SENSOR_FAULT = 3
};

inline const char* conditionToStr(MachineCondition c) {
    switch (c) {
        case MachineCondition::HEALTHY:       return "HEALTHY";
        case MachineCondition::POSSIBLE_WEAR: return "POSSIBLE DRILL WEAR";
        case MachineCondition::ABNORMAL:      return "ABNORMAL OPERATION";
        case MachineCondition::SENSOR_FAULT:  return "SENSOR FAULT";
        default:                              return "UNKNOWN";
    }
}

struct VibrationStats {
    bool  ok = false;
    float rmsG = 0.0f;
    float peakG = 0.0f;
    float varianceG2 = 0.0f;
    float dominantFreqHz = 0.0f;
    float spectralEnergy = 0.0f;
    float axG = 0.0f;
    float ayG = 0.0f;
    float azG = 0.0f;
};

struct CurrentStats {
    bool  ok = false;
    float avgA = 0.0f;
    float peakA = 0.0f;
    float rmsA = 0.0f;
    float varianceA2 = 0.0f;
    float zeroOffsetMv = 1250.0f;
    float rawPinMv = 0.0f;
};

struct RpmStats {
    bool     ok = true;
    float    rpm = 0.0f;
    uint32_t totalPulses = 0;
    uint32_t lastPulseAgeMs = 0;
};

struct CycleStats {
    bool        inCycle = false;
    bool        newCycleCompleted = false;
    uint32_t    cycleCount = 0;
    uint32_t    activeDurationMs = 0;
    uint32_t    lastCycleMs = 0;
    float       avgCycleMs = 0.0f;
    float       baselineCycleMs = 0.0f;
    float       pctIncrease = 0.0f;
    float       cycleStdMs = 0.0f;
    const char* source = "load_proxy"; // "ir2" or "load_proxy"
};

struct SystemState {
    uint32_t         timestampMs = 0;
    MachineCondition localCondition = MachineCondition::HEALTHY;
    MachineCondition mlCondition = MachineCondition::HEALTHY;
    bool             hasMlOverride = false;
    bool             hostConnected = false;
    VibrationStats   vib;
    CurrentStats     curr;
    RpmStats         rpm;
    CycleStats       cycle;
};
