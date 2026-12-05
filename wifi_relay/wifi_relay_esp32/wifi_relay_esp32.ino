/*
  EngTecks - WiFi Relay Switch (ESP32 version)
  Open a web page on your phone and switch a relay on or off.
  LOW-VOLTAGE LOADS ONLY (5V/12V lamp, LED strip, small fan).
  Never switch mains voltage with this breadboard setup.

  Wiring (ESP32 DevKit V1):
    Relay module VCC -> VIN (5V)
    Relay module GND -> GND
    Relay module IN  -> GPIO 26
  Most cheap relay modules are ACTIVE LOW: the relay turns on when
  the pin goes LOW. If yours works backwards, set ACTIVE_LOW to false.
*/

#include <WiFi.h>
#include <WebServer.h>

// ---------- TWEAK THESE 4 LINES ----------
const char* WIFI_NAME = "YOUR_WIFI_NAME";      // your WiFi name
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";  // your WiFi password
const int   RELAY_PIN = 26;                    // change to any output pin
const bool  ACTIVE_LOW = true;                 // false if relay works backwards
// -----------------------------------------

bool lampOn = false;
WebServer server(80);

void driveRelay() {
  bool level = ACTIVE_LOW ? !lampOn : lampOn;
  digitalWrite(RELAY_PIN, level ? HIGH : LOW);
}

String page() {
  String s = "<!doctype html><html><head><meta name=viewport content='width=device-width,initial-scale=1'>";
  s += "<title>EngTecks Relay</title></head><body style='font-family:sans-serif;text-align:center;padding:40px'>";
  s += "<h1>Desk lamp</h1><h2>";
  s += lampOn ? "ON" : "OFF";
  s += "</h2><p><a href='/on' style='font-size:28px;padding:16px 32px;background:#0a0;color:#fff;text-decoration:none;border-radius:10px'>Turn ON</a></p>";
  s += "<p><a href='/off' style='font-size:28px;padding:16px 32px;background:#a00;color:#fff;text-decoration:none;border-radius:10px'>Turn OFF</a></p>";
  s += "<p><a href='/status'>status</a></p></body></html>";
  return s;
}

void handleRoot()   { server.send(200, "text/html", page()); }
void handleOn()     { lampOn = true;  driveRelay(); server.sendHeader("Location", "/"); server.send(303); }
void handleOff()    { lampOn = false; driveRelay(); server.sendHeader("Location", "/"); server.send(303); }
void handleStatus() { server.send(200, "text/plain", lampOn ? "on" : "off"); }
void handleNotFound() { server.send(404, "text/plain", "not found"); }

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  lampOn = false;
  driveRelay();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASS);
  Serial.print("Connecting");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(400);
    Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Open this address on your phone: http://");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("No WiFi. Check the name and password.");
  }

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.on("/status", handleStatus);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}
