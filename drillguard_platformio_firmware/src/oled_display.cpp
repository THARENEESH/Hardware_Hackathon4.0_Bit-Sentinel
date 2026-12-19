#include "oled_display.h"

bool OledDisplay::begin(TwoWire& wire) {
    if (_oled == nullptr) {
        _oled = new Adafruit_SSD1306(128, 64, &wire, -1);
    }

    // Probe primary (0x3C) then alternate (0x3D) I2C OLED address
    wire.beginTransmission(ADDR_OLED_PRIMARY);
    if (wire.endTransmission() == 0) {
        _addr = ADDR_OLED_PRIMARY;
    } else {
        wire.beginTransmission(ADDR_OLED_ALT);
        if (wire.endTransmission() == 0) {
            _addr = ADDR_OLED_ALT;
        } else {
            _connected = false;
            return false;
        }
    }

    if (!_oled->begin(SSD1306_SWITCHCAPVCC, _addr)) {
        _connected = false;
        return false;
    }

    _connected = true;
    _oled->clearDisplay();
    _oled->setTextColor(SSD1306_WHITE);
    _oled->setTextSize(1);
    _oled->setCursor(16, 20);
    _oled->println("DRILLGUARD v1.0");
    _oled->setCursor(12, 36);
    _oled->println("ESP32-S3 Initializing");
    _oled->display();
    return true;
}

void OledDisplay::render(const SystemState& state, MachineCondition activeCond) {
    if (!_connected || _oled == nullptr) return;

    _oled->clearDisplay();
    _oled->setTextColor(SSD1306_WHITE);

    // Top Header Bar
    _oled->fillRect(0, 0, 128, 12, SSD1306_WHITE);
    _oled->setTextColor(SSD1306_BLACK);
    _oled->setTextSize(1);
    _oled->setCursor(2, 2);
    _oled->print("DRILLGUARD");
    _oled->setCursor(86, 2);
    _oled->print(state.hostConnected ? "[LINK]" : "[SOLO]");

    // Condition Banner
    _oled->setTextColor(SSD1306_WHITE);
    _oled->setCursor(0, 16);
    _oled->print("STS: ");
    switch (activeCond) {
        case MachineCondition::HEALTHY:       _oled->print("HEALTHY"); break;
        case MachineCondition::POSSIBLE_WEAR: _oled->print("WEAR WARN"); break;
        case MachineCondition::ABNORMAL:      _oled->print("ABNORMAL!"); break;
        case MachineCondition::SENSOR_FAULT:  _oled->print("SNS FAULT"); break;
    }

    // Metrics
    _oled->setCursor(0, 28);
    _oled->printf("RPM : %5.0f", state.rpm.rpm);

    _oled->setCursor(0, 38);
    if (state.curr.ok) {
        _oled->printf("CURR: %4.2f A (pk %.2f)", state.curr.avgA, state.curr.peakA);
    } else {
        _oled->print("CURR: FAULT");
    }

    _oled->setCursor(0, 48);
    if (state.vib.ok) {
        _oled->printf("VIB : %.2fg %3.0fHz", state.vib.rmsG, state.vib.dominantFreqHz);
    } else {
        _oled->print("VIB : MPU FAULT");
    }

    _oled->setCursor(0, 56);
    if (state.cycle.inCycle) {
        _oled->printf("CYC : %.2fs [ACTIVE]", state.cycle.activeDurationMs / 1000.0f);
    } else {
        _oled->printf("CYC : %.2fs (#%lu)", state.cycle.lastCycleMs / 1000.0f,
                      static_cast<unsigned long>(state.cycle.cycleCount));
    }

    _oled->display();
}
