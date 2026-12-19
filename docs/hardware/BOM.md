# Bit Sentinel / DrillGuard — Bill of Materials (BOM)

Verified against the KiCad PCB (`HARDWARE_HACKATHON_4.kicad_pcb` / `docs/hardware/kicad/bit_sentinel.kicad_pcb`), hardware mapping (`docs/drillguard/HARDWARE_MAPPING.md`), Arduino firmware (`drillguard_firebase/drillguard_firebase.ino`), and CAD enclosure files (`cad/`).

## 1. Electronic & PCB Components

| Item | Designator(s) | Component / Part | Value / Spec | Package / Interface | Qty | Role / Notes |
|---:|---|---|---|---|---:|---|
| 1 | `U1` | **PCBCUPID Glyph ESP32-S3** | ESP32-S3 dev board, 3.3V logic, Wi-Fi | `ESP32_S3_Module` | 1 | Main controller, 200 Hz acquisition, DFT, OLED/LED/buzzer, Firebase RTDB |
| 2 | `M1` | **MPU-6050 Accelerometer/Gyro** (`SEN0142` / `GY-521`) | 3-axis MEMS accelerometer, I²C (`0x68`, `AD0→GND`), ±4g | `PinHeader_1x05_P2.54mm_Vertical` (SDA `GPIO8`, SCL `GPIO9`) | 1 | Spindle vibration RMS, peak, kurtosis, crest factor, FFT peak, tilt |
| 3 | `U3` | **ACS712 5A Current Sensor Module** | Hall-effect current sensor, 185 mV/A, +5V supply | `PinHeader_1x05_P2.54mm_Vertical` (`OUT` via 1:2 divider → `GPIO1`) | 1 | Inline motor current sensing (`IP+`/`IP-` on external DC motor path) |
| 4 | `IR1` | **FC-51 IR Reflective Sensor Module** | Active-LOW digital output, 3.3V supply | `PinHeader_1x03_P2.54mm_Vertical` (`GPIO7` interrupt) | 1 | Spindle RPM pulse counting (`PULSES_PER_REV = 1`) |
| 5 | `IR2` *(Optional)* | **FC-51 IR Reflective Sensor Module** | Active-LOW digital output, 3.3V supply | `GPIO6` (spare header / `IR_CYCLE_PIN`) | 0–1 | Optional Z-axis plunge/retract cycle timing (`load_proxy` fallback used if omitted) |
| 6 | `U2` | **0.96" I²C OLED Display** (`DM-OLED096-636`) | 128×64 SSD1306, I²C (`0x3C` / `0x3D`), 3.3V | `PinHeader_1x04_P2.54mm_Vertical` (SDA `GPIO8`, SCL `GPIO9`) | 1 | Local real-time RPM, hole count, vibration, current & Firebase status |
| 7 | `D1` | **Green Indicator LED** | 3.3V status LED (Healthy) | `LED_0603_1608Metric` (`GPIO15` via `R1`) | 1 | Local healthy status indicator |
| 8 | `D2` | **Red Indicator LED** | 3.3V status LED (Alert) | `LED_0603_1608Metric` (`GPIO16` via `R2`) | 1 | Local danger / abnormal condition indicator |
| 9 | `BZ1` | **Buzzer** | 3.3V–5V piezo/magnetic buzzer | `PinHeader_1x02_P2.54mm_Vertical` | 1 | Local audible warning driven by `Q1` |
| 10 | `Q1` | **BC847BLT1G NPN Transistor** | General-purpose NPN BJT (45 V, 100 mA) | `SOT-23` (`GPIO17` → `R4` → Base) | 1 | Low-side driver for `BZ1` |
| 11 | `R1, R2` | **Current-Limiting Resistors** | 470 Ω | `R_0603_1608Metric` | 2 | Series current limit for `D1` (Green) and `D2` (Red) |
| 12 | `R3, R5` | **Voltage-Divider Resistors** | 10 kΩ | `R_0603_1608Metric` | 2 | 1:2 divider scaling 5V ACS712 `OUT` (~2.5 V idle) to ~1.25 V on `GPIO1` |
| 13 | `R4` | **Base Resistor** | 2.2 kΩ | `R_0603_1608Metric` | 1 | Base current limiting resistor for `Q1` (`BC847BLT1G`) |
| 14 | `PCB1` | **Custom 2-Layer Carrier PCB** | 90.0 × 50.0 × 1.6 mm FR-4 (47 THT, 17 SMD, 13 vias) | Custom KiCad PCB | 1 | Hosts ESP32-S3, headers, LEDs, divider & buzzer driver |

## 2. Mechanical Enclosure & Retention Hardware

| Item | Part / File | Material / Spec | Dimensions | Qty | Notes |
|---:|---|---|---|---:|---|
| 15 | `cad/enclosure/DrillGuard_Fab_CutOnly.dxf` | 3.0 mm Clear/Cast Acrylic (Laser-Cut) | Outer box: `97 × 58 × 50 mm` (sheet `206.0 × 182.0 mm`) | 1 set | 6-panel tool-free interlocking enclosure with OLED, buzzer, USB-C & sensor cutouts |
| 16 | `cad/3d_print/DrillGuard_Retention_Hardware_3DPrint.stl` | 3D-Printed PLA/PETG | Plate `66.0 × 35.8 × 3.0 mm` | 1 plate | 12× Corner Pads (`8.0 × 8.0 × 3.0 mm`) + 2× T-Shaped Keeper Tabs (`14.0 × 15.8 × 3.0 mm`) |

## 3. Wiring & External Dependencies

- **USB-C Cable (Data + Power):** 1× for ESP32-S3 flashing, serial monitor (`115200` baud), and 5V/3.3V power.
- **Jumper / Signal Wires:** 4-wire I²C harness (`U2` OLED + `M1` MPU-6050), 3-wire `IR1` harness, 3-wire `U3` signal harness, and external DC motor power leads (`IP+` / `IP-`).
- **Software Libraries (`drillguard_firebase.ino`):** `U8g2lib`, `Firebase_ESP_Client` (Mobizt), `WiFi`, `Wire`, `HTTPClient`.
