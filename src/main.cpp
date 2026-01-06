#include <Arduino.h>
#include <DallasTemperature.h>
#include <OneWire.h>

namespace {
constexpr uint8_t kTempPin = 4;   // D4 on ESP32 maps to GPIO4
constexpr uint8_t kRelayPin = 2;  // D2 on ESP32 maps to GPIO2
constexpr float kOnThresholdC = 30.0f;
constexpr float kOffThresholdC = 35.0f;
constexpr unsigned long kReadIntervalMs = 1000;

OneWire oneWire(kTempPin);
DallasTemperature sensors(&oneWire);

bool relayState = false;
unsigned long lastReadMs = 0;
}

void setup() {
  Serial.begin(9600);

  pinMode(kRelayPin, OUTPUT);
  digitalWrite(kRelayPin, LOW);

  sensors.begin();
  sensors.setWaitForConversion(true);
}

void loop() {
  const unsigned long now = millis();
  if (now - lastReadMs < kReadIntervalMs) {
    return;
  }
  lastReadMs = now;

  sensors.requestTemperatures();
  const float tempC = sensors.getTempCByIndex(0);

  if (tempC == DEVICE_DISCONNECTED_C) {
    Serial.println("DS18B20 not found");
    return;
  }

  if (!relayState && tempC < kOnThresholdC) {
    relayState = true;
  } else if (relayState && tempC >= kOffThresholdC) {
    relayState = false;
  }

  digitalWrite(kRelayPin, relayState ? HIGH : LOW);

  Serial.print("Temp C: ");
  Serial.print(tempC);
  Serial.print(" | Relay: ");
  Serial.println(relayState ? "ON" : "OFF");
}
