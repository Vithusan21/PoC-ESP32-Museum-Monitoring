#include "environment.h"

// === Définition DHT22 ===
#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// === Variables globales ===
float lastTemperature = 0.0f;
float lastHumidity = 0.0f;

void environmentSetup() {
  dht.begin();
  Serial.println("[DHT22] Capteur initialisé");
}

void environmentRead() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (!isnan(h) && !isnan(t)) {
    lastHumidity = h;
    lastTemperature = t;
  }
}
