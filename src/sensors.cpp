#include "sensors.h"
#include "environment.h"
#include "alarm_manager.h"

Adafruit_MPU6050 mpu;

float seuilAccel = 0.3f;
float seuilGyro  = 5.0f;

int presence = 0;
float accelDelta = 0.0f;
float gyroDelta  = 0.0f;

sensors_event_t a_prev, g_prev, t_prev;
bool have_prev = false;

void sensorsSetup() {
  pinMode(4, INPUT);  // Capteur PIR

  if (!mpu.begin()) {
    Serial.println("Erreur : MPU6050 introuvable");
    while (1) delay(10);
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_94_HZ);

  sensors_event_t a, g, t;
  mpu.getEvent(&a, &g, &t);
  a_prev = a;
  g_prev = g;
  t_prev = t;
  have_prev = true;
}

void sensorsRead() {
  sensors_event_t a, g, t;
  mpu.getEvent(&a, &g, &t);
  presence = digitalRead(4);

  // Lire température/humidité
  environmentRead();

  if (have_prev) {
    accelDelta = max({
      fabsf(a.acceleration.x - a_prev.acceleration.x),
      fabsf(a.acceleration.y - a_prev.acceleration.y),
      fabsf(a.acceleration.z - a_prev.acceleration.z)
    });
    gyroDelta = max({
      fabsf(g.gyro.x - g_prev.gyro.x),
      fabsf(g.gyro.y - g_prev.gyro.y),
      fabsf(g.gyro.z - g_prev.gyro.z)
    });
  }

  // Détection mouvement
  if (accelDelta > seuilAccel || gyroDelta > seuilGyro) {
    if (!alarmActive) alarmTrigger();
  } else {
    alarmUpdate();
  }

  a_prev = a;
  g_prev = g;
  have_prev = true;
}
