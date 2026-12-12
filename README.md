#include <WiFi.h>
#include <HTTPClient.h>

// Replace with your Wi-Fi credentials (or Wokwi-GUEST on Wokwi simulator)
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// Replace with your test endpoint (e.g., webhook/API/local server URL)
const char* SERVER_URL = "https://httpbin.org/post";

const int SENSOR_PIN = 34;       // Analog input pin on ESP32 (e.g., Potentiometer / LDR / NTC)
const int STATUS_LED_PIN = 2;    // Onboard or external indicator LED
const int ACTUATOR_PIN = 25;     // Relay / Buzzer / Alert LED

const unsigned long TELEMETRY_INTERVAL_MS = 3000; // Send every 3 seconds
const int ALERT_THRESHOLD = 2000;                 // ADC threshold (0-4095 on ESP32)

unsigned long lastSendTime = 0;

void connectToWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 15000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWi-Fi connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    digitalWrite(STATUS_LED_PIN, HIGH);
  } else {
    Serial.println("\nWi-Fi connection timed out. Will retry.");
    digitalWrite(STATUS_LED_PIN, LOW);
  }
}

void sendTelemetry(int sensorValue, bool alertActive) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Skipping HTTP send: Wi-Fi not connected.");
    return;
  }

  HTTPClient http;
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/json");

  String payload = "{\"device\":\"esp32-task03\",\"sensorValue\":" +
                   String(sensorValue) + ",\"alert\":" +
                   (alertActive ? "true" : "false") + "}";

  int httpResponseCode = http.POST(payload);

  if (httpResponseCode > 0) {
    Serial.print("HTTP POST success | Code: ");
    Serial.println(httpResponseCode);
  } else {
    Serial.print("HTTP POST failed | Error: ");
    Serial.println(http.errorToString(httpResponseCode));
  }

  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(SENSOR_PIN, INPUT);
  pinMode(STATUS_LED_PIN, OUTPUT);
  pinMode(ACTUATOR_PIN, OUTPUT);

  digitalWrite(STATUS_LED_PIN, LOW);
  digitalWrite(ACTUATOR_PIN, LOW);

  connectToWiFi();
}

void loop() {
  unsigned long now = millis();

  if (WiFi.status() != WL_CONNECTED) {
    connectToWiFi();
  }

  if (now - lastSendTime >= TELEMETRY_INTERVAL_MS) {
    lastSendTime = now;

    int sensorValue = analogRead(SENSOR_PIN);
    bool alertActive = sensorValue >= ALERT_THRESHOLD;

    digitalWrite(ACTUATOR_PIN, alertActive ? HIGH : LOW);

    Serial.print("Sensor: ");
    Serial.print(sensorValue);
    Serial.print(" | Alert: ");
    Serial.println(alertActive ? "ON" : "OFF");

    sendTelemetry(sensorValue, alertActive);
  }
}
