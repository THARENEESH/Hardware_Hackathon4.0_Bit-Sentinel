#pragma once
#include "config.h"
#include "types.h"

class LocalAlerts {
public:
    void begin();
    MachineCondition evaluateLocalCondition(const SystemState& state) const;
    void update(uint32_t nowMs, MachineCondition activeCondition);
    void selfTestChirp();

private:
    bool _blinkState = false;
    uint32_t _lastToggleMs = 0;

    void setOutputs(bool greenOn, bool redOn, bool buzzerOn);
};
