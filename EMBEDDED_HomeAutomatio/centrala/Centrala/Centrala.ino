#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>

/* Wi-Fi */
const char* SSID = "iPhone - Andrei";
const char* PASS = "jocdesah10";

/* RELEU pe GPIO0 */
const uint8_t RELAY_PIN = 0;

/* Server HTTP */
ESP8266WebServer srv(80);

/* Helpers releu */
void relayOn()  { digitalWrite(RELAY_PIN, LOW); }
void relayOff() { digitalWrite(RELAY_PIN, HIGH);  }

/* HTTP Handlers */
void hRoot() {
  srv.send(200, "text/html", "<h2>ESP01 Releu 2</h2><a href='/set?state=1'>ON</a> | <a href='/set?state=0'>OFF</a>");
}
void hSet() {
  if (!srv.hasArg("state")) { srv.send(400); return; }
  String s = srv.arg("state");
  if (s == "1") { relayOn();  srv.send(200, "text/plain", "1"); }
  else if (s == "0") { relayOff(); srv.send(200, "text/plain", "0"); }
  else { srv.send(400); }
}

/* Setup */
void setup() {
  pinMode(RELAY_PIN, OUTPUT); relayOff();
  Serial.begin(115200);

  WiFi.begin(SSID, PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(400); }

  if (MDNS.begin("esp01-relay2")) Serial.println("mDNS esp01-relay2.local pornit");

  srv.on("/", hRoot);
  srv.on("/set", hSet);
  srv.begin();

  Serial.println("ESP01 releu 2 activ la http://esp01-relay2.local");
}

/* Loop */
void loop() { srv.handleClient(); MDNS.update(); }