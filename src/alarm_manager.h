#ifndef ALARM_MANAGER_H
#define ALARM_MANAGER_H

#include <Arduino.h>

extern bool alarmActive;     // true si l'alarme est déclenchée

void alarmSetup();           // Prépare la LED ou signal
void alarmTrigger();         // Allume la LED + active l'alarme
void alarmReset();           // Éteint la LED + désactive l'alarme
void alarmUpdate();          // Maintient l’état de la LED
bool isAlarmActive();        // Retourne l’état de l’alarme

#endif
