#pragma once
#include <Arduino.h>

// ============================================================================
// DrillGuard Hardware Pinout - Glyph ESP32-S3 (HARDWARE_HACKATHON_4 Schematic)
// ============================================================================

// Shared I2C Bus (MPU-6050 SEN0142 + 0.96" OLED DM-OLED096-636)
constexpr uint8_t PIN_I2C_SDA        = 8;   // GPIO8
constexpr uint8_t PIN_I2C_SCL        = 9;   // GPIO9
constexpr uint32_t I2C_CLOCK_HZ      = 400000;

// I2C Addresses
constexpr uint8_t ADDR_MPU6050       = 0x68; // AD0 tied to GND
constexpr uint8_t ADDR_OLED_PRIMARY  = 0x3C;
constexpr uint8_t ADDR_OLED_ALT      = 0x3D;

// Sensor 2: ACS712-05B (5A) Current Sensor via 10k / 10k Voltage Divider
constexpr uint8_t PIN_CURRENT_ADC    = 1;    // GPIO1 (ADC1_CH0)
constexpr float   CURRENT_DIVIDER_RATIO = 2.0f;  // Vout = 2.0 * V_GPIO1
constexpr float   ACS712_SENSITIVITY_V_PER_A = 0.185f; // 185 mV/A for 5A variant
constexpr float   ACS712_DEFAULT_ZERO_MV     = 1250.0f; // ~2.5V / 2 at GPIO1
constexpr float   ACS712_FAULT_LOW_MV        = 250.0f;  // <0.25V indicates open/short
constexpr float   ACS712_FAULT_HIGH_MV       = 2700.0f; // >2.7V indicates rail fault

// Sensor 3: IR Sensor 1 (FC-51) - Spindle RPM
constexpr uint8_t  PIN_IR_RPM        = 7;    // GPIO7
constexpr bool     IR_RPM_ACTIVE_LOW = true; // FC-51 DO goes LOW on reflective/obstacle detection
constexpr uint8_t  PULSES_PER_REV    = 1;    // Number of reflective markers on spindle
constexpr uint32_t RPM_GLITCH_US     = 400;  // Ignore edges <400us (supports up to ~150k RPM / 1 PPR)
constexpr uint32_t RPM_TIMEOUT_MS    = 1200; // Zero RPM if no pulse within 1.2s

// Sensor 4: IR Sensor 2 (Optional FC-51 on spare GPIO6) - Drilling Cycle Feed/Retract
// Note: HARDWARE_HACKATHON_4 PCB wires IR1 on GPIO7; GPIO6 is exposed as spare on U1.
// Set ENABLE_IR_CYCLE_SENSOR = 1 when IR2 is connected to GPIO6; otherwise load-proxy fallback is used.
constexpr bool     ENABLE_IR_CYCLE_SENSOR = true;
constexpr uint8_t  PIN_IR_CYCLE      = 6;    // GPIO6 (spare header pin on Glyph ESP32-S3)
constexpr bool     IR_CYCLE_ACTIVE_LOW = true;
constexpr uint32_t CYCLE_DEBOUNCE_MS = 35;
constexpr uint32_t CYCLE_MIN_VALID_MS = 120; // Ignore micro-glitches shorter than 120ms
constexpr uint32_t CYCLE_MAX_VALID_MS = 60000;

// Fallback Current-Load Cycle Detection Thresholds (used if IR2 is not connected)
constexpr float    LOAD_CYCLE_START_DELTA_A = 0.22f; // Current rise above idle to start cycle
constexpr float    LOAD_CYCLE_END_DELTA_A   = 0.10f; // Hysteresis drop to end cycle
constexpr float    SPINDLE_ACTIVE_MIN_RPM   = 300.0f;

// Local Hardware Alerts (Autonomous Safety - Independent of Laptop / Wi-Fi)
constexpr uint8_t PIN_LED_GREEN      = 15;   // GPIO15 -> 470R -> Green LED (Healthy)
constexpr uint8_t PIN_LED_RED        = 16;   // GPIO16 -> 470R -> Red LED (Alert)
constexpr uint8_t PIN_BUZZER_NPN     = 17;   // GPIO17 -> 2.2k -> BC847 Base (Active HIGH)

// Sampling & Telemetry Timing
constexpr uint32_t SAMPLE_INTERVAL_US   = 5000; // 200 Hz vibration & current sampling
constexpr uint16_t WINDOW_SAMPLES       = 64;   // 64 samples = 320 ms window (~3.125 Hz freq resolution)
constexpr uint32_t TELEMETRY_PERIOD_MS  = 250;  // 4 Hz structured JSON frames to laptop
constexpr uint32_t OLED_REFRESH_MS      = 250;  // 4 Hz OLED UI refresh
constexpr uint32_t HOST_LINK_TIMEOUT_MS = 5000; // Switch to standalone mode banner if laptop silent

// Local Autonomous Safety Thresholds (Fallback when ML backend is offline or as safety override)
constexpr float LOCAL_VIB_WARN_G        = 0.45f;
constexpr float LOCAL_VIB_CRIT_G        = 0.90f;
constexpr float LOCAL_CURR_WARN_A       = 2.20f;
constexpr float LOCAL_CURR_CRIT_A       = 3.50f;
constexpr float LOCAL_CYCLE_WARN_PCT    = 25.0f;
constexpr float LOCAL_CYCLE_CRIT_PCT    = 50.0f;

// Optional Wi-Fi Telemetry (Disabled by default; USB Serial NDJSON is always active)
constexpr bool        ENABLE_WIFI_STREAM = false;
constexpr const char* WIFI_SSID          = "YOUR_WIFI_SSID";
constexpr const char* WIFI_PASSWORD      = "YOUR_WIFI_PASSWORD";
constexpr const char* HOST_TCP_IP        = "192.168.1.100";
constexpr uint16_t    HOST_TCP_PORT      = 9000;
