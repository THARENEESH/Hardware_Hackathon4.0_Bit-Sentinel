#pragma once
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"
#include "types.h"

class OledDisplay {
public:
    bool begin(TwoWire& wire = Wire);
    void render(const SystemState& state, MachineCondition activeCond);
    bool isConnected() const { return _connected; }

private:
    Adafruit_SSD1306* _oled = nullptr;
    bool _connected = false;
    uint8_t _addr = ADDR_OLED_PRIMARY;
};
