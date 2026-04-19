#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "Ekta";
const char* password = "ekta28045";

// Replace with your PC IP
String server = "http://192.168.68.247:30007/data";

void setup() {
  Serial.begin(115200);
  Serial.println("STARTED");

  dht.begin();

  WiFi.begin(ssid, password);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 10) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("✅ Connected to WiFi");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("❌ WiFi Failed");
  }
}

void loop() {

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("❌ Failed to read from DHT!");
    delay(2000);
    return;
  }

  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" °C | Humidity: ");
  Serial.println(hum);

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    http.begin(server);
    http.addHeader("Content-Type", "application/json");

    String json = "{\"temp\":" + String(temp) + ",\"hum\":" + String(hum) + "}";

    int response = http.POST(json);

    Serial.print("Response: ");
    Serial.println(response);

    String payload = http.getString();
    Serial.println(payload);

    http.end();
  } else {
    Serial.println("❌ WiFi not connected");
  }

  delay(5000);
}