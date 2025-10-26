#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <Adafruit_MPU6050.h>

// --- Seuils configurables ---
extern float seuilAccel;   // m/s²
extern float seuilGyro;    // °/s

// --- Mesures ---
extern int   presence;     // 0/1 sur GPIO 4
extern float accelDelta;
extern float gyroDelta;

void sensorsSetup();
void sensorsRead();

#endif
