# Bit Sentinel — System Architecture

## 1. High-Level Data Flow

```text
[ESP32-S3 + Sensors]
   │  (MPU-6050, ACS712, IR RPM, Temperature)
   ▼
[Firebase Realtime Database]  (or local Flask receiver: app.py /api/data)
   │  (sensor_readings)
   ▼
[Python ML Bridge: bridge.py]
   │  1. Polls Firebase RTDB
   │  2. Calibrates raw sensor values
   │  3. Runs drill_model.pkl inference
   │  4. Serves /api/telemetry & / (port 8000)
   ▼
[Web Dashboard: dashboard/index.html]
   │  Overview · Live Machine · Comparison · Alerts · Maintenance · Settings
```

## 2. Repository Structure

| Path | Purpose |
| --- | --- |
| `bridge.py` | HTTP server (port 8000), Firebase RTDB poller, calibration & ML inference |
| `app.py` | Optional standalone Flask receiver (port 5000) for direct ESP32 POSTs |
| `run.js` | Node.js launcher for `bridge.py` |
| `dashboard/` | Frontend UI (`index.html`, `logo.png`) |
| `train_model.py` | Trains Random Forest, evaluates metrics, exports `drill_model.pkl` & C header |
| `generate_v2.py` | Generates calibrated 1,500-row dataset (`drillguard_v2_1500.csv`) |
| `predict.py` | Standalone CLI prediction script |
| `trained_model/` | Saved model artifacts, metadata, training report, feature importance plot |
| `esp32_inference/` | ESP32-S3 Arduino sketch (`esp32_inference.ino`) & C model (`drill_model.h`) |
| `hardware/` | KiCad PCB/schematic (`hardware/kicad/bit_sentinel.*`) & hardware photos (`hardware/images/`) |
| `docs/` | Architecture (`ARCHITECTURE.md`) & ML model (`MODEL.md`) documentation |

## 3. Demo Video

- **[Drill_Bit_Wear_Breakage_Demo_10min.mp4](../Drill_Bit_Wear_Breakage_Demo_10min.mp4)** — 10-minute end-to-end demonstration of Bit Sentinel drill-bit wear and breakage detection.
