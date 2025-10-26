#include "config_server.h"
#include "sensors.h"
#include "alarm_manager.h"

const char* WIFI_SSID = "SSID";
const char* WIFI_PASS = "Password";

Preferences prefs;
WebServer server(80);

// --- Forward declarations
void handleRoot();
void handleConfigJson();
void handleSave();
void handleSensorsJson();
void handleResetAlarm();
void handleNotFound();

extern float seuilAccel;
extern float seuilGyro;
extern float lastTemperature;
extern float lastHumidity;
extern bool alarmActive;

// ===========================
//      HTML INTERFACE
// ===========================
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="fr">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Système de Surveillance - ESP32</title>
<style>
  :root {
    --bg: #f8f9fa;
    --card: #ffffff;
    --primary: #1f5b54;
    --accent: #2ba48a;
    --danger: #d9534f;
    --text: #333;
  }

  body {
    font-family: "Segoe UI", Roboto, Arial;
    background: var(--bg);
    margin: 0;
    padding: 16px;
    display: flex;
    flex-direction: column;
    align-items: center;
  }

  h1 {
    color: var(--primary);
    text-align: center;
    font-size: 1.8em;
    margin-top: 0.5em;
  }

  .card {
    background: var(--card);
    border-radius: 12px;
    box-shadow: 0 2px 10px rgba(0,0,0,0.1);
    padding: 20px;
    margin: 10px;
    width: 90%;
    max-width: 600px;
  }

  label {
    display: block;
    margin: 8px 0 4px;
    font-weight: 600;
  }

  input[type="number"] {
    width: 100%;
    padding: 8px;
    border: 1px solid #ccc;
    border-radius: 6px;
    font-size: 1em;
  }

  button {
    background: var(--primary);
    color: #fff;
    border: none;
    padding: 10px 16px;
    border-radius: 8px;
    font-size: 1em;
    cursor: pointer;
    margin-right: 8px;
    transition: 0.2s;
  }

  button:hover {
    background: var(--accent);
  }

  .status {
    margin-top: 10px;
    font-size: 0.95em;
    color: var(--text);
  }

  .sensor-box {
    display: flex;
    justify-content: space-between;
    flex-wrap: wrap;
    text-align: center;
    margin-top: 10px;
  }

  .sensor {
    background: var(--card);
    border-radius: 10px;
    padding: 12px;
    width: 45%;
    margin: 5px 0;
    box-shadow: 0 1px 6px rgba(0,0,0,0.08);
  }

  .sensor h2 {
    margin: 0;
    font-size: 1em;
    color: var(--primary);
  }

  .sensor p {
    font-size: 1.5em;
    margin: 4px 0;
    color: var(--text);
  }

  .alarm-status {
    text-align: center;
    padding: 14px;
    border-radius: 10px;
    font-weight: bold;
    color: white;
  }

  .alarm-ok {
    background: #2ba48a;
  }

  .alarm-active {
    background: var(--danger);
  }

  @media (max-width: 600px) {
    .sensor { width: 100%; }
  }
</style>
</head>
<body>
  <h1>Surveillance d'Œuvre d'Art</h1>

  <div class="card">
    <h2>Seuils Capteurs</h2>
    <label>Accélération (m/s²)</label>
    <input id="accel" type="number" step="0.01">
    <label>Rotation (°/s)</label>
    <input id="gyro" type="number" step="0.1">
    <div style="margin-top:10px;">
      <button id="saveBtn">💾 Enregistrer</button>
      <button id="reloadBtn" type="button">🔄 Recharger</button>
    </div>
    <div id="status" class="status"></div>
  </div>

  <div class="card">
    <h2>Données Environnementales</h2>
    <div class="sensor-box">
      <div class="sensor">
        <h2>Température</h2>
        <p id="temp">-- °C</p>
      </div>
      <div class="sensor">
        <h2>Humidité</h2>
        <p id="hum">-- %</p>
      </div>
    </div>
  </div>

  <div class="card">
    <h2>État de l'Alarme</h2>
    <div id="alarmBox" class="alarm-status alarm-ok">✅ Système sécurisé</div>
    <div style="margin-top:10px;">
      <button id="resetBtn">🚨 Réinitialiser l'alarme</button>
    </div>
  </div>

