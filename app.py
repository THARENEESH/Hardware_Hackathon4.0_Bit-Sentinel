from flask import Flask, request, jsonify, render_template_string
from datetime import datetime
from threading import Lock

app = Flask(__name__)

latest_data = {
    "rpm": 0,
    "vibration_rms": 0,
    "vibration_status": "WAITING",
    "gpio_voltage_mv": 0,
    "acs_output_mv": 0,
    "current_change_a": 0,
    "last_updated": "Waiting for ESP32"
}

data_lock = Lock()

HTML = """
<!DOCTYPE html>
<html>
<head>
    <title>Bit Sentinel Dashboard</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <meta http-equiv="refresh" content="2">
    <style>
        body {
            margin: 0;
            font-family: Arial, sans-serif;
            background: #101827;
            color: white;
            text-align: center;
        }
        h1 {
            padding: 22px;
            background: #173b70;
        }
        .grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
            gap: 18px;
            padding: 20px;
        }
        .card {
            background: #1e293b;
            padding: 25px;
            border-radius: 12px;
        }
        .value {
            font-size: 30px;
            font-weight: bold;
        }
        .normal { color: #22c55e; }
        .medium { color: #eab308; }
        .danger { color: #ef4444; }
        .sensor { color: #f97316; }
        footer {
            color: #94a3b8;
            padding: 20px;
        }
    </style>
</head>
<body>
    <h1>BIT SENTINEL MONITORING DASHBOARD</h1>

    <div class="grid">
        <div class="card">
            <h2>Motor RPM</h2>
            <div class="value">{{ data.rpm }}</div>
        </div>

        <div class="card">
            <h2>Vibration RMS</h2>
            <div class="value">{{ data.vibration_rms }}</div>
        </div>

        <div class="card">
            <h2>Vibration Status</h2>
            <div class="value {{ status_class }}">
                {{ data.vibration_status }}
            </div>
        </div>

        <div class="card">
            <h2>Current</h2>
            <div class="value">{{ data.current_change_a }} A</div>
        </div>

        <div class="card">
            <h2>GPIO1 Voltage</h2>
            <div class="value">{{ data.gpio_voltage_mv }} mV</div>
        </div>

        <div class="card">
            <h2>ACS Output</h2>
            <div class="value">{{ data.acs_output_mv }} mV</div>
        </div>
    </div>

    <footer>
        Last update: {{ data.last_updated }}
        <br>Refreshes every 2 seconds
    </footer>
</body>
</html>
"""

@app.route("/")
def dashboard():
    with data_lock:
        data = latest_data.copy()

    status = data["vibration_status"]

    if status == "NORMAL":
        status_class = "normal"
    elif status == "MEDIUM":
        status_class = "medium"
    elif status == "DANGER":
        status_class = "danger"
    else:
        status_class = "sensor"

    return render_template_string(
        HTML,
        data=data,
        status_class=status_class
    )

@app.route("/api/data", methods=["POST"])
def receive_data():
    incoming = request.get_json(silent=True)

    if not isinstance(incoming, dict):
        return jsonify({"error": "Invalid JSON"}), 400

    required = [
        "rpm",
        "vibration_rms",
        "vibration_status",
        "gpio_voltage_mv",
        "acs_output_mv",
        "current_change_a"
    ]

    if not all(key in incoming for key in required):
        return jsonify({"error": "Missing data fields"}), 400

    status = incoming["vibration_status"]
    if status not in ["NORMAL", "MEDIUM", "DANGER", "SENSOR CHECK"]:
        return jsonify({"error": "Invalid status"}), 400

    try:
        clean_data = {
            "rpm": float(incoming["rpm"]),
            "vibration_rms": float(incoming["vibration_rms"]),
            "vibration_status": status,
            "gpio_voltage_mv": float(incoming["gpio_voltage_mv"]),
            "acs_output_mv": float(incoming["acs_output_mv"]),
            "current_change_a": float(incoming["current_change_a"]),
            "last_updated": datetime.now().strftime("%d-%m-%Y %H:%M:%S")
        }
    except (ValueError, TypeError):
        return jsonify({"error": "Invalid numeric data"}), 400

    with data_lock:
        latest_data.update(clean_data)

    print("Received:", clean_data)

    return jsonify({"message": "Data received successfully"}), 200

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=False)
