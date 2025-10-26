#include "sleep_manager.h"

void sleepManagerSetup() {
  pinMode(PRESENCE_PIN, INPUT);
  Serial.println("[SleepManager] Configuration GPIO pour réveil présence");
}

void enterLightSleep() {
  Serial.println("[SleepManager]  Préparation à la veille (20 min ou présence)");

  // --- Désactivation du Wi-Fi pour économiser l’énergie
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  delay(200);

  // --- Configuration du réveil par GPIO (PIR)
  esp_sleep_enable_ext0_wakeup((gpio_num_t)PRESENCE_PIN, 1); 

  // --- Configuration du réveil par minuterie (20 min)
  const uint64_t uS_TO_S_FACTOR = 1000000ULL;
  const uint64_t TIME_TO_SLEEP_S = 20ULL * 60ULL;
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP_S * uS_TO_S_FACTOR);

  Serial.println("[SleepManager]  Sauvegarde état et passage en veille...");
  esp_light_sleep_start();

  esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
  switch (cause) {
    case ESP_SLEEP_WAKEUP_EXT0:
      Serial.println("[SleepManager]  Réveil : Détection PIR !");
      break;
    case ESP_SLEEP_WAKEUP_TIMER:
      Serial.println("[SleepManager]  Réveil automatique (minuterie)");
      break;
    default:
      Serial.printf("[SleepManager] Réveil autre cause : %d\n", cause);
      break;
  }

  Serial.println("[SleepManager] Réactivation Wi-Fi...");
  WiFi.mode(WIFI_AP_STA);

  const char* AP_SSID = "ESP32_Paint";
  const char* AP_PASS = "12345678";
  if (WiFi.softAP(AP_SSID, AP_PASS)) {
    Serial.print("[SleepManager] AP actif. IP : ");
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println("[SleepManager] Erreur création AP !");
  }

  WiFi.begin("SSID", "password"); //wifi a configurer
  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 10000) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED)
    Serial.println("[SleepManager]  Wi-Fi maison reconnecté");
  else
    Serial.println("[SleepManager]  Échec de reconnexion Wi-Fi");

  // --- Réinitialise la broche PIR ---
  pinMode(PRESENCE_PIN, INPUT);
}
