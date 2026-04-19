from flask import Flask, request, jsonify
from flask_cors import CORS

app = Flask(__name__)
CORS(app)

data_store = []

@app.route('/data', methods=['POST'])
def receive_data():
    try:
        data = request.get_json(force=True)

        print("Received raw data:", data)

        temp = float(data.get('temp', 0))
        hum = float(data.get('hum', 0))

        status = "NORMAL"

        if temp > 25:
            status = "🔥 FIRE RISK"
        elif temp > 20:
            status = "⚠️ HIGH TEMP"

        entry = {
            "temperature": temp,
            "humidity": hum,
            "status": status
        }

        data_store.append(entry)

        print("Saved:", entry)

        return jsonify({"status": "ok"}), 200

    except Exception as e:
        print("ERROR:", str(e))
        return jsonify({"error": str(e)}), 500


@app.route('/get-data', methods=['GET'])
def get_data():
    return jsonify(data_store)

app.run(host='0.0.0.0', port=5000)