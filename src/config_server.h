#ifndef CONFIG_SERVER_H
#define CONFIG_SERVER_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>


// === Fonctions publiques ===
void configServerSetup();   // Démarrage Wi-Fi + serveur HTTP
void configServerLoop();    // À appeler dans loop()

#endif
