"""
Standalone Firebase -> Random Forest -> Firebase Prediction Script
Reads live drill sensor data from Firebase RTDB, runs drill_model.pkl,
and writes the prediction + confidence back to the 'predictions' node.
Uses firebase_admin if installed, otherwise falls back to built-in urllib REST.
"""

import json
import os
import pickle
import urllib.request

FEATURE_COLS = [
    "rpm",
    "feed_rate_mm_min",
    "num_flutes",
    "chip_load_mm_flute",
    "mean_current_a",
    "peak_current_a",
    "vib_rms_g",
    "vib_kurtosis",
    "crest_factor",
    "fft_peak_hz",
    "tilt_deviation_deg",
    "ir_cycle_time_ms",
]
CLASS_NAMES = ["Healthy", "Blunt_Resharpen", "Broken_Replace"]

if os.path.exists(".env"):
    with open(".env", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if line and not line.startswith("#") and "=" in line:
                k, v = line.split("=", 1)
                os.environ.setdefault(k.strip(), v.strip())

FIREBASE_URL = os.environ.get("FIREBASE_URL", "https://drill-bits-default-rtdb.firebaseio.com/.json")
BASE_URL = FIREBASE_URL.replace("/.json", "").replace("/sensors.json", "")

with open("drill_model.pkl", "rb") as f:
    model = pickle.load(f)

try:
    import firebase_admin
    from firebase_admin import credentials, db

    cred = credentials.Certificate("serviceAccountKey.json")
    if not firebase_admin._apps:
        firebase_admin.initialize_app(cred, {"databaseURL": BASE_URL})
    fb_root = db.reference("/").get()
    use_admin = True
except ImportError:
    with urllib.request.urlopen(f"{BASE_URL}/.json", timeout=5) as resp:
        fb_root = json.loads(resp.read().decode("utf-8"))
    use_admin = False

if not fb_root:
    print("No data found in Firebase. Skipping prediction.")
    raise SystemExit(0)

hole_keys = [k for k in fb_root.keys() if isinstance(fb_root[k], dict) and k.startswith("hole_")]
sensor_data = fb_root[sorted(hole_keys)[-1]] if hole_keys else fb_root

if not sensor_data or sensor_data.get("online") is False:
    print("Sensors offline. Skipping prediction.")
    raise SystemExit(0)

# Map Firebase field names to model's 12 features
mapped = {
    "rpm": sensor_data.get("rpm", 12000),
    "feed_rate_mm_min": sensor_data.get("feed_rate_mm_min", 600),
    "num_flutes": sensor_data.get("num_flutes", 2),
    "chip_load_mm_flute": sensor_data.get("chip_load_mm_flute", 0.025),
    "mean_current_a": sensor_data.get("mean_current_a", sensor_data.get("current")),
    "peak_current_a": sensor_data.get("peak_current_a", float(sensor_data.get("current", 0)) * 1.25 if sensor_data.get("current") is not None else None),
    "vib_rms_g": sensor_data.get("vib_rms_g", sensor_data.get("vib_rms", sensor_data.get("vib_peak"))),
    "vib_kurtosis": sensor_data.get("vib_kurtosis", 3.0),
    "crest_factor": sensor_data.get("crest_factor", 2.5),
    "fft_peak_hz": sensor_data.get("fft_peak_hz", 200.0),
    "tilt_deviation_deg": sensor_data.get("tilt_deviation_deg", 0.15),
    "ir_cycle_time_ms": sensor_data.get("ir_cycle_time_ms", float(sensor_data.get("drill_time", 0.42)) * 1000),
}

missing = [col for col in FEATURE_COLS if mapped[col] is None]
if missing:
    print("Missing sensor features:", missing)
    raise SystemExit(1)

try:
    X = [[float(mapped[col]) for col in FEATURE_COLS]]
except (TypeError, ValueError):
    print("Invalid sensor readings. Prediction skipped.")
    raise SystemExit(1)

probs = model.predict_proba(X)[0]
pred = int(probs.argmax())
conf = float(probs[pred])

result = {
    "hole": int(sensor_data.get("hole_id", sensor_data.get("hole", 1))),
    "prediction": pred,
    "status": CLASS_NAMES[pred],
    "confidence": round(conf * 100, 2),
}

if use_admin:
    db.reference("predictions").set(result)
else:
    req = urllib.request.Request(
        f"{BASE_URL}/predictions.json",
        data=json.dumps(result).encode("utf-8"),
        method="PUT",
        headers={"Content-Type": "application/json"},
    )
    urllib.request.urlopen(req, timeout=5)

print("Prediction uploaded to Firebase:", result)
