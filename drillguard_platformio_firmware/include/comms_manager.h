#pragma once
#include <WiFi.h>
#include "config.h"
#include "types.h"

struct HostCommand {
    bool hasCommand = false;
    bool ping = false;
    bool calibrateZero = false;
    bool resetCycles = false;
    bool hasStateOverride = false;
    MachineCondition stateOverride = MachineCondition::HEALTHY;
    bool hasBaselineMs = false;
    float baselineMs = 0.0f;
};

class CommsManager {
public:
    void begin();
    void sendTelemetry(const SystemState& state, MachineCondition activeCond);
    HostCommand pollCommands(uint32_t nowMs);
    bool isHostConnected(uint32_t nowMs) const;

private:
    WiFiClient _tcpClient;
    uint32_t   _lastHostRxMs = 0;
    uint32_t   _lastWifiRetryMs = 0;
    char       _rxBuf[128] = {0};
    uint8_t    _rxLen = 0;

    void handleLine(const char* line, HostCommand& cmd);
    void maintainWifi(uint32_t nowMs);
};