<script>
async function loadConfig(){
  const r = await fetch('/config.json');
  const cfg = await r.json();
  document.getElementById('accel').value = cfg.accel;
  document.getElementById('gyro').value  = cfg.gyro;
}

async function saveConfig(){
  const fd = new FormData();
  fd.append('accel', document.getElementById('accel').value);
  fd.append('gyro',  document.getElementById('gyro').value);
  const r = await fetch('/save', {method:'POST', body: fd});
  document.getElementById('status').textContent = r.ok ? 'Seuils sauvegardés' : 'Erreur sauvegarde';
}

async function resetAlarm(){
  const r = await fetch('/reset');
  const t = await r.text();
  alert(t);
}

async function refreshSensors(){
  const r = await fetch('/sensors.json');
  const d = await r.json();
  document.getElementById('temp').textContent = d.temp.toFixed(1) + ' °C';
  document.getElementById('hum').textContent  = d.hum.toFixed(1) + ' %';

  const alarmBox = document.getElementById('alarmBox');
  if(d.alarm){
    alarmBox.textContent = '⚠️ Alarme active !';
    alarmBox.className = 'alarm-status alarm-active';
  } else {
    alarmBox.textContent = '✅ Système sécurisé';
    alarmBox.className = 'alarm-status alarm-ok';
  }
}

document.getElementById('saveBtn').onclick = e=>{e.preventDefault();saveConfig();};
document.getElementById('reloadBtn').onclick = e=>{e.preventDefault();loadConfig();};
document.getElementById('resetBtn').onclick = e=>{e.preventDefault();resetAlarm();};
loadConfig();
setInterval(refreshSensors, 3000);
</script>
</body>
</html>
)rawliteral";

// ===========================
//         ROUTES
// ===========================
void handleRoot() { server.send_P(200, "text/html; charset=utf-8", INDEX_HTML); }

void handleConfigJson() {
  String json = "{";
  json += "\"accel\":" + String(seuilAccel, 3) + ",";
  json += "\"gyro\":"  + String(seuilGyro, 3);
  json += "}";
  server.send(200, "application/json", json);
}

void handleSave() {
  if (server.hasArg("accel")) seuilAccel = server.arg("accel").toFloat();
  if (server.hasArg("gyro"))  seuilGyro  = server.arg("gyro").toFloat();

  prefs.begin("cfg", false);
  prefs.putFloat("accel", seuilAccel);
  prefs.putFloat("gyro",  seuilGyro);
  prefs.end();

  server.send(200, "text/plain", "Seuils sauvegardés");
}

void handleSensorsJson() {
  String json = "{";
  json += "\"temp\":" + String(lastTemperature, 1) + ",";
  json += "\"hum\":" + String(lastHumidity, 1) + ",";
  json += "\"alarm\":" + String(alarmActive ? "true" : "false");
  json += "}";
  server.send(200, "application/json", json);
}

void handleResetAlarm() {
  alarmReset();
  server.send(200, "text/plain", "Alarme réinitialisée");
}
void handleNotFound() {
  server.send(404, "text/plain", "404 Not Found");
}

void startWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connexion WiFi");
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) {
    delay(300); Serial.print(".");
  }
  Serial.println();

  Serial.println("[WiFi] Connecté au réseau domestique.");

}

void configServerSetup() {
  prefs.begin("cfg", true);
  seuilAccel = prefs.getFloat("accel", seuilAccel);
  seuilGyro  = prefs.getFloat("gyro",  seuilGyro);
  prefs.end();

  startWifi();

  server.on("/", HTTP_GET, handleRoot);
  server.on("/config.json", HTTP_GET, handleConfigJson);
  server.on("/save", HTTP_POST, handleSave);
  server.on("/sensors.json", HTTP_GET, handleSensorsJson);
  server.on("/reset", HTTP_GET, handleResetAlarm);
  server.on("/reset-alarm", HTTP_GET, handleResetAlarm);
  server.onNotFound(handleNotFound);
  server.begin();

  Serial.println("[Server] HTTP prêt");
}

void configServerLoop() {
  server.handleClient();
}
