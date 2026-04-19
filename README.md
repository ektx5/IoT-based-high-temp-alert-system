# IoT-based High Temp Alert System

This is an IoT project that monitors temperature and humidity using an ESP32 microcontroller and a DHT11 sensor. The ESP32 sends the readings over Wi-Fi to a continuous Flask backend, which processes the data to flag any potentially dangerous situations such as a **High Temperature** warning or **Fire Risk**.

## Features
- **Real-time Monitoring:** Collects temperature and humidity data using a DHT11 sensor.
- **Risk Assessment:** The Flask backend evaluates data and categorizes statuses (e.g., NORMAL, ⚠️ HIGH TEMP, 🔥 FIRE RISK).
- **Web Interface:** Includes a simple frontend (`index.html`) to visualize the recorded data.
- **Containerized Backend:** A `Dockerfile` and Kubernetes `deployment.yaml` are included for deploying the backend server seamlessly.

## Hardware Requirements
- ESP32 Development Board
- DHT11 Temperature & Humidity Sensor
- Jumper Wires

## Software Specifications
- **Hardware Code:** C++ (Arduino IDE)
- **Backend Server:** Python, Flask, Flask-CORS
- **Frontend:** HTML/JS
- **Deployment:** Docker, Kubernetes

## Setup Instructions

### 1. Backend Server Setup
1. Ensure Python 3 is installed.
2. Install the necessary Python packages:
   ```bash
   pip install flask flask-cors
   ```
3. Run the Flask application:
   ```bash
   python app.py
   ```
   The server will start locally on port `5000`.

### 2. Microcontroller Setup
1. Open `esp32.ino` in the Arduino IDE.
2. Make sure you have the required libraries installed: `WiFi`, `HTTPClient`, and `DHT sensor library`.
3. Update the Wi-Fi credentials in the code:
   ```cpp
   const char* ssid = "Your_WiFi_SSID";
   const char* password = "Your_WiFi_Password";
   ```
4. Update the backend server IP address to match your computer's local IP address where the Flask app is running.
5. Upload the code to your ESP32.

### 3. Deployment
If you intend to run the backend in a containerized environment, you can use the provided Dockerfile and Kubernetes deployment file:
- **Build Image:** `docker build -t your-image-name .`
- **Deploy to K8s:** `kubectl apply -f deployment.yaml`
