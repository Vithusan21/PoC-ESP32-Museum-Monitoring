#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include "esp_sleep.h"

// --- Modules du projet ---
#include "config_server.h"
#include "sensors.h"
#include "environment.h"
#include "message.h"
#include "sleep_manager.h"
#include "alarm_manager.h"

// --- Variables globales ---
static bool smsEnvoyeMouvement = false;
static bool smsEnvoyeTemperature = false;
static bool smsEnvoyeHumidite = false;

void setup() {
  Serial.begin(115200);
  Serial.println("[Setup] Démarrage du système...");

  // === Initialisation des modules ===
  configServerSetup();   
  environmentSetup();    
  sensorsSetup();       
  alarmSetup();         
  sleepManagerSetup();   

  Serial.println("[Setup] Système prêt.");
}


void loop() {
  configServerLoop();   
  sensorsRead();       
  alarmUpdate();    


  if (accelDelta > seuilAccel || gyroDelta > seuilGyro) {
    if (!smsEnvoyeMouvement) {
      Serial.println("[ALERTE] Mouvement détecté !");
      messageSend(MESSAGE_TEXT1); 
      smsEnvoyeMouvement = true;
      alarmTrigger(); 
    }
  } else {
    smsEnvoyeMouvement = false;
  }

  const float TEMP_MAX = 28.0, TEMP_MIN = 15.0;
  const float HUM_MAX = 70.0, HUM_MIN = 30.0;

  if ((lastTemperature > TEMP_MAX || lastTemperature < TEMP_MIN) && !smsEnvoyeTemperature) {
    Serial.println("[ALERTE] Température anormale !");
    messageSend("Alerte%20Température%20anormale%20!");
    smsEnvoyeTemperature = true;
  }

  if ((lastHumidity > HUM_MAX || lastHumidity < HUM_MIN) && !smsEnvoyeHumidite) {
    Serial.println("[ALERTE] Humidité anormale !");
    messageSend("Alerte%20Humidité%20anormale%20!");
    smsEnvoyeHumidite = true;
  }

  if (lastTemperature <= TEMP_MAX && lastTemperature >= TEMP_MIN) smsEnvoyeTemperature = false;
  if (lastHumidity <= HUM_MAX && lastHumidity >= HUM_MIN) smsEnvoyeHumidite = false;

  if (presence == LOW && !isAlarmActive()) {
    Serial.println("[Main] Aucune activité -> Passage en veille légère");
    enterLightSleep(); 
  } else if (isAlarmActive()) {
    Serial.println("[Main] Alarme active : le système reste éveillé !");
  }

  delay(2000); 
}
