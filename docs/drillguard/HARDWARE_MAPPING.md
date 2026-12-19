# DrillGuard Hardware Architecture & Verified Pin Mapping

Verified directly against `HARDWARE_HACKATHON_4/KiCad/HARDWARE_HACKATHON_4.kicad_sch` and `WhatsApp Image 2026-12-16 at 6.38.33 PM.jpeg`.

## 1. Glyph ESP32-S3 Pinout (`U1`)

| Subsystem | Module / Part | ESP32-S3 Pin | Notes |
|---|---|---|---|
| **I2C SDA (Shared)** | `M1` (SEN0142 MPU-6050) + `U2` (DM-OLED096-636) | **GPIO8** | `3V3` logic, 400 kHz I2C |
| **I2C SCL (Shared)** | `M1` (MPU-6050 `0x68`) + `U2` (OLED `0x3C`/`0x3D`) | **GPIO9** | `AD0 -> GND` on MPU-6050 |
| **Current Sensor** | `U3` (ACS712 5A Module) | **GPIO1** (`ADC1_CH0`) | Powered at `+5V`; `OUT` -> `10kΩ` (`R3`) -> `GPIO1` -> `10kΩ` (`R5`) -> `GND` |
| **IR Sensor 1 (RPM)** | `IR1` (FC-51 IR Obstacle) | **GPIO7** | `3V3` power, active-LOW pulse on reflective marker |
| **IR Sensor 2 (Cycle)** | Optional FC-51 on spare header | **GPIO6** (spare) | Not wired on `HARDWARE_HACKATHON_4` PCB; firmware auto-falls back to current-load envelope if disconnected |
| **Green LED (Healthy)** | `D1` via `470Ω` (`R1`) | **GPIO15** | Active HIGH (`LED(-)` -> `GND`) |
| **Red LED (Alert)** | `D2` via `470Ω` (`R2`) | **GPIO16** | Active HIGH (`LED(-)` -> `GND`) |
| **Buzzer Driver** | `Q1` (`BC847BLT1G` NPN) + `BZ1` | **GPIO17** | `GPIO17` -> `2.2kΩ` (`R4`) -> Base; Emitter -> `GND`; Collector -> `Buzzer(-)`; `Buzzer(+)` -> `3V3` |

## 2. ACS712-05B Voltage Divider & Calibration Math

- ACS712-05B runs at `VCC = +5V`, giving sensitivity `185 mV/A` centered around `Vcc / 2 ≈ 2.50 V` at `0 A`.
- Because `R3 = 10 kΩ` and `R5 = 10 kΩ` form a `1:2` voltage divider into `GPIO1`:
  $$V_{\text{OUT}} = 2 \times V_{\text{GPIO1}}$$
- At `0 A`, `GPIO1` sits near `~1.25 V` (safely inside ESP32-S3 ADC1's `0–3.1 V` linear range).
- **Important:** USB 5V rails vary (`4.6 V – 5.1 V`). Firmware auto-calibrates `zeroOffsetMv` across 128 samples on startup (when the spindle is idle) and supports `CAL_ZERO` from the laptop at any time.
- Fault range check: if `V_GPIO1 < 250 mV` or `> 2700 mV`, firmware flags an ACS712 wiring/rail fault.

## 3. Drilling Cycle-Time Sensing: IR Sensor 2 Positioning & Limitations

### Why Spindle RPM (`IR1`) Cannot Measure Drilling Cycle Time
- `IR1` (`GPIO7`) measures spindle shaft rotation (`RPM`), which runs continuously even while the drill head is parked above the PCB (`idle`).
- Actual drilling cycle time is the duration of vertical plunge, hole cutting, and retraction (`End Timestamp - Start Timestamp`).

### Using One IR Sensor (`IR2` on `GPIO6`) for Z-Axis Feed/Retract
- **Single-point sensing limitation:** A single reflective FC-51 sensor mounted at the **bottom** of stroke only sees the head near full depth (missing the upper plunge descent and early retraction). Conversely, mounting it at the **top** home position triggers as soon as the Z-carriage leaves home and clears when it returns to home—which accurately measures the **total feed + drill + retract cycle**, provided the carriage always returns past the home flag!
- **Recommended mechanical placement for 1 Z-axis IR sensor:** Mount an opaque flag on the Z-axis carriage and position `IR2` just below the upper rest/home stop (`1–2 mm` below idle height).
  - Carriage leaves rest / enters cutting stroke -> `IR2` flag enters/leaves beam (`Start Timestamp`).
  - Carriage completes hole and returns above rest threshold -> `IR2` returns to idle state (`End Timestamp`).
- **Two-sensor upgrade (ideal for CNC/automated rigs):** One top home sensor (`Feed Start / Retract Complete`) + one bottom-depth sensor (`Breakthrough`) separates approach time, cutting time, and retract time.
- **PCB v1 Fallback (`load_proxy`):** Since `HARDWARE_HACKATHON_4.kicad_sch` wires only `IR1` (`GPIO7`), firmware monitors `GPIO6` with `INPUT_PULLUP` and automatically falls back to a motor-current load envelope (`I > I_idle + 0.22 A` while `RPM > 300`) when `IR2` is absent, tagging every cycle with `cycle_src = "ir2"` or `"load_proxy"`.
