# Machine Learning Model Details (`drill_model.pkl`)

## 1. Overview
- **Task:** 3-class classification of CNC/PCB drill-bit condition
- **Algorithm:** `RandomForestClassifier` (scikit-learn)
- **Dataset:** `drillguard_v2_1500.csv` (1,500 rows, 8 columns)
- **Train / Test Split:** 80% train (1,200) / 20% test (300), stratified

## 2. Input Features (6)

| Feature | Unit | Description |
| --- | --- | --- |
| `acs_output_mv` | mV | ACS712 current sensor output |
| `current_change_a` | A | Motor current delta above baseline |
| `gpio_voltage_mv` | mV | GPIO / bus voltage reading |
| `rpm` | RPM | Spindle rotational speed |
| `vibration_rms` | raw / g | MPU-6050 RMS vibration |
| `temperature` | °C | Spindle / bit housing temperature |

## 3. Target Classes (3)

| Label | Class Name | Recommended Action |
| --- | --- | --- |
| `0` | `Normal` | Continue Drilling |
| `1` | `Moderate_Blunt` | Blunt Bit — Resharpen Soon |
| `2` | `Warning_Broken` | Severe Wear / Broken — Stop & Replace |

## 4. Evaluation Metrics
- **5-Fold CV Macro-F1:** `0.9854` (+/- `0.0079`)
- **Test Accuracy:** `98.33%`
- **Balanced Accuracy:** `98.31%`
- **ROC-AUC (OvR Macro):** `0.9989`

## 5. Artifacts
- `drill_model.pkl` — Production model loaded by `bridge.py`
- `trained_model/random_forest_model.pkl` — Archived copy
- `trained_model/model_metadata.json` — Model metadata & feature list
- `trained_model/training_report.txt` — Classification report & confusion matrix
- `trained_model/feature_importance.png` — Feature importance chart
- `esp32_inference/drill_model.h` — Exported C header for ESP32-S3
