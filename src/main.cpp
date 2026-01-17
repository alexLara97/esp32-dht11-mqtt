#include <Arduino.h>
#include "secrets.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include "DHTesp.h"

//Pin LED
const int led = 25;

// Wifi Configuration network
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASS;
const char* mqtt_server = MQTT_SERVER;

WiFiClient espClient;
PubSubClient client(espClient);

DHTesp dht;

void reconnect() {
  while (!client.connected()) {
    if (client.connect("ESP32_Sensor")) {
      Serial.println("MQTT connected");
    } else {
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(led, OUTPUT);
  String thisBoard = ARDUINO_BOARD;

  dht.setup(14, DHTesp::DHT11);

  // Wifi connect
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(led, LOW);
    delay(500);
    Serial.print(".");
    digitalWrite(led, HIGH);
    delay(500);
  }
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  static unsigned long lastMsg = 0;
  if (millis() - lastMsg > 5000){
    lastMsg = millis();
    float humidity = dht.getHumidity();
    float temperature = dht.getTemperature();
    if (!isnan(humidity) && !isnan(temperature)) {
      // Data Published
      client.publish("casa/habitacion/temperatura", String(temperature).c_str());
      client.publish("casa/habitacion/humedad", String(humidity).c_str());
      Serial.println("Data Published in MQTT");
    }
  }

}