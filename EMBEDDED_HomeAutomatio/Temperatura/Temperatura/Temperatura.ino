#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <DHT.h>

/* Wi-Fi */
const char* SSID = "iPhone - Andrei";
const char* PASS = "jocdesah10";

/* DHT11 pe GPIO2 (pin 2 pe ESP-01) */
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

/* Server HTTP */
ESP8266WebServer srv(80);

/* HTTP Handler pentru /temp */
void hTemp() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  if (isnan(temp) || isnan(hum)) {
    srv.send(500, "application/json", "{\"error\":\"DHT fail\"}");
    return;
  }
  char buf[64];
  snprintf(buf, sizeof(buf), "{\"temperature\":%.1f,\"humidity\":%.1f}", temp, hum);
  srv.send(200, "application/json", buf);
}

/* Setup */
void setup() {
  dht.begin();
  Serial.begin(115200);

  WiFi.begin(SSID, PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(400); }

  if (MDNS.begin("esp01-dht")) Serial.println("mDNS esp01-dht.local pornit");

  srv.on("/temp", hTemp);     // handler pentru temperatură și umiditate

  srv.begin();
  Serial.println("ESP01 DHT11 activ la http://esp01-dht.local/temp");
}

/* Loop */
void loop() { srv.handleClient(); MDNS.update(); }