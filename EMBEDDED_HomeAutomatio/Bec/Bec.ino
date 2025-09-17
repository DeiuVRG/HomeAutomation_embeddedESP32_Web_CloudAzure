/*
   ESP-01  ·  server Wi-Fi pentru RELEU
   ────────────────────────────────────
   End-point-uri:
     ▸ GET /status            → {"relay":0|1}
     ▸ GET /toggle            → inversează releul & răspunde 0|1
     ▸ GET /set?state=0|1     → porneşte/opreşte & răspunde 0|1

   Cablaj (majoritatea kit-urilor “relay + ESP-01”):
     IN   ––>  GPIO0      (se ţine HIGH la boot → OK)
     VCC  ––>  5 V (modul releu)   &   3 V3 (ESP-01)
     GND  ––>  GND comun
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>

/* ─── Wi-Fi ─── */
const char* SSID = "iPhone - Andrei";
const char* PASS = "jocdesah10";

/* ─── Releu pe GPIO0 ─── */
const uint8_t RELAY_PIN  = 0;   // pin “IN” pe placa releului
#define RELAY_ACTIVE_HIGH 0     // 0 = HIGH porneşte releul

/* ─── Obiect server ─── */
ESP8266WebServer srv(80);

/* ─── Helpers ─── */
void setRelay(uint8_t on) {
#if RELAY_ACTIVE_HIGH
  digitalWrite(RELAY_PIN, on ? HIGH : LOW);
#else
  digitalWrite(RELAY_PIN, on ? LOW : HIGH);
#endif
}
uint8_t relayState() {
#if RELAY_ACTIVE_HIGH
  return digitalRead(RELAY_PIN);        // HIGH = 1
#else
  return !digitalRead(RELAY_PIN);       // LOW  = 1
#endif
}

/* ─── Handlere HTTP ─── */
void hStatus() { srv.send(200,"application/json","{\"relay\":"+String(relayState())+"}"); }
void hToggle() { uint8_t n=!relayState(); setRelay(n); srv.send(200,"text/plain",String(n)); }
void hSet() {
  if(!srv.hasArg("state")) { srv.send(400); return; }
  String s=srv.arg("state");  if(s!="0"&&s!="1"){srv.send(400);return;}
  setRelay(s.toInt()); srv.send(200,"text/plain",s);
}
void hRoot(){
  String pg=
    "<html><body><h2>ESP01 – releu</h2>"
    "<a href='/set?state=1'>ON</a><br>"
    "<a href='/set?state=0'>OFF</a><br>"
    "<a href='/toggle'>TOGGLE</a></body></html>";
  srv.send(200,"text/html",pg);
}

/* ─── setup ─── */
void setup(){
  pinMode(RELAY_PIN,OUTPUT); setRelay(0);      // releu OFF
  Serial.begin(115200);

  WiFi.begin(SSID,PASS);
  while(WiFi.status()!=WL_CONNECTED){Serial.print('.');delay(400);}
  Serial.printf("\n✓ ESP01 IP: %s\n",WiFi.localIP().toString().c_str());

  if(MDNS.begin("esp01-relay")) Serial.println("✓ mDNS: esp01-relay.local");
  srv.on("/",hRoot); srv.on("/status",hStatus);
  srv.on("/toggle",hToggle); srv.on("/set",hSet);
  srv.begin(); Serial.println("HTTP server pornit");
}
void loop(){ srv.handleClient(); MDNS.update(); }