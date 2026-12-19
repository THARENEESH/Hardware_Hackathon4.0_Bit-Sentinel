#include "comms_manager.h"
#include <string.h>
#include <stdlib.h>

void CommsManager::begin() {
    Serial.begin(115200);
    if (ENABLE_WIFI_STREAM) {
        WiFi.mode(WIFI_STA);
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }
}

void CommsManager::maintainWifi(uint32_t nowMs) {
    if (!ENABLE_WIFI_STREAM) return;
    if (WiFi.status() == WL_CONNECTED && !_tcpClient.connected()) {
        if ((nowMs - _lastWifiRetryMs) >= 3000) {
            _lastWifiRetryMs = nowMs;
            _tcpClient.connect(HOST_TCP_IP, HOST_TCP_PORT);
        }
    }
}

bool CommsManager::isHostConnected(uint32_t nowMs) const {
    if (_lastHostRxMs == 0) return false;
    return (nowMs - _lastHostRxMs) <= HOST_LINK_TIMEOUT_MS;
}

void CommsManager::sendTelemetry(const SystemState& state, MachineCondition activeCond) {
    char json[640];
    int n = snprintf(
        json,
        sizeof(json),
        "{\"ts_ms\":%lu,\"local_state\":\"%s\",\"active_state\":\"%s\","
        "\"vib_ok\":%s,\"vib_rms\":%.4f,\"vib_peak\":%.4f,\"vib_var\":%.5f,"
        "\"vib_freq_hz\":%.2f,\"vib_energy\":%.4f,\"ax\":%.3f,\"ay\":%.3f,\"az\":%.3f,"
        "\"curr_ok\":%s,\"curr_avg\":%.4f,\"curr_peak\":%.4f,\"curr_rms\":%.4f,\"curr_var\":%.5f,\"curr_mv\":%.1f,"
        "\"rpm\":%.1f,\"rpm_pulses\":%lu,"
        "\"in_cycle\":%s,\"cycle_done\":%s,\"cycle_count\":%lu,\"cycle_ms\":%lu,"
        "\"cycle_avg_ms\":%.1f,\"cycle_base_ms\":%.1f,\"cycle_pct\":%.2f,\"cycle_std_ms\":%.1f,"
        "\"cycle_src\":\"%s\"}\n",
        static_cast<unsigned long>(state.timestampMs),
        conditionToStr(state.localCondition),
        conditionToStr(activeCond),
        state.vib.ok ? "true" : "false",
        state.vib.rmsG,
        state.vib.peakG,
        state.vib.varianceG2,
        state.vib.dominantFreqHz,
        state.vib.spectralEnergy,
        state.vib.axG,
        state.vib.ayG,
        state.vib.azG,
        state.curr.ok ? "true" : "false",
        state.curr.avgA,
        state.curr.peakA,
        state.curr.rmsA,
        state.curr.varianceA2,
        state.curr.rawPinMv,
        state.rpm.rpm,
        static_cast<unsigned long>(state.rpm.totalPulses),
        state.cycle.inCycle ? "true" : "false",
        state.cycle.newCycleCompleted ? "true" : "false",
        static_cast<unsigned long>(state.cycle.cycleCount),
        static_cast<unsigned long>(state.cycle.lastCycleMs),
        state.cycle.avgCycleMs,
        state.cycle.baselineCycleMs,
        state.cycle.pctIncrease,
        state.cycle.cycleStdMs,
        state.cycle.source
    );

    if (n > 0) {
        Serial.write(reinterpret_cast<const uint8_t*>(json), static_cast<size_t>(n));
        if (ENABLE_WIFI_STREAM && _tcpClient.connected()) {
            _tcpClient.write(reinterpret_cast<const uint8_t*>(json), static_cast<size_t>(n));
        }
    }
}

void CommsManager::handleLine(const char* line, HostCommand& cmd) {
    cmd.hasCommand = true;
    if (strcmp(line, "PING") == 0) {
        cmd.ping = true;
    } else if (strcmp(line, "CAL_ZERO") == 0) {
        cmd.calibrateZero = true;
    } else if (strcmp(line, "RESET_CYCLES") == 0) {
        cmd.resetCycles = true;
    } else if (strncmp(line, "SET_STATE:", 10) == 0) {
        const char* s = line + 10;
        cmd.hasStateOverride = true;
        if (strcmp(s, "HEALTHY") == 0) {
            cmd.stateOverride = MachineCondition::HEALTHY;
        } else if (strcmp(s, "WARN") == 0 || strcmp(s, "POSSIBLE DRILL WEAR") == 0) {
            cmd.stateOverride = MachineCondition::POSSIBLE_WEAR;
        } else if (strcmp(s, "ABNORMAL") == 0 || strcmp(s, "ABNORMAL OPERATION") == 0) {
            cmd.stateOverride = MachineCondition::ABNORMAL;
        }
    } else if (strncmp(line, "SET_BASELINE:", 13) == 0) {
        cmd.hasBaselineMs = true;
        cmd.baselineMs = strtof(line + 13, nullptr);
    }
}

HostCommand CommsManager::pollCommands(uint32_t nowMs) {
    maintainWifi(nowMs);
    HostCommand cmd;

    auto readStream = [&](Stream& stream) {
        while (stream.available() > 0) {
            char c = static_cast<char>(stream.read());
            _lastHostRxMs = nowMs;
            if (c == '\n' || c == '\r') {
                if (_rxLen > 0) {
                    _rxBuf[_rxLen] = '\0';
                    handleLine(_rxBuf, cmd);
                    _rxLen = 0;
                }
            } else if (_rxLen < sizeof(_rxBuf) - 1) {
                _rxBuf[_rxLen++] = c;
            }
        }
    };

    readStream(Serial);
    if (ENABLE_WIFI_STREAM && _tcpClient.connected()) {
        readStream(_tcpClient);
    }

    return cmd;
}
