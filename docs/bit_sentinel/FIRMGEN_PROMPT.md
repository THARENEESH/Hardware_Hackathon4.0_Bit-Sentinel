# CraftifAI FirmGen Prompt for DrillGuard (ESP32-S3)

If you want to generate, compile, or flash through **CraftifAI FirmGen** (`craftifai.com`), paste the verified hardware specification below directly into FirmGen's prompt box. All pins below match `HARDWARE_HACKATHON_4.kicad_sch` and the Glyph ESP32-S3 block diagram.

---

```text
Target MCU: Glyph ESP32-S3 (ESP32-S3, Arduino / ESP-IDF compatible).
Project: DrillGuard – AI-Based Predictive Maintenance & Drilling Performance Monitor for PCB Drilling Machines.

EXACT HARDWARE PINOUT & ELECTRICAL INTERFACE:
1. Shared I2C Bus (400 kHz):
   - SDA: GPIO8
   - SCL: GPIO9
   - Device A: MPU-6050 (SEN0142), AD0 tied to GND (I2C address 0x68), powered from 3V3.
   - Device B: 0.96-inch SSD1306 I2C OLED (DM-OLED096-636), address 0x3C (fallback probe 0x3D), powered from 3V3.
2. Motor Current Sensor:
   - ACS712-05B (5A, 185 mV/A) powered from +5V.
   - Output connected through a 10k / 10k resistive voltage divider to GPIO1 (ADC1_CH0).
   - Firmware MUST compute V_acs = 2.0 * V_gpio1 using factory-calibrated ADC millivolts (analogReadMilliVolts), auto-calibrate zero-current offset (~1250 mV at GPIO1) during idle startup, and detect out-of-range faults (<250 mV or >2700 mV).
3. Spindle RPM Sensor (IR1):
   - FC-51 IR Obstacle Sensor powered from 3V3, DO connected to GPIO7.
   - Use IRAM_ATTR hardware interrupt with 400 us glitch filtering, configurable PULSES_PER_REV (default 1), and 1200 ms timeout for 0 RPM.
4. Drilling Cycle Sensor (IR2 - Optional on Spare Pin):
   - Optional FC-51 IR sensor on GPIO6 (INPUT_PULLUP, active LOW) to detect Z-axis plunge start and retraction completion with 35 ms debounce and 120 ms minimum valid cycle filter.
   - If GPIO6 is unconnected, fall back to a hysteresis current-load envelope (I > I_idle + 0.22 A while RPM > 300) and report cycle_src as "ir2" or "load_proxy".
5. Autonomous Local Hardware Alerts (must operate even if USB/Wi-Fi is disconnected):
   - Green LED (Healthy): GPIO15 -> 470 ohm -> LED(+) -> GND.
   - Red LED (Warning/Abnormal): GPIO16 -> 470 ohm -> LED(+) -> GND.
   - Buzzer via BC847 NPN low-side driver: GPIO17 -> 2.2k ohm -> Base, Emitter -> GND, Collector -> Buzzer(-), Buzzer(+) -> 3V3 (active HIGH).

FIRMWARE FUNCTIONAL REQUIREMENTS:
- Non-blocking deterministic 200 Hz sampling (64-sample windows) for MPU-6050 and ACS712.
- Compute vibration RMS (gravity DC removed), peak acceleration, variance, Hann-windowed spectral dominant frequency (Hz), and spectral energy.
- Compute average current, peak current, RMS current, and current variance.
- Stream 4 Hz structured NDJSON telemetry over USB Serial (115200 baud) and optional Wi-Fi TCP socket, plus immediate event push on completed drilling cycle.
- Accept newline commands: PING, CAL_ZERO, RESET_CYCLES, SET_BASELINE:<ms>, SET_STATE:HEALTHY|WARN|ABNORMAL.
- Local safety overrides: sensor fault or critical vibration/current immediately drives Red LED + pulsing buzzer regardless of laptop link state.
- Auto-recover disconnected I2C devices every 3 seconds without blocking the sampling loop.
```
