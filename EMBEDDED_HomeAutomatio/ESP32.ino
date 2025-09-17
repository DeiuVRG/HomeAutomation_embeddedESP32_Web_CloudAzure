// #include <WiFi.h>
// #include <WebServer.h>
// #include <WiFiClientSecure.h>
// #include <PubSubClient.h>
// #include <time.h>

// /* ───── 1. Wi-Fi ───── */
// const char* SSID = "iPhone - Andrei";
// const char* PASS = "jocdesah10";

// /* ───── 2. ESP-01 (releu) ───── */
// const char* RELAY_HOST = "esp01-relay.local";   // sau IP „172.20.10.xx”
// const uint16_t RELAY_PORT = 80;

// /* ───── 3. Azure IoT Hub ───── */
// const char* HUB_HOST  = "proiectipIotHub.azure-devices.net";
// const char* DEVICE_ID = "Esp32";
// const char* MQTT_USER =
//   "proiectipIotHub.azure-devices.net/Esp32/?api-version=2020-09-30";
// const char* SAS_TOKEN =
//   "SharedAccessSignature "
//   "sr=proiectipIotHub.azure-devices.net%2Fdevices%2FEsp32"
//   "&sig=KbH%2BzvRt8kX1u4TJgFNabOrysSrMZF1FZNBosrI6Emk%3D"
//   "&se=2107910900";

// /* ───── 4. (opţional) Baltimore CA – nefolosit când setInsecure() ───── */
// const char CA_CERT[] PROGMEM = R"EOF(
// -----BEGIN CERTIFICATE-----
// MIIDdzCCAl+gAwIBAgIQALaWrUAQWwPpfW73Mx0b2TANBgkqhkiG9w0BAQsFADBo
// MQswCQYDVQQGEwJVUzETMBEGA1UEChMKR2xvYmFMU0IwMTENMAsGA1UECxMEU2l0
// ZTEbMBkGA1UEAxMSQmFsdGltb3JlIEN5YmVyVHJ1c3QgUm9vdDAeFw0wMTAyMTYx
// OTUzMTVaFw0yMTAyMTYxOTUzMTVaMGgxCzAJBgNVBAYTAlVTMRMwEQYDVQQKEwpH
// bG9iYUxTQjAxMQ0wCwYDVQQLEwRTaXRlMRswGQYDVQQDExJCYWx0aW1vcmUgQ3li
// ZXJUcnVzdCBSb290MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAr6FC
// G829bB3iWYcaAATTNtyuQIlpgfm1TdaQPS9Rwm1X5sRs7uPoBVYtYGfpdZ9Y17tu
// O0F2oRe8JEV1IyAJwIr6rF+aAJSUaXT5COKqKjPLYWzkkJ1S+MIfpMB112emsJ80
// uIuEhCkgb4teeB+7BCPDC4FV/kh6Iaaf/QK5Wlebx4odOi9Ni704KRbb4dPQ6S7R
// 5Bqqgez/swd6iBAbrBIsKR4OjgkI8LbeIvuCl4lP/MZjMo0H+qLj4NHfrLmh8c+g
// extCt6L5Nc72VpcSzFsX4ezxqd5tAy71xLLsiylG/8B/hQZAayt/9kJbtumFxYiP
// sScuRMKVaYj1q+TV+wIDAQABo0IwQDAPBgNVHRMBAf8EBTADAQH/MB0GA1UdDgQW
// BBTy7qR/z7CRk5TV+yGZrIqGww1W4TAOBgNVHQ8BAf8EBAMCAQYwDQYJKoZIhvcN
// AQELBQADggEBAKgzZ5zXgxf52RAoGga0lFQTKnpwrPUUrC+ZKahbzTqel6k70FZV
// AgeRcZ2hRGV/elH3FG7EOfJB6OGNmmk4PphNWLyW0/wO9dyKz1W9NnFmETU4c2+x
// 1uWqifdduyBmnd0m2RTIjAsuoAhyj5JKasFe+a2Ig4xp2PrO5yez1p0ddYbDgjaV
// rPD9dmc4IpRSLiSwlcEYt+/0g3aBUjgjv9GAhwE0GRmxIqPZX/1KQ7YyrM9hrAZB
// ncm6orrqPXrD5TxSwopLbCbPvFCQDbxpOxn2CYURmKcgcbQJ5sbDENfcW+f+d//Z
// uo2PP0RyhQ3vymT/lRSx4IM0nwwNm1XTu+fZG1Q=
// -----END CERTIFICATE-----
// )EOF";
  
