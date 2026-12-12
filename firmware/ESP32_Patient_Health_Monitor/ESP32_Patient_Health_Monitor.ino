#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include <dht.h>

#define DHT11_PIN 18
#define DS18B20 5
#define REPORTING_PERIOD_MS     1000

float temperature, humidity, BPM, SpO2, bodytemperature;

/* Put your SSID & Password */
const char* ssid = "Alexahome";       // Remplacez par le nom du Wi-Fi (2.4 GHz)
const char* password = "12345678";    // Remplacez par le mot de passe du Wi-Fi

dht DHT;
PulseOximeter pox;
uint32_t tsLastReport = 0;
OneWire oneWire(DS18B20);
DallasTemperature sensors(&oneWire);

WebServer server(80);

void onBeatDetected()
{
  Serial.println("Beat!");
}

void setup() {
  Serial.begin(115200);
  pinMode(19, OUTPUT);
  delay(100);

  Serial.println("Connecting to ");
  Serial.println(ssid);

  // Connect to your local wi-fi network
  WiFi.begin(ssid, password);

  // Check wi-fi is connected to wi-fi network
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected..!");
  Serial.print("Got IP: ");  Serial.println(WiFi.localIP());

  server.on("/", handle_OnConnect);
  server.onNotFound(handle_NotFound);

  server.begin();
  Serial.println("HTTP server started");

  Serial.print("Initializing pulse oximeter..");

  if (!pox.begin()) {
    Serial.println("FAILED");
    for (;;);
  } else {
    Serial.println("SUCCESS");
    pox.setOnBeatDetectedCallback(onBeatDetected);
  }

  pox.setIRLedCurrent(MAX30100_LED_CURR_7_6MA);
}

void loop() {
  server.handleClient();
  pox.update();
  sensors.requestTemperatures();
  int chk = DHT.read11(DHT11_PIN);

  temperature = DHT.temperature;
  humidity = DHT.humidity;
  BPM = pox.getHeartRate();
  SpO2 = pox.getSpO2();
  bodytemperature = sensors.getTempCByIndex(0);

  if (millis() - tsLastReport > REPORTING_PERIOD_MS)
  {
    Serial.print("Room Temperature: ");
    Serial.print(DHT.temperature);
    Serial.println("°C");

    Serial.print("Room Humidity: ");
    Serial.print(DHT.humidity);
    Serial.println("%");

    Serial.print("BPM: ");
    Serial.println(BPM);

    Serial.print("SpO2: ");
    Serial.print(SpO2);
    Serial.println("%");

    Serial.print("Body Temperature: ");
    Serial.print(bodytemperature);
    Serial.println("°C");

    Serial.println("*********************************");
    Serial.println();

    tsLastReport = millis();
  }
}

void handle_OnConnect() {
  server.send(200, "text/html", SendHTML(temperature, humidity, BPM, SpO2, bodytemperature));
}

void handle_NotFound() {
  server.send(404, "text/plain", "Not found");
}

String SendHTML(float temperature, float humidity, float BPM, float SpO2, float bodytemperature) {
  String ptr = "<!DOCTYPE html><html lang='en'><head>";
  ptr += "<meta charset='UTF-8'>";
  ptr += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  ptr += "<title>ESP32 Patient Health Monitoring</title>";
  ptr += "<style>";
  ptr += ":root{--bg:#0f172a;--card-bg:#1e293b;--border:#334155;--text-main:#f8fafc;--text-label:#cbd5e1;--text-muted:#94a3b8;--badge-bg:rgba(255,255,255,0.08);--shadow:0 4px 20px rgba(0,0,0,0.25);}";
  ptr += "body.light{--bg:#f1f5f9;--card-bg:#ffffff;--border:#cbd5e1;--text-main:#0f172a;--text-label:#334155;--text-muted:#64748b;--badge-bg:#f1f5f9;--shadow:0 4px 16px rgba(15,23,42,0.08);}";
  ptr += "*{box-sizing:border-box;margin:0;padding:0;font-family:'Segoe UI',Roboto,Helvetica,Arial,sans-serif;}";
  ptr += "body{background:var(--bg);color:var(--text-main);padding:20px 16px;display:flex;flex-direction:column;align-items:center;transition:background 0.3s,color 0.3s;min-height:100vh;}";
  ptr += ".top-bar{width:100%;max-width:720px;display:flex;justify-content:flex-end;margin-bottom:10px;}";
  ptr += ".theme-btn{background:var(--card-bg);color:var(--text-main);border:1px solid var(--border);padding:8px 14px;border-radius:999px;font-size:0.8rem;font-weight:600;cursor:pointer;display:inline-flex;align-items:center;gap:6px;box-shadow:var(--shadow);}";
  ptr += "header{text-align:center;margin-bottom:24px;}";
  ptr += "h1{font-size:1.65rem;font-weight:700;letter-spacing:-0.5px;}";
  ptr += ".subtitle{font-size:0.85rem;color:var(--text-muted);margin-top:6px;display:inline-flex;align-items:center;gap:6px;}";
  ptr += ".dot{height:8px;width:8px;background:#10b981;border-radius:50%;display:inline-block;animation:pulse 1.8s infinite;}";
  ptr += ".section-title{width:100%;max-width:720px;font-size:0.75rem;text-transform:uppercase;letter-spacing:1.2px;color:var(--text-muted);margin:12px 0 10px;font-weight:600;}";
  ptr += ".grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(210px,1fr));gap:16px;width:100%;max-width:720px;}";
  ptr += ".card{background:var(--card-bg);border:1px solid var(--border);border-radius:16px;padding:20px;box-shadow:var(--shadow);transition:transform 0.25s ease,box-shadow 0.25s ease,border-color 0.25s ease,background 0.3s;cursor:pointer;-webkit-tap-highlight-color:transparent;}";
  ptr += ".card:hover,.card.active{transform:translateY(-4px);border-color:#60a5fa;box-shadow:0 10px 25px rgba(0,0,0,0.32);}";
  ptr += ".card-header{display:flex;justify-content:space-between;align-items:center;margin-bottom:14px;}";
  ptr += ".title-group{display:flex;align-items:center;gap:12px;}";
  ptr += ".icon-box{width:44px;height:44px;border-radius:12px;display:flex;align-items:center;justify-content:center;background:var(--badge-bg);flex-shrink:0;}";
  ptr += ".label{font-size:0.92rem;font-weight:600;color:var(--text-label);}";
  ptr += ".badge{font-size:0.68rem;padding:3px 8px;border-radius:999px;font-weight:700;background:var(--badge-bg);}";
  ptr += ".value{font-size:2.5rem;font-weight:700;line-height:1.1;}";
  ptr += ".unit{font-size:0.95rem;font-weight:500;color:var(--text-muted);margin-left:4px;}";
  ptr += ".card-desc{max-height:0;opacity:0;overflow:hidden;font-size:0.8rem;line-height:1.45;color:var(--text-muted);margin-top:0;padding-top:0;border-top:1px solid transparent;transition:all 0.3s ease;}";
  ptr += ".card:hover .card-desc,.card.active .card-desc{max-height:90px;opacity:1;margin-top:14px;padding-top:10px;border-top-color:var(--border);}";
  ptr += ".bpm .value,.bpm .badge{color:#f43f5e;}";
  ptr += ".spo2 .value,.spo2 .badge{color:#a855f7;}";
  ptr += ".body-temp .value,.body-temp .badge{color:#f97316;}";
  ptr += ".room-temp .value,.room-temp .badge{color:#eab308;}";
  ptr += ".room-hum .value,.room-hum .badge{color:#0ea5e9;}";
  ptr += ".refresh-btn{margin-top:28px;background:#2563eb;color:#fff;border:none;padding:12px 24px;border-radius:10px;font-size:0.95rem;font-weight:600;cursor:pointer;}";
  ptr += ".refresh-btn:hover{background:#1d4ed8;}";
  ptr += "footer{margin-top:auto;padding-top:32px;text-align:center;font-size:0.68rem;color:var(--text-muted);letter-spacing:0.4px;}";
  ptr += "@keyframes realHeartBeat{0%,100%{transform:scale(1);}14%{transform:scale(1.22);}28%{transform:scale(0.96);}42%{transform:scale(1.15);}70%{transform:scale(1);}}";
  ptr += "@keyframes breatheLungs{0%,100%{transform:scale(0.94);}50%{transform:scale(1.1);}}";
  ptr += "@keyframes mercuryRise{0%,100%{transform:scaleY(0.65);}50%{transform:scaleY(1);}}";
  ptr += "@keyframes dropBob{0%,100%{transform:translateY(0) scale(1);}50%{transform:translateY(-3px) scale(1.05);}}";
  ptr += "@keyframes pulse{0%,100%{opacity:1;}50%{opacity:0.55;}}";
  ptr += ".anim-organ-heart{transform-origin:center;animation:realHeartBeat 1.1s infinite ease-in-out;}";
  ptr += ".anim-lungs{transform-origin:center;animation:breatheLungs 3.2s infinite ease-in-out;}";
  ptr += ".anim-mercury{transform-origin:bottom;transform-box:fill-box;animation:mercuryRise 2.5s infinite ease-in-out;}";
  ptr += ".anim-drop{transform-origin:center;animation:dropBob 2.4s infinite ease-in-out;}";
  ptr += "</style></head><body>";

  ptr += "<div class='top-bar'><button class='theme-btn' id='themeToggle' onclick='toggleTheme()'>&#9728;&#65039; Light Mode</button></div>";
  ptr += "<header><h1>Patient Health Monitoring</h1>";
  ptr += "<div class='subtitle'><span class='dot'></span> ESP32 Local Server Active</div></header>";

  ptr += "<div class='section-title'>Vital Signs</div><div class='grid'>";

  ptr += "<div class='card bpm' onclick='this.classList.toggle(\"active\")'><div class='card-header'><div class='title-group'><div class='icon-box'>";
  ptr += "<svg class='anim-organ-heart' width='30' height='30' viewBox='0 0 64 64'><defs><radialGradient id='heartGrad' cx='40%' cy='35%' r='65%'><stop offset='0%' stop-color='#ff6b81'/><stop offset='60%' stop-color='#e11d48'/><stop offset='100%' stop-color='#881337'/></radialGradient></defs>";
  ptr += "<path d='M26 16V7c0-2 3-3 5-1l2 9M35 18l5-8c1.5-2 4.5-0.5 3.5 1.8L39 21M20 20l-4-6c-1.5-2 1-4 2.8-2.2l4.5 6' fill='none' stroke='#be123c' stroke-width='4.5' stroke-linecap='round'/>";
  ptr += "<path d='M32 17c-8-4-18 1-19 12-1 12 10 23 20 28 10-4 19-14 18-26-1-9-8-14-15-14-1.5 0-2.8.3-4 0z' fill='url(#heartGrad)'/>";
  ptr += "<path d='M28 23c2 6 0 13-3 19M30 31c4 3 7 6 9 11' fill='none' stroke='#fda4af' stroke-width='1.5' stroke-linecap='round' opacity='0.75'/>";
  ptr += "<ellipse cx='22' cy='27' rx='2.5' ry='5' transform='rotate(-20 22 27)' fill='#ffffff' opacity='0.45'/></svg>";
  ptr += "</div><span class='label'>Heart Rate</span></div><span class='badge'>PULSE</span></div>";
  ptr += "<div class='value'>" + String((int)BPM) + "<span class='unit'>BPM</span></div>";
  ptr += "<div class='card-desc'>Measures beats per minute via MAX30100. Normal resting range: 60&ndash;100 BPM.</div></div>";

  ptr += "<div class='card spo2' onclick='this.classList.toggle(\"active\")'><div class='card-header'><div class='title-group'><div class='icon-box'>";
  ptr += "<svg class='anim-lungs' width='30' height='30' viewBox='0 0 64 64'><defs><linearGradient id='lungGrad' x1='0%' y1='0%' x2='100%' y2='100%'><stop offset='0%' stop-color='#d8b4fe'/><stop offset='50%' stop-color='#9333ea'/><stop offset='100%' stop-color='#581c87'/></linearGradient></defs>";
  ptr += "<path d='M32 8v18M32 26l-9 7M32 26l9 7' fill='none' stroke='#c084fc' stroke-width='3.5' stroke-linecap='round'/>";
  ptr += "<path d='M27 21c-9 0-17 9-18 22-1 8 4 12 10 11 5-1 8-4 8-10V21z' fill='url(#lungGrad)'/>";
  ptr += "<path d='M37 21c9 0 17 9 18 22 1 8-4 12-10 11-5-1-8-4-8-10V21z' fill='url(#lungGrad)'/>";
  ptr += "<path d='M23 33l-5 5M21 40l-4 4M41 33l5 5M43 40l4 4' stroke='#f3e8ff' stroke-width='1.5' stroke-linecap='round' opacity='0.7'/></svg>";
  ptr += "</div><span class='label'>Blood Oxygen</span></div><span class='badge'>SpO2</span></div>";
  ptr += "<div class='value'>" + String((int)SpO2) + "<span class='unit'>%</span></div>";
  ptr += "<div class='card-desc'>Oxygen saturation level in blood (SpO2). Normal healthy range: 95&ndash;100%.</div></div>";

  ptr += "<div class='card body-temp' onclick='this.classList.toggle(\"active\")'><div class='card-header'><div class='title-group'><div class='icon-box'>";
  ptr += "<svg width='30' height='30' viewBox='0 0 64 64'><rect x='26' y='6' width='12' height='38' rx='6' fill='none' stroke='#fb923c' stroke-width='3'/><circle cx='32' cy='48' r='10' fill='none' stroke='#fb923c' stroke-width='3'/>";
  ptr += "<path d='M41 14h4M41 21h3M41 28h4M41 35h3' stroke='#fdba74' stroke-width='2' stroke-linecap='round'/>";
  ptr += "<circle cx='32' cy='48' r='7' fill='#ea580c'/><rect class='anim-mercury' x='29.5' y='14' width='5' height='32' rx='2.5' fill='#f97316'/></svg>";
  ptr += "</div><span class='label'>Body Temp.</span></div><span class='badge'>PATIENT</span></div>";
  ptr += "<div class='value'>" + String((int)bodytemperature) + "<span class='unit'>&deg;C</span></div>";
  ptr += "<div class='card-desc'>Patient core temperature via DS18B20 sensor. Normal range: 36.5&ndash;37.5&deg;C.</div></div>";

  ptr += "</div><div class='section-title'>Room Environment</div><div class='grid'>";

  ptr += "<div class='card room-temp' onclick='this.classList.toggle(\"active\")'><div class='card-header'><div class='title-group'><div class='icon-box'>";
  ptr += "<svg width='30' height='30' viewBox='0 0 64 64'><circle cx='44' cy='20' r='7' fill='#facc15' opacity='0.85'/><path d='M44 8v3M44 29v3M32 20h3M53 20h3M36 12l2 2M50 26l2 2M52 12l-2 2M38 26l-2 2' stroke='#fde047' stroke-width='2' stroke-linecap='round'/>";
  ptr += "<rect x='16' y='10' width='10' height='34' rx='5' fill='none' stroke='#eab308' stroke-width='2.8'/><circle cx='21' cy='48' r='8.5' fill='none' stroke='#eab308' stroke-width='2.8'/>";
  ptr += "<circle cx='21' cy='48' r='5.8' fill='#ca8a04'/><rect class='anim-mercury' x='19' y='18' width='4' height='28' rx='2' fill='#facc15'/></svg>";
  ptr += "</div><span class='label'>Room Temp.</span></div><span class='badge'>AMBIENT</span></div>";
  ptr += "<div class='value'>" + String((int)temperature) + "<span class='unit'>&deg;C</span></div>";
  ptr += "<div class='card-desc'>Ambient room temperature via DHT11 sensor. Ideal patient comfort: 20&ndash;24&deg;C.</div></div>";

  ptr += "<div class='card room-hum' onclick='this.classList.toggle(\"active\")'><div class='card-header'><div class='title-group'><div class='icon-box'>";
  ptr += "<svg class='anim-drop' width='30' height='30' viewBox='0 0 64 64'><defs><radialGradient id='waterGrad' cx='35%' cy='35%' r='65%'><stop offset='0%' stop-color='#7dd3fc'/><stop offset='55%' stop-color='#0284c7'/><stop offset='100%' stop-color='#0369a1'/></radialGradient></defs>";
  ptr += "<path d='M32 7C32 7 14 27 14 40c0 10 8 18 18 18s18-8 18-18C50 27 32 7 32 7z' fill='url(#waterGrad)'/>";
  ptr += "<path d='M23 36c-1 5 1 10 5 12' fill='none' stroke='#e0f2fe' stroke-width='3' stroke-linecap='round' opacity='0.8'/><circle cx='24' cy='29' r='2' fill='#ffffff' opacity='0.85'/></svg>";
  ptr += "</div><span class='label'>Room Humidity</span></div><span class='badge'>AIR</span></div>";
  ptr += "<div class='value'>" + String((int)humidity) + "<span class='unit'>%</span></div>";
  ptr += "<div class='card-desc'>Relative air moisture level in the room. Optimal indoor range: 40&ndash;60%.</div></div>";

  ptr += "</div><button class='refresh-btn' onclick='location.reload()'>Refresh Readings</button>";
  ptr += "<footer>&copy; 2026 &mdash; Done by AMEDE LEBLOND DJOUBI, KHADIJA SABIR, MOHAMMAD HAMID PATYALAI, HAJAR AMZIL</footer>";
  ptr += "<script>function toggleTheme(){document.body.classList.toggle('light');const isLight=document.body.classList.contains('light');document.getElementById('themeToggle').innerHTML=isLight?'&#127769; Dark Mode':'&#9728;&#65039; Light Mode';localStorage.setItem('theme',isLight?'light':'dark');}if(localStorage.getItem('theme')==='light'){toggleTheme();}</script>";
  ptr += "</body></html>";
  return ptr;
}