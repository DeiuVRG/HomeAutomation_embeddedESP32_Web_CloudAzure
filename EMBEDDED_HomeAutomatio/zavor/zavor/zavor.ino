#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>

/* Wi-Fi */
const char* SSID = "iPhone - Andrei";
const char* PASS = "jocdesah10";

/* LED GPIO0 */
const uint8_t LED_PIN = 0;

/* Server HTTP */
ESP8266WebServer srv(80);

/* Helpers LED */
void ledOn() { digitalWrite(LED_PIN, HIGH); }
void ledOff() { digitalWrite(LED_PIN, LOW); }
void ledToggle() { digitalWrite(LED_PIN, !digitalRead(LED_PIN)); }

/* HTTP Handlers noi (Intrat/Iesit) */
void hIntrat() { ledOn(); srv.send(200, "text/plain", "INTRAT"); }
void hIesit() { ledOff(); srv.send(200, "text/plain", "IESIT"); }
void hToggle() { ledToggle(); srv.send(200, "text/plain", "TOGGLE"); }

/* Setup */
void setup() {
  pinMode(LED_PIN, OUTPUT); ledOff();
  Serial.begin(115200);

  WiFi.begin(SSID, PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(400); }

  if (MDNS.begin("esp01-bulb")) Serial.println("mDNS esp01-bulb.local pornit");

  srv.on("/intrat", hIntrat);
  srv.on("/iesit", hIesit);
  srv.on("/toggle", hToggle);
  srv.begin();

  Serial.println("ESP01 bec activ la http://esp01-bulb.local");
}

/* Loop */
void loop() { srv.handleClient(); MDNS.update(); }