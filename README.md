# DrillGuard — Drill Bit Wear & Breakage Detection

Real-time retrofit monitoring system for PCB manufacturing and CNC drilling that detects **progressive drill bit wear (bluntness)** and **sudden breakage** using sensor fusion and Edge Machine Learning.

---

## Hardware Stack
- **MCU:** Glyph ESP32-S3 (Wi-Fi & Bluetooth, BMS)
- **Vibration & Tilt:** MPU-6050 (3-axis accelerometer + gyro, I²C)
- **Motor Load:** Analog Current Sensor (ADC)
- **Cycle Gating & Timing:** IR Sensor (detects active downward drilling & hole count)
- **Local Alerts:** 0.96" OLED Display (I²C), 5mm Red & Green LEDs, Buzzer (driven via BC847BT1G + resistors), optional NAU8325 I²S Audio Amplifier

---

## Project Structure
- `generate_dataset.py` — Generates `cnc_drill_synthetic_1000.csv` (1,000 labeled holes: `Healthy`, `Blunt_Resharpen`, `Broken_Replace`).
- `train_model.py` — Cleans data, runs `SimpleImputer` + `StandardScaler` preprocessing, 5-fold cross-validation, trains a `RandomForestClassifier`, and exports:
  - `drill_model.pkl` (Python pipeline for the dashboard backend)
  - `trained_model/random_forest_model.pkl`, `trained_model/training_report.txt`, `trained_model/feature_importance.png`
  - `esp32_inference/drill_model.h` (standalone C header for ESP32-S3)
- `bridge.py` — Serves the dashboard (`/`) and live ML predictions (`/api/telemetry`) from Firebase Realtime Database (`.env`) or CSV fallback, with **auto-calibration** and **sensor-offline protection**.
- `.env` — Stores `FIREBASE_URL` for live sensor streaming.
- `run.js` — Single-command launcher to start the backend and open the dashboard.
- `dashboard/index.html` — Real-time operator dashboard.
- `esp32_inference/esp32_inference.ino` — Arduino/ESP32-S3 firmware for on-device inference.

---

## Quick Start

### 1. Train the Model
```powershell
pip install -r requirements.txt
python generate_dataset.py
python train_model.py
```

### 2. Run the Dashboard (Single Command)
```powershell
node run.js
```
Open **http://localhost:8000** in your browser.

### 3. Connect Firebase (Optional)
Add your Firebase Realtime Database URL to `.env`:
```env
FIREBASE_URL=https://your-project-default-rtdb.firebaseio.com/sensors.json
```
Then run `node run.js`. If sensors are offline or disconnected, predictions pause automatically.

### 4. Flash ESP32-S3
Open `esp32_inference/esp32_inference.ino` in Arduino IDE (with `esp32_inference/drill_model.h` in the same folder) and upload to your **Glyph ESP32-S3**.

---

## Calculations & Formulas

| Parameter | Formula | Purpose |
| :--- | :--- | :--- |
| **Chip Load** | $\text{Feed Rate} / (\text{RPM} \times \text{Flutes})$ | Detects rubbing (too low) or deflection (too high) |
| **Vibration RMS** | $\sqrt{\frac{1}{N}\sum (a_i - \bar{a})^2}$ | Overall vibration energy (wear & chatter) |
| **Vibration Peak** | $\max(\|a_i - \bar{a}\|)$ | Maximum shock impact |
| **Crest Factor** | $\text{Vib Peak} / \text{Vib RMS}$ | Spikiness of impacts |
| **Kurtosis** | $\frac{\frac{1}{N}\sum (a_i - \bar{a})^4}{\sigma^4}$ | Jumps sharply on sudden bit breakage |
| **FFT Band Energy** | $\text{Vib RMS}^2 \times 10$ | High-frequency rubbing/chatter energy |
| **Cycle-Time Variance** | $(\frac{\text{Drill Time}}{\text{Baseline Time}} - 1) \times 100\%$ | Flags slow/rubbing downward plunges |
| **Tool Health Index** | $100 - 12(\text{RMS Drift}) - 9(\text{Curr Drift}) - 0.35(\text{Time Var}) - 55(\text{Broken})$ | 0–100% overall bit health score |
| **Time to Blunt (RUL)** | $\frac{\text{Life Limit} - \text{Holes Used}}{\text{Material} \times \text{Operating} \times \text{Sensor Factor}} \times \frac{\text{Drill Time}}{60}$ | Estimated minutes until resharpening needed |

