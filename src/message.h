#ifndef MESSAGE_h
#define MESSAGE_h

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>
#define USER_ID 12345678 // Remplacer par votre numéro de compte Free Mobile
#define USER_PASS "API_Free_Mobile" // Remplacer par votre clé API Free Mobile
#define MESSAGE_TEXT1 "Attention%20Presence%20Detecté%20!"
#define MESSAGE_TEXT2 "Seuil%20Dépassé%20!"

void messageSend(String msg);

#endif  // MESSAGE_h