# Machine Learning Model Details (`drill_model.pkl`)

## 1. Overview
- **Task:** 3-class classification of CNC/PCB drill-bit condition
- **Algorithm:** `RandomForestClassifier` (scikit-learn)
- **Dataset:** `drillguard_v2_1500.csv` (1,500 rows, 8 columns)
- **Train / Test Split:** 80% train (1,200) / 20% test (300), stratified

## 2. Random Forest Architecture

```mermaid
flowchart TD
    A["6 Sensor Features\n(acs_output_mv, current_change_a, gpio_voltage_mv, rpm, vibration_rms, temperature)"] --> B["Preprocessing Pipeline\n(Median Imputation + Quantile Clipping)"]
    B --> C["Random Forest Ensemble\n(100 Decision Trees, max_depth=10, balanced weights)"]
    C --> D1["Tree 1"]
    C --> D2["Tree 2"]
    C --> D3["... Tree 100"]
    D1 --> E["Majority Vote & Class Probabilities"]
    D2 --> E
    D3 --> E
    E --> F["Predicted Class + Confidence\n0: Normal | 1: Moderate_Blunt | 2: Warning_Broken"]
```

- **Preprocessing:** Missing-value median imputation (`SimpleImputer`) and training-set quantile clipping (`0.5%`–`99.5%`) to prevent outlier distortion.
- **Ensemble:** 100 decision trees (`n_estimators=100`, `max_depth=10`, `min_samples_split=5`, `min_samples_leaf=2`, `class_weight="balanced"`, `random_state=42`).
- **Output:** Predicted class (`0`, `1`, `2`) plus per-class probabilities (`predict_proba`) for dashboard confidence scoring.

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
