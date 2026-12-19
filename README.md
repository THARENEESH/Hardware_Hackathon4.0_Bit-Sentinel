# Bit Sentinel — CNC Drill Bit Wear & Breakage Detection

> *Real-time edge sensing and predictive intelligence—stopping drill failures before they happen.*

**Bit Sentinel** is an industrial IoT predictive maintenance system for PCB and CNC drilling machines. It combines real-time ESP32-S3 sensor telemetry, Firebase Realtime Database, a trained Random Forest classifier (`drill_model.pkl`), and a live web dashboard to detect drill-bit wear and breakage before catastrophic failure.

---

## 1. Problem Statement

In PCB manufacturing and CNC machining, drill bits degrade over hundreds of holes due to abrasive wear, heat buildup, and mechanical chatter:
- **Running a blunt bit** causes burrs, resin smear, thermal damage, and out-of-tolerance hole diameters.
- **Unexpected bit breakage** ruins expensive PCBs, damages workpieces, and causes unplanned machine downtime.
- **Fixed-schedule replacement** wastes usable tool life when bits are replaced too early.

Bit Sentinel solves this by continuously monitoring vibration, motor current, spindle RPM, and temperature, classifying the bit into **Healthy**, **Blunt (Resharpen Soon)**, or **Broken / Severe Wear (Stop & Replace)** in real time.

---

## 2. Target Users

- **PCB & CNC Machine Operators:** Need clear, color-coded health status (`Healthy` / `Blunt` / `Broken`), remaining-hole estimates, and immediate stop alerts.
- **Maintenance & Tooling Engineers:** Need wear trends, sharpening schedules, and replacement logs to optimize bit life.
- **Manufacturing / Quality Supervisors:** Need fleet-wide comparison, cut-quality risk indicators (burn, burr, deflection), and downtime prevention.

---

## 3. System Architecture

1. **Edge Sensing (ESP32-S3):** Reads vibration, motor current, RPM, and temperature; drives local OLED + LED/buzzer alerts; uploads telemetry to Firebase RTDB (or `app.py` `/api/data`).
2. **Cloud / Local Bridge (`bridge.py`):** Polls Firebase RTDB (`sensor_readings`), calibrates raw sensor values, runs inference with `drill_model.pkl`, and serves `/api/telemetry` + the dashboard (`/`).
3. **ML Pipeline (`train_model.py`, `generate_v2.py`):** Trains a Random Forest classifier on 6 features (`acs_output_mv`, `current_change_a`, `gpio_voltage_mv`, `rpm`, `vibration_rms`, `temperature`) and exports `drill_model.pkl` + C header (`esp32_inference/drill_model.h`).
4. **Web Dashboard (`dashboard/index.html`):** Displays live machine status, real-time charts, cut-quality risks, fleet comparison, alerts, and maintenance tracking.

---

## Project File Structure

```text
bit-sentinel/
├── abstract.txt               # Project abstract
├── app.py                     # Standalone Flask receiver (port 5000) for direct ESP32 POSTs
├── bridge.py                  # Firebase RTDB poller, calibration, ML inference & HTTP server (port 8000)
├── run.js                     # Node.js launcher for bridge.py
├── generate_v2.py             # Generates calibrated 1,500-row dataset (drillguard_v2_1500.csv)
├── train_model.py             # Trains Random Forest model & exports drill_model.pkl + C header
├── predict.py                 # Standalone CLI prediction script
├── drill_model.pkl            # Trained Random Forest model
├── drillguard_v2_1500.csv     # Calibrated 1,500-row training dataset (8 columns)
├── requirements.txt           # Python dependencies
├── README.md                  # Project overview, BOM, wiring, build steps & limitations
├── dashboard/
│   ├── index.html             # Bit Sentinel web dashboard UI
│   └── logo.png               # Dashboard & tab icon logo
├── docs/
│   ├── architecture/
│   │   ├── HARDWARE_ARCHITECTURE.md  # Hardware & system data flow + repository structure
│   │   └── MODEL_ARCHITECTURE.md     # Random Forest architecture, features, metrics & artifacts
│   ├── video/
│   │   ├── Z_WARRIORS_Drill_Bit_Demo_2m30s.mp4
│   │   └── demonstration_video.mp4
│   ├── hardware/
│   │   ├── kicad/
│   │   │   ├── bit_sentinel.kicad_pcb
│   │   │   └── bit_sentinel.kicad_sch
│   │   └── gerbers/               # 11 Gerber & drill files (*.gbr, *.gbrjob)
│   └── images/
│       ├── firmgen_task_list.jpg  # FirmGen 10/10 task list screenshot
│       ├── prototype/
│       │   ├── hardware_setup_1.jpg
│       │   ├── hardware_setup_2.jpg
│       │   └── hardware_setup_3.jpg
│       └── setup/
│           └── hardware_setup_4.jpg
├── esp32_inference/
│   ├── esp32_inference.ino    # ESP32-S3 Arduino sketch
│   └── drill_model.h          # Exported C model header for on-device inference
└── trained_model/
    ├── random_forest_model.pkl
    ├── model_metadata.json
    ├── training_report.txt
    └── feature_importance.png
```

