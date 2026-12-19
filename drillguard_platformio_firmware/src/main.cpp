#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "types.h"
#include "sensor_mpu6050.h"
#include "sensor_current.h"
#include "sensor_rpm.h"
#include "cycle_detector.h"
#include "local_alerts.h"
#include "oled_display.h"
#include "comms_manager.h"

namespace {
SensorMPU6050 g_mpu;
SensorCurrent g_curr;
SensorRPM     g_rpm;
CycleDetector g_cycle;
LocalAlerts   g_alerts;
OledDisplay   g_oled;
CommsManager  g_comms;
SystemState   g_state;

uint32_t g_lastSampleUs     = 0;
uint32_t g_lastTelemetryMs  = 0;
uint32_t g_lastOledMs       = 0;
uint32_t g_lastI2cRetryMs   = 0;

MachineCondition resolveActiveCondition(const SystemState& s) {
    // Hardware sensor faults and critical local limits always take priority
    if (s.localCondition == MachineCondition::SENSOR_FAULT ||
        s.localCondition == MachineCondition::ABNORMAL) {
        return s.localCondition;
    }
    if (s.hostConnected && s.hasMlOverride) {
        // Combine local warning and ML prediction conservatively (worst-of-two)
        return (static_cast<uint8_t>(s.mlCondition) > static_cast<uint8_t>(s.localCondition))
            ? s.mlCondition
            : s.localCondition;
    }
    return s.localCondition;
}
} // namespace

void setup() {
    g_comms.begin();
    g_alerts.begin();

    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, I2C_CLOCK_HZ);
    Wire.setTimeOut(25); // Prevent I2C bus lockups from hanging sensor loop

    g_oled.begin(Wire);
    g_mpu.begin(Wire);
    g_curr.begin();
    g_rpm.begin();
    g_cycle.begin();

    g_alerts.selfTestChirp();

    g_lastSampleUs = micros();
    g_lastTelemetryMs = millis();
    g_lastOledMs = millis();
}

void loop() {
    uint32_t nowUs = micros();
    uint32_t nowMs = millis();

    // 1. High-rate deterministic sampling (200 Hz)
    if ((nowUs - g_lastSampleUs) >= SAMPLE_INTERVAL_US) {
        g_lastSampleUs += SAMPLE_INTERVAL_US;
        // Guard against drift after long pause
        if ((nowUs - g_lastSampleUs) > (SAMPLE_INTERVAL_US * 4)) {
            g_lastSampleUs = nowUs;
        }

        if (g_mpu.sampleTick()) {
            g_state.vib = g_mpu.getStats();
        }
        if (g_curr.sampleTick()) {
            g_state.curr = g_curr.getStats();
            if (!g_cycle.getStats().inCycle && g_state.curr.ok) {
                g_curr.updateIdleBaseline(g_state.curr.avgA);
            }
        }
    }

    // 2. RPM & Cycle-time state machine update
    g_rpm.update(nowMs);
    g_state.rpm = g_rpm.getStats();

    g_cycle.update(
        nowMs,
        g_curr.getInstantaneousAmps(),
        g_curr.getIdleBaselineAmps(),
        g_state.rpm.rpm
    );
    g_state.cycle = g_cycle.getStats();

    // 3. Poll laptop commands (non-blocking)
    HostCommand cmd = g_comms.pollCommands(nowMs);
    if (cmd.calibrateZero) {
        g_curr.calibrateZero(128);
    }
    if (cmd.resetCycles) {
        g_cycle.resetStats();
    }
    if (cmd.hasBaselineMs) {
        g_cycle.setBaselineMs(cmd.baselineMs);
    }
    if (cmd.hasStateOverride) {
        g_state.hasMlOverride = true;
        g_state.mlCondition = cmd.stateOverride;
    }

    g_state.timestampMs = nowMs;
    g_state.hostConnected = g_comms.isHostConnected(nowMs);
    if (!g_state.hostConnected) {
        g_state.hasMlOverride = false;
    }

    // 4. Local safety evaluation & hardware alerts (always autonomous)
    g_state.vib = g_mpu.getStats();
    g_state.curr = g_curr.getStats();
    g_state.localCondition = g_alerts.evaluateLocalCondition(g_state);
    MachineCondition activeCond = resolveActiveCondition(g_state);
    g_alerts.update(nowMs, activeCond);

    // 5. Auto-recover disconnected I2C devices every 3s without blocking
    if ((!g_mpu.isConnected() || !g_oled.isConnected()) && (nowMs - g_lastI2cRetryMs) >= 3000) {
        g_lastI2cRetryMs = nowMs;
        if (!g_mpu.isConnected()) {
            g_mpu.attemptReconnect();
        }
        if (!g_oled.isConnected()) {
            g_oled.begin(Wire);
        }
    }

    // 6. Telemetry emission (4 Hz) + immediate push on completed drilling cycle
    if (g_state.cycle.newCycleCompleted || (nowMs - g_lastTelemetryMs) >= TELEMETRY_PERIOD_MS) {
        g_lastTelemetryMs = nowMs;
        g_comms.sendTelemetry(g_state, activeCond);
        g_cycle.clearNewCycleFlag();
    }

    // 7. OLED UI refresh (4 Hz)
    if ((nowMs - g_lastOledMs) >= OLED_REFRESH_MS) {
        g_lastOledMs = nowMs;
        g_oled.render(g_state, activeCond);
    }
}