// /* ───── 5. Obiecte globale ───── */
// WiFiClientSecure tls;      // client TLS
// PubSubClient    mqtt(tls); // MQTT peste TLS
// WiFiClient      http;      // HTTP spre ESP-01
// WebServer       srv(80);   // pagină locală

// /* ═══ Helpers HTTP → ESP-01 ═══ */
// bool relayReq(const char* url){
//   if(!http.connect(RELAY_HOST, RELAY_PORT)){Serial.println("[HTTP] FAIL");return false;}
//   http.printf("GET %s HTTP/1.1\r\nHost:%s\r\nConnection:close\r\n\r\n",url,RELAY_HOST);
//   bool ok = http.readStringUntil('\n').startsWith("HTTP/1.1 200");
//   while(http.connected()) if(http.readStringUntil('\n')=="\r") break;
//   http.stop(); return ok;
// }
// bool relayOn()     { return relayReq("/set?state=1"); }
// bool relayOff()    { return relayReq("/set?state=0"); }
// bool relayToggle() { return relayReq("/toggle");      }

// /* ═══ Pagina web locală ═══ */
// void hRoot()   { srv.sendHeader("Location","/panel"); srv.send(302); }
// void hPanel()  { srv.send(200,"text/html",
//   "<h2>ESP32 → Releu</h2>"
//   "<a href='/led/on'>ON</a> | "
//   "<a href='/led/off'>OFF</a> | "
//   "<a href='/led/toggle'>TOGGLE</a>"); }
// void hOn()     { relayOn()     ? srv.send(200,"text/plain","ON")     : srv.send(500); }
// void hOff()    { relayOff()    ? srv.send(200,"text/plain","OFF")    : srv.send(500); }
// void hToggle() { relayToggle() ? srv.send(200,"text/plain","TOGGLE") : srv.send(500); }

// /* ═══ Wi-Fi & timp ═══ */
// void connectWiFi(){
//   WiFi.begin(SSID, PASS);
//   while(WiFi.status()!=WL_CONNECTED){Serial.print('.');delay(400);}
//   Serial.printf("\n✓ Wi-Fi  %s\n",WiFi.localIP().toString().c_str());
// }
// void syncTime(){
//   configTime(0,0,"pool.ntp.org","time.nist.gov");
//   while(time(nullptr)<24*3600) delay(200);
// }

// /* ═══ MQTT (TLS nevalidat) ═══ */
// void mqttCallback(char*,byte* p,unsigned int l){
//   String cmd((char*)p,l); cmd.toUpperCase();
//   if(cmd=="ON"||cmd=="1")       relayOn();
//   else if(cmd=="OFF"||cmd=="0") relayOff();
//   else if(cmd=="TOGGLE")        relayToggle();
// }

// void connectMQTT(){
//   tls.setInsecure();                 // ← aceeaşi metodă care ţi-a mers
//   mqtt.setServer(HUB_HOST, 8883);
//   mqtt.setCallback(mqttCallback);

//   while(!mqtt.connected()){
//     if(mqtt.connect(DEVICE_ID, MQTT_USER, SAS_TOKEN)){
//       Serial.println("✓ MQTT connected");
//       mqtt.subscribe("devices/Esp32/messages/devicebound/#");
//       mqtt.publish("devices/Esp32/messages/events/","hello from ESP32");
//     }else{
//       Serial.printf("rc=%d → retry\n", mqtt.state());
//       delay(3000);
//     }
//   }
// }

// /* ═══ Setup ═══ */
// void setup(){
//   Serial.begin(115200);
//   connectWiFi();
//   syncTime();
//   connectMQTT();

//   srv.on("/",           hRoot);
//   srv.on("/panel",      hPanel);
//   srv.on("/led/on",     hOn);
//   srv.on("/led/off",    hOff);
//   srv.on("/led/toggle", hToggle);
//   srv.begin();

//   Serial.printf("\nHTTP gata: http://%s/panel\n",
//                 WiFi.localIP().toString().c_str());
//   Serial.println("Serial:  A=ON  S=OFF  T=TOGGLE");
// }

