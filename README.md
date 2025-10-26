# Système de Surveillance d’Œuvre d’Art pour Musée et Analyse de Consommation Énergétique (ESP32)

Ce projet a été réalisé dans le cadre d’un projet académique à l’ESIEA, dans le domaine des systèmes embarqués.  
L’objectif est de concevoir un **système IoT intelligent** destiné à la **surveillance d’œuvres d’art dans un musée**, utilisant une carte **ESP32**.  
Le système est capable de détecter la présence et le mouvement, de mesurer la température et l’humidité ambiante, d’envoyer des alertes SMS en cas d’anomalie, et d’analyser sa propre consommation énergétique pour une utilisation durable.

---

## Objectifs du projet

- Assurer la **sécurité des œuvres d’art** exposées en détectant tout mouvement ou manipulation.  
- Surveiller l’environnement (température et humidité) pour préserver les conditions idéales de conservation.  
- Alerter automatiquement le personnel du musée en cas d’incident (choc, présence anormale, variation climatique).  
- Réduire la consommation énergétique grâce à un mode veille intelligent.  
- Fournir une interface Web locale pour la configuration et la supervision.  
- Étudier et analyser la consommation d’énergie du système à l’aide d’un oscilloscope.

---

## Composants matériels utilisés

| Composant | Fonction | Technologie / Communication | Broche(s) |
|------------|-----------|-----------------------------|------------|
| ESP32 WROOM 32 | Microcontrôleur principal | Wi-Fi / Bluetooth | - |
| DHT22 | Température et humidité | One-Wire numérique | GPIO 15 |
| MPU6050 | Accéléromètre + Gyroscope | I²C | SDA (21), SCL (22) |
| Capteur PIR | Détection de présence | Numérique | GPIO 4 |
| LED | Indicateur d’alarme | Numérique | GPIO 2 |

---

## Logiciels et bibliothèques

- PlatformIO sous Visual Studio Code  
- Framework Arduino  
- Adafruit DHT Sensor Library  
- Adafruit MPU6050 Library  
- ArduinoJson  
- HTTPClient  
- WiFi.h  

---

## Structure du code

```
/src
 ├── main.cpp               → Programme principal
 ├── environment.cpp/.h     → Lecture du capteur DHT22
 ├── sensors.cpp/.h         → Lecture du MPU6050 et PIR
 ├── alarm_manager.cpp/.h   → Gestion de la LED d’alarme
 ├── message.cpp/.h         → Envoi des SMS Free Mobile
 ├── config_server.cpp/.h   → Interface Web et configuration
 ├── sleep_manager.cpp/.h   → Gestion du mode veille
 └── secrets_example.h      → Exemple de fichier de configuration privée
```

---

## Installation et configuration

### 1. Clonage du dépôt
```bash
git clone https://github.com/<votre-nom-utilisateur>/<nom-du-depot>.git
cd <nom-du-depot>
```

### 2. Installation des bibliothèques
Les dépendances nécessaires sont listées dans `platformio.ini` :
```
lib_deps =
    WiFi@>=2.0.0
    HTTPClient@>=2.0.0
    https://github.com/bblanchon/ArduinoJson@7.4.2
    adafruit/Adafruit MPU6050@^2.2.6
    adafruit/Adafruit Unified Sensor@^1.1.14
    adafruit/DHT sensor library@^1.4.6
```

### 3. Configuration Wi-Fi et identifiants API

Avant le téléversement, ouvrez `message.h` et remplacez les valeurs suivantes :

```cpp
#define USER_ID 12345678              // Remplacer par votre identifiant Free Mobile
#define USER_PASS "API_Free_Mobile"   // Remplacer par votre clé API Free Mobile
```

Dans `config_server.cpp`, modifiez également les identifiants Wi-Fi :
```cpp
#define WIFI_SSID "Nom_de_votre_WiFi"
#define WIFI_PASS "Mot_de_passe_WiFi"
```

Créez un fichier `secrets.h` (ajouté à `.gitignore`) pour stocker vos identifiants personnels sans les publier.

---

## Fonctionnement général du système

1. Initialisation de tous les capteurs (DHT22, MPU6050, PIR, LED).  
2. Connexion de l’ESP32 au réseau Wi-Fi et création d’un point d’accès local pour la configuration.  
3. Surveillance continue :
   - DHT22 → température et humidité  
   - MPU6050 → mouvements ou chocs  
   - PIR → présence humaine devant l’œuvre  
4. Si une anomalie est détectée (mouvement, température anormale, humidité excessive) → envoi d’un **SMS d’alerte** au personnel.  
5. Passage en **veille légère automatique** en cas d’inactivité pour économiser l’énergie.  
6. Réveil par **détection PIR** ou **minuterie** (20 minutes).  
7. Interface Web pour consulter les données et modifier les seuils.

---

## Interface Web

Accessible depuis :
- `http://192.168.4.1` (mode AP)  
- ou depuis l’adresse IP locale (mode STA).

L’interface affiche :
- La température et l’humidité en temps réel.  
- L’état du système d’alarme.  
- Les seuils d’accélération et de rotation configurables.  
- Un bouton pour réinitialiser l’alarme.

---

## Analyse de la consommation énergétique

Les mesures ont été effectuées avec un oscilloscope Digilent Analog Discovery 2 et une batterie 1000 mAh.  
Chaque scénario correspond à un état du système.

| Scénario | Durée | Énergie (mJ) | Courant moyen | Autonomie estimée |
|-----------|--------|---------------|----------------|--------------------|
| Repos (aucune activité) | 2,2 s | 259,3 | ≈118 mA | ~8,5 h |
| Démarrage | 1,3 s | 160,1 | ≈123 mA | ~8,1 h |
| Présence détectée (sans alerte) | variable | — | ≈130 mA | ~7,5 h |
| Envoi SMS | 80 ms | 9,85 | — | impact négligeable |

---

## Tests réalisés

- Détection PIR et activation du MPU6050.  
- Envoi d’alerte SMS via API Free Mobile.  
- Vérification du mode veille et du réveil automatique.  
- Mesure de la consommation dans différents états du système.  
- Validation de la stabilité du serveur Web embarqué.  

---

## Problèmes connus

- Sur certaines cartes ESP32, la reconnexion Wi-Fi échoue après la mise en veille.  
- La mesure énergétique n’a pas pu être effectuée sur la version finale du code à cause d’un dysfonctionnement Wi-Fi.  
- Les seuils du MPU6050 nécessitent parfois un ajustement selon le montage mécanique.  

---

## Pistes d’amélioration

- Intégration d’une base de données externe (Firebase ou InfluxDB).  
- Notification alternative via Telegram, email ou MQTT.  
- Affichage graphique des mesures (interface web améliorée).  
- Alimentation solaire pour un usage autonome dans les musées.  

---


## Avertissement

Ce dépôt est publié à titre éducatif et démonstratif uniquement.  
Toute reproduction, distribution ou utilisation commerciale non autorisée est interdite.  
Les auteurs déclinent toute responsabilité en cas d’utilisation inappropriée ou de dommages matériels.

---

## Remarques finales

Les analyses de consommation ont été effectuées sur la version 1 du code (sans LED ni DHT22).  
Sur la version 2 finale, les mesures n’ont pas pu être réalisées car le Wi-Fi de l’ESP32 ne fonctionnait plus, même avec une seconde carte d’alimentation 5V.  
Les résultats présentés ici proviennent donc de la première version fonctionnelle.
