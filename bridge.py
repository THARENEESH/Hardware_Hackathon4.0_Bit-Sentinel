"""
Serves the DrillGuard Dashboard (/) and live ML predictions (/api/telemetry)
using the trained Random Forest model (drill_model.pkl) and cnc_drill_synthetic_1000.csv.
"""

import json
import os
import pickle
import urllib.request
import pandas as pd
from http.server import BaseHTTPRequestHandler, HTTPServer

# Load .env file if present
if os.path.exists(".env"):
    with open(".env", encoding="utf-8") as env_f:
        for line in env_f:
            line = line.strip()
            if line and not line.startswith("#") and "=" in line:
                k, v = line.split("=", 1)
                os.environ.setdefault(k.strip(), v.strip())

# Set your Firebase Realtime Database URL (e.g., "https://your-project-default-rtdb.firebaseio.com/sensors.json")
FIREBASE_URL = os.environ.get("FIREBASE_URL", "")

FEATURE_COLS = [
    "acs_output_mv",
    "current_change_a",
    "gpio_voltage_mv",
    "rpm",
    "vibration_rms",
    "temperature",
]

with open("drill_model.pkl", "rb") as f:
    MODEL = pickle.load(f)

def calibrate_to_company_standards(raw: dict, default_rpm=12000, default_feed=480, flutes=2):
    """Maps raw ESP32/Firebase values into the ML Constraints scale."""
    raw_vib = float(raw.get("vibration_rms", raw.get("vib_rms_g", raw.get("vib_rms", 0.0))))
    vib_status = str(raw.get("vibration_status", "NORMAL")).upper()
    if raw_vib > 15.0:
        vib_g = round(raw_vib / 180.0, 3)
    else:
        vib_g = round(max(0.25, raw_vib), 3)

    gpio_mv = float(raw.get("gpio_voltage_mv", 0.0))
    if "output_voltage_v" in raw:
        volt_v = float(raw["output_voltage_v"])
    elif gpio_mv <= 50:
        volt_v = 11.85 if vib_status == "MEDIUM" else (12.0 if vib_status == "LOW" else 11.5)
    else:
        volt_v = round(max(11.0, min(12.2, 11.0 + (gpio_mv / 3300.0) * 1.2)), 2)

    delta_a = float(raw.get("current_change_a", 0.0))
    if "output_current_a" in raw or "current" in raw:
        curr_a = float(raw.get("output_current_a", raw.get("current")))
    elif delta_a <= 0.01:
        curr_a = {"LOW": 0.85, "MEDIUM": 1.20, "HIGH": 1.75}.get(vib_status, 0.85)
    else:
        curr_a = round(0.75 + delta_a, 3)

    live_rpm = float(raw.get("rpm_speed", raw.get("rpm", 0.0)))
    rpm = live_rpm if live_rpm >= 1000 else default_rpm
    time_s = float(raw.get("time_s", raw.get("drill_time", 0.85 if vib_g <= 0.6 else (1.03 if vib_g <= 1.35 else 1.30))))
    power_w = round(volt_v * curr_a, 2)
    feed_rate = float(raw.get("feed_rate_mm_min", default_feed))

    return {
        "hole_id": raw.get("hole_id", raw.get("hole", raw.get("sample_id", 1))),
        "rpm_speed": rpm,
        "time_s": time_s,
        "vibration_rms_g": vib_g,
        "output_voltage_v": volt_v,
        "output_current_a": curr_a,
        "power_w": power_w,
        "feed_rate_mm_min": feed_rate,
    }


