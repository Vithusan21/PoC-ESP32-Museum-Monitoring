#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include <Arduino.h>
#include <DHT.h>

extern float lastTemperature;   // °C
extern float lastHumidity;      // %
extern DHT dht;                 // Capteur DHT22 global

void environmentSetup();        // Initialisation du capteur DHT22
void environmentRead();         // Lecture et mise à jour de la température et humidité

#endif
