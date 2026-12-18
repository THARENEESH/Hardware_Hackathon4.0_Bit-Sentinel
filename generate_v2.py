import numpy as np
import pandas as pd

np.random.seed(42)
rows = []

for i in range(1, 1501):
    r = np.random.random()
    if r < 0.40:  # 0: NORMAL
        curr_delta = round(float(np.random.normal(0.09, 0.14)), 3)
        vib = round(max(40.0, float(np.random.normal(120.0, 26.0))), 2)
        temp_c = round(float(np.random.normal(36.0, 3.0)), 1)
        label = 0
    elif r < 0.733:  # 1: MEDIUM (Blunt)
        curr_delta = round(float(np.random.normal(0.51, 0.22)), 3)
        vib = round(max(80.0, float(np.random.normal(194.0, 32.0))), 2)
        temp_c = round(float(np.random.normal(49.0, 4.5)), 1)
        label = 1
    elif r < 0.866:  # 2: HIGH (Severe Wear)
        curr_delta = round(float(np.random.normal(1.11, 0.28)), 3)
        vib = round(max(140.0, float(np.random.normal(294.0, 48.0))), 2)
        temp_c = round(float(np.random.normal(66.0, 6.0)), 1)
        label = 2
    else:  # 2: CRITICAL (Broken)
        curr_delta = round(float(np.random.normal(0.0, 0.08)), 3)
        vib = round(max(220.0, float(np.random.normal(500.0, 110.0))), 2)
        temp_c = round(float(np.random.normal(72.0, 7.0)), 1)
        label = 2

    acs_mv = round(2500.0 + curr_delta * 185.0, 1)
    gpio_mv = round(acs_mv / 2.0, 1)
    rpm = 0 if np.random.random() < 0.25 else int(np.random.randint(9500, 15000))

    rows.append({
        "sample_id": i,
        "acs_output_mv": acs_mv,
        "current_change_a": curr_delta,
        "gpio_voltage_mv": gpio_mv,
        "rpm": rpm,
        "vibration_rms": vib,
        "temperature": temp_c,
        "ml_label": label,
    })

df = pd.DataFrame(rows)
df.to_csv("drillguard_v2_1500.csv", index=False)
print("Saved drillguard_v2_1500.csv:", df.shape)
print(df["ml_label"].value_counts().sort_index())