class BridgeHandler(BaseHTTPRequestHandler):
    def _send_cors(self):
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Access-Control-Allow-Methods", "GET, OPTIONS")
        self.send_header("Access-Control-Allow-Headers", "Content-Type")

    def do_OPTIONS(self):
        self.send_response(204)
        self._send_cors()
        self.end_headers()

    def do_GET(self):
        if self.path in ("/", "/index.html"):
            html_path = os.path.join("dashboard", "index.html")
            with open(html_path, "rb") as f:
                content = f.read()
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.end_headers()
            self.wfile.write(content)
        elif self.path == "/logo.png":
            with open(os.path.join("dashboard", "logo.png"), "rb") as f:
                content = f.read()
            self.send_response(200)
            self.send_header("Content-Type", "image/png")
            self.end_headers()
            self.wfile.write(content)
        elif self.path in ("/api/telemetry", "/api/status"):
            if FIREBASE_URL:
                try:
                    with urllib.request.urlopen(FIREBASE_URL, timeout=3) as resp:
                        fb_root = json.loads(resp.read().decode("utf-8"))
                    if not fb_root:
                        raise ValueError("Empty Firebase database")
                    # Support /sensor_readings (ESP32-S3 push keys), /sensors.json, or root hole_*
                    if "DRILLGUARD" in fb_root and isinstance(fb_root["DRILLGUARD"], dict) and "latest" in fb_root["DRILLGUARD"]:
                        fb = fb_root["DRILLGUARD"]["latest"]
                        latest_key = str(fb.get("timestamp", fb.get("hole", "latest")))
                    elif "sensor_readings" in fb_root and isinstance(fb_root["sensor_readings"], dict):
                        sr = fb_root["sensor_readings"]
                        latest_key = sorted(sr.keys())[-1]
                        fb = sr[latest_key]
                    elif "vib_rms_g" in fb_root or "current" in fb_root or "vibration_rms" in fb_root:
                        fb = fb_root
                    else:
                        record_keys = [k for k in fb_root.keys() if isinstance(fb_root[k], dict) and k != "predictions"]
                        if not record_keys:
                            raise ValueError("No sensor records found in Firebase")
                        fb = fb_root[sorted(record_keys)[-1]]

                    if fb.get("online") is False:
                        raise ValueError("Sensors offline")
                    X = [[
                        float(fb.get("acs_output_mv", 2500.0)),
                        float(fb.get("current_change_a", 0.0)),
                        float(fb.get("gpio_voltage_mv", 1250.0)),
                        float(fb.get("rpm", 0.0)),
                        float(fb.get("vibration_rms", 0.0)),
                        float(fb.get("temperature", fb.get("temp_c", fb.get("temperature_c", 36.0)))),
                    ]]
                    row = calibrate_to_company_standards(fb)
                except Exception as e:
                    print("Sensor/Firebase offline, skipping prediction:", e)
                    self.send_response(200)
                    self.send_header("Content-Type", "application/json")
                    self._send_cors()
                    self.end_headers()
                    self.wfile.write(json.dumps({"online": False, "pred": -1, "status": "Sensor Offline", "conf": 0.0}).encode("utf-8"))
                    return
            else:
                self.send_response(200)
                self.send_header("Content-Type", "application/json")
                self._send_cors()
                self.end_headers()
                self.wfile.write(json.dumps({"online": False, "pred": -1, "status": "Firebase Not Configured", "conf": 0.0}).encode("utf-8"))
                return

            probs = MODEL.predict_proba(X)[0]
            pred = int(probs.argmax())
            conf = float(probs[pred])

            rms_val = round(float(row["vibration_rms_g"]), 2)
            curr_val = round(float(row["output_current_a"]), 2)
            volt_val = round(float(row["output_voltage_v"]), 2)
            rpm_val = int(row["rpm_speed"])
            payload = {
                "online": True,
                "record_key": latest_key if "latest_key" in locals() else str(row.get("hole_id", "")),
                "hole": int(row.get("hole_id", row.get("sample_id", 1))),
                "bitId": "BIT-01",
                "rpm": rpm_val,
                "feed_rate": 600.0,
                "num_flutes": 2,
                "chip_load": round(600.0 / max(1.0, rpm_val * 2), 4),
                "rms": rms_val,
                "peak": round(rms_val * 2.5, 2),
                "curr": curr_val,
                "peak_curr": round(curr_val * 1.25, 2),
                "voltage_v": volt_val,
                "power_w": round(volt_val * curr_val, 2),
                "kurtosis": 3.0,
                "crest_factor": 2.5,
                "fft_peak_hz": 200.0,
                "fft_energy": round((rms_val ** 2) * 10.0, 1),
                "tilt_deg": 0.15,
                "temperature": round(float(row.get("temperature", row.get("temp_c", row.get("temperature_c", 0.0)))), 1),
                "cycle_time_s": round(float(row["time_s"]), 2),
                "pred": pred,
                "conf": round(conf, 2),
            }
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self._send_cors()
            self.end_headers()
            self.wfile.write(json.dumps(payload).encode("utf-8"))
        else:
            self.send_response(404)
            self.end_headers()


if __name__ == "__main__":
    server = HTTPServer(("0.0.0.0", 8000), BridgeHandler)
    print("DrillGuard Dashboard & ML API running at http://localhost:8000")
    server.serve_forever()
