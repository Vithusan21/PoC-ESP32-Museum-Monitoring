#ifndef SLEEP_MANAGER_H
#define SLEEP_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include "esp_sleep.h"

// Broche du capteur de présence (même que dans sensors.cpp)
#define PRESENCE_PIN 4

// Initialise le système de veille
void sleepManagerSetup();

// Entre en veille légère (20 min max ou détection présence)
void enterLightSleep();

#endif