// /* ═══ Loop ═══ */
// void loop(){
//   srv.handleClient();
//   mqtt.loop();

//   if(Serial.available()){
//     switch(toupper(Serial.read())){
//       case 'A': if(relayOn())     Serial.println("[Serial] ON");     break;
//       case 'S': if(relayOff())    Serial.println("[Serial] OFF");    break;
//       case 'T': if(relayToggle()) Serial.println("[Serial] TOGGLE"); break;
//     }
//   }
// }

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <time.h>

/* --- Wi-Fi --- */
const char* SSID = "iPhone - Andrei";
const char* PASS = "jocdesah10";

/* --- ESP-01 (Releu 1) --- */
const char* RELAY_HOST = "esp01-relay.local";
const uint16_t RELAY_PORT = 80;

/* --- ESP-01 (Bulb/Bec) --- */
const char* BULB_HOST = "esp01-bulb.local";
const uint16_t BULB_PORT = 80;

/* --- ESP-01 (Releu 2) --- */
const char* RELAY2_HOST = "esp01-relay2.local";
const uint16_t RELAY2_PORT = 80;

/* --- Azure IoT Hub --- */
const char* HUB_HOST  = "proiectipIotHub.azure-devices.net";
const char* DEVICE_ID = "Esp32";
const char* MQTT_USER =
  "proiectipIotHub.azure-devices.net/Esp32/?api-version=2020-09-30";
const char* SAS_TOKEN =
  "SharedAccessSignature "
  "sr=proiectipIotHub.azure-devices.net%2Fdevices%2FEsp32"
  "&sig=KbH%2BzvRt8kX1u4TJgFNabOrysSrMZF1FZNBosrI6Emk%3D"
  "&se=2107910900";

/* --- Obiecte globale --- */
WiFiClientSecure tls;
PubSubClient mqtt(tls);
WiFiClient http;

/* ===== Helpers HTTP pentru Releu 1 ===== */
bool relayReq(const char* url){
  if(!http.connect(RELAY_HOST, RELAY_PORT)) return false;
  http.printf("GET %s HTTP/1.1\r\nHost:%s\r\nConnection:close\r\n\r\n",url,RELAY_HOST);
  bool ok = http.readStringUntil('\n').startsWith("HTTP/1.1 200");
  http.stop(); return ok;
}
bool relayOn()     { return relayReq("/set?state=1"); }
bool relayOff()    { return relayReq("/set?state=0"); }
bool relayToggle() { return relayReq("/toggle"); }

/* ===== Helpers HTTP pentru Bulb ===== */
bool bulbReq(const char* url){
  if(!http.connect(BULB_HOST, BULB_PORT)) return false;
  http.printf("GET %s HTTP/1.1\r\nHost:%s\r\nConnection:close\r\n\r\n",url,BULB_HOST);
  bool ok = http.readStringUntil('\n').startsWith("HTTP/1.1 200");
  http.stop(); return ok;
}
bool bulbOn()     { return bulbReq("/intrat"); }
bool bulbOff()    { return bulbReq("/iesit"); }
bool bulbToggle() { return bulbReq("/toggle"); }

/* ===== Helpers HTTP pentru Releu 2 ===== */
bool relay2Req(const char* url){
  if(!http.connect(RELAY2_HOST, RELAY2_PORT)) return false;
  http.printf("GET %s HTTP/1.1\r\nHost:%s\r\nConnection:close\r\n\r\n",url,RELAY2_HOST);
  bool ok = http.readStringUntil('\n').startsWith("HTTP/1.1 200");
  http.stop(); return ok;
}
bool relay2On()  { return relay2Req("/set?state=1"); }
bool relay2Off() { return relay2Req("/set?state=0"); }

/* ===== MQTT Callback ===== */
void mqttCallback(char*, byte* p, unsigned int l){
  String cmd((char*)p, l); cmd.trim(); cmd.toUpperCase();

  Serial.print("Comandă MQTT primită: ");
  Serial.println(cmd);

  // Releu 1
  if (cmd == "ON") relayOn();
  else if (cmd == "OFF") relayOff();
  else if (cmd == "TOGGLE") relayToggle();

  // Bulb
  else if (cmd == "INTRAT") bulbOn();
  else if (cmd == "IESIT")  bulbOff();
  else if (cmd == "TOGGLE2") bulbToggle();

  // Releu 2 (doar 0/1)
  else if (cmd == "RELAY2_1" || cmd == "1" || cmd == "RELEU2_ON")  relay2On();
  else if (cmd == "RELAY2_0" || cmd == "0" || cmd == "RELEU2_OFF") relay2Off();
}

