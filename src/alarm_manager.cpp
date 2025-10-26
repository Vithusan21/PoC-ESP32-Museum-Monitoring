#include "alarm_manager.h"

#define LED_PIN 2
bool alarmActive = false;

void alarmSetup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
}

void alarmTrigger() {
  if (!alarmActive) {
    alarmActive = true;
    digitalWrite(LED_PIN, HIGH);
    Serial.println("[ALARM] Déclenchée !");
  }
}

void alarmReset() {
  if (alarmActive) {
    alarmActive = false;
    digitalWrite(LED_PIN, LOW);
    Serial.println("[ALARM] Réinitialisée !");
  }
}

void alarmUpdate() {
  digitalWrite(LED_PIN, alarmActive ? HIGH : LOW);
}

bool isAlarmActive() {
  return alarmActive;
}