---

## 4. Wiring & Bill of Materials (BOM)

### Bill of Materials

| Component | Qty | Role | Interface / Notes |
| --- | --- | --- | --- |
| **ESP32-S3** | 1 | Main microcontroller & Wi-Fi | 3.3V logic, I2C, ADC, GPIO |
| **MPU-6050** | 1 | 3-axis accelerometer / vibration RMS | I2C (`0x68`), 3.3V |
| **ACS712** | 1 | Motor current sensor | Analog (`acs_output_mv`) |
| **IR Speed Sensor** | 1 | Spindle RPM & hole cycle detection | Digital GPIO |
| **Temperature Sensor** | 1 | Spindle / bit housing temperature (°C) | Analog / 1-Wire / I2C |
| **0.96" OLED Display** | 1 | Local status & readings | I2C (`0x3C`) |
| **Buzzer + Red/Green LEDs** | 1 set | Local audible & visual alerts | GPIO via BC847 + resistors |
| **BC847 Transistor + Resistors** | 1 set | Buzzer / LED driver circuit | Discrete |
| **Custom PCB** | 1 | `docs/hardware/kicad/bit_sentinel.kicad_pcb` | KiCad schematic & layout included |

### Wiring Summary (ESP32-S3)

| Signal | ESP32-S3 Pin | Connected To |
| --- | --- | --- |
| **I2C SDA / SCL** | `GPIO 8` / `GPIO 9` (or board I2C) | MPU-6050 (`0x68`) + 0.96" OLED (`0x3C`) |
| **Current Sensor** | `ADC` (`GPIO 1` / `GPIO 2`) | ACS712 `OUT` (via voltage divider if 5V) |
| **IR RPM Sensor** | `GPIO` (Interrupt) | IR sensor `DO` |
| **Alert Outputs** | `GPIO` | BC847 base -> Buzzer, Red/Green LEDs |
| **Power** | `5V` / `3.3V` / `GND` | Regulated supply + common ground |

---

## 5. Build & Run Steps

### Prerequisites
- **Python 3.10+** (`pip install -r requirements.txt`)
- **Node.js 18+** (for `node run.js`)
- **Arduino IDE / PlatformIO** (for flashing `esp32_inference/esp32_inference.ino`)

### Step 1: Configure Environment
Create a `.env` file in `d:\pcb\` (ignored by git):
```env
FIREBASE_URL=https://your-project-default-rtdb.firebaseio.com/.json
```

### Step 2: Generate Dataset & Train the ML Model
```powershell
python generate_v2.py
python train_model.py
```
This generates `drillguard_v2_1500.csv`, trains `drill_model.pkl`, and outputs evaluation metrics + `trained_model/` artifacts.

### Step 3: Start the Dashboard & Bridge
```powershell
node run.js
```
Or run the Python bridge directly:
```powershell
python bridge.py
```
Open **`http://localhost:8000`** in your browser.

### Optional: Local Flask Receiver (`app.py`)
If posting directly from ESP32 over local Wi-Fi without Firebase:
```powershell
python app.py
```
Open **`http://localhost:5000`** (ESP32 posts JSON to `POST /api/data`).

---

## 6. Limitations

- **Synthetic Training Data:** `drillguard_v2_1500.csv` is calibrated synthetic data; real-world CNC/PCB spindle noise, material variations (FR-4 vs. aluminum), and bit diameters require collecting labeled real-machine data for production accuracy.
- **Estimated Metrics:** Remaining holes, time-to-blunt, and cut-quality risks (burn, burr, deflection) are heuristic estimates derived from sensor readings—not direct optical inspection.
- **Single Live Cell:** `DR-01` streams live Firebase/ML telemetry; `DR-02`–`DR-04` in the comparison view are simulated reference cells.
- **Network Dependency:** Live cloud mode requires active Wi-Fi and Firebase RTDB access; use `app.py` for offline local-network testing.

---

## 7. Deliverables & Media

- **PCB Design (KiCad + Gerbers):** [`docs/hardware/kicad/`](docs/hardware/kicad/) · [`docs/hardware/gerbers/`](docs/hardware/gerbers/)
- **Firmware:** [`esp32_inference/esp32_inference.ino`](esp32_inference/esp32_inference.ino) · [`esp32_inference/drill_model.h`](esp32_inference/drill_model.h)
- **Demo Video (2m30s):** [`docs/video/Z_WARRIORS_Drill_Bit_Demo_2m30s.mp4`](docs/video/Z_WARRIORS_Drill_Bit_Demo_2m30s.mp4)
- **Full Walkthrough Video:** [`docs/video/demonstration_video.mp4`](docs/video/demonstration_video.mp4)
- **FirmGen Task List:** ![FirmGen Task List](docs/images/firmgen_task_list.jpg)
- **Hardware & Setup Photos:** [`docs/images/prototype/`](docs/images/prototype/) · [`docs/images/setup/`](docs/images/setup/)