/* ===== Conectare Wi-Fi & MQTT ===== */
void connectWiFi(){
  Serial.print("Conectare Wi-Fi ");
  WiFi.begin(SSID, PASS);
  while(WiFi.status()!=WL_CONNECTED){
    delay(400); Serial.print(".");
  }
  Serial.printf("\nConectat! IP: %s\n", WiFi.localIP().toString().c_str());
}
void syncTime(){
  configTime(0,0,"pool.ntp.org","time.nist.gov");
  while(time(nullptr)<24*3600) delay(200);
  Serial.println("Timp sincronizat.");
}
void connectMQTT(){
  tls.setInsecure();
  mqtt.setServer(HUB_HOST, 8883);
  mqtt.setCallback(mqttCallback);
  Serial.print("Conectare MQTT ");
  while(!mqtt.connected()){
    if(mqtt.connect(DEVICE_ID, MQTT_USER, SAS_TOKEN)){
      Serial.println("conectat!");
    }else{
      Serial.print(".");
      delay(1000);
    }
  }
  mqtt.subscribe("devices/Esp32/messages/devicebound/#");
}

/* ===== Generare număr aleator (temperatură) ===== */
float genereazaNumarAleator() {
  int valoare = random(250, 301); // 250–300
  return valoare / 10.0;          // [25.0 – 30.0]
}
void trimiteTemperaturaLaCloud(float temperatura) {
  char payload[64];
  snprintf(payload, sizeof(payload), "{\"temperatura\":%.1f}", temperatura);
  mqtt.publish("devices/Esp32/messages/events/", payload);
  Serial.print("Trimis catre cloud: ");
  Serial.println(payload);
}

void trimiteTemperaturaLaServer(float temperatura) {
  WiFiClient client;
  const char* server = "192.168.1.123"; // <-- pune aici IP-ul backendului tău
  const int port = 80;

  if (client.connect(server, port)) {
    String data = "temperatura=" + String(temperatura, 1);
    client.println("POST /backend/adauga_temperatura.php HTTP/1.1");
    client.println("Host: " + String(server));
    client.println("Content-Type: application/x-www-form-urlencoded");
    client.print("Content-Length: ");
    client.println(data.length());
    client.println();
    client.print(data);

    Serial.println("Temperatură trimisă prin HTTP: " + data);
    client.stop();
  } else {
    Serial.println("❌ Conexiune eșuată către backend");
  }
}

/* ===== Setup ===== */
void setup(){
  Serial.begin(115200);
  connectWiFi();
  syncTime();
  connectMQTT();
  randomSeed(time(nullptr));
  Serial.println("Serial releu1: A=ON S=OFF T=TOGGLE");
  Serial.println("Serial bec:   B=INTRAT N=IESIT M=TOGGLE");
  Serial.println("Serial releu2: Z=ON X=OFF");
}

/* ===== Loop ===== */
unsigned long lastMillis = 0;
const unsigned long interval = 5000; // 5 secunde

void loop(){
  mqtt.loop();

  unsigned long currentMillis = millis();
  if(currentMillis - lastMillis >= interval){
    lastMillis = currentMillis;
    float temperatura = genereazaNumarAleator();
    trimiteTemperaturaLaCloud(temperatura);
    trimiteTemperaturaLaServer(temperatura);
  }

  if(Serial.available()){
    char c = toupper(Serial.read());
    if(c=='A') { relayOn(); Serial.println("RELAY1 ON"); }
    if(c=='S') { relayOff(); Serial.println("RELAY1 OFF"); }
    if(c=='T') { relayToggle(); Serial.println("RELAY1 TOGGLE"); }
    if(c=='B') { bulbOn(); Serial.println("BULB INTRAT"); }
    if(c=='N') { bulbOff(); Serial.println("BULB IESIT"); }
    if(c=='M') { bulbToggle(); Serial.println("BULB TOGGLE"); }
    if(c=='Z') { relay2On(); Serial.println("RELAY2 ON"); }
    if(c=='X') { relay2Off(); Serial.println("RELAY2 OFF"); }
  }
}