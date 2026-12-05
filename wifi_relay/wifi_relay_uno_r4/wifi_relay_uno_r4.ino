/*
  EngTecks - WiFi Relay Switch (Arduino UNO R4 WiFi version)
  Open a web page on your phone and switch a relay on or off.
  LOW-VOLTAGE LOADS ONLY (5V/12V lamp, LED strip, small fan).
  A plain UNO has no WiFi. This needs the UNO R4 WiFi.

  Wiring (Arduino UNO R4 WiFi):
    Relay module VCC -> 5V
    Relay module GND -> GND
    Relay module IN  -> D7
  Most cheap relay modules are ACTIVE LOW: the relay turns on when
  the pin goes LOW. If yours works backwards, set ACTIVE_LOW to false.
*/

#include <WiFiS3.h>

// ---------- TWEAK THESE 4 LINES ----------
const char* WIFI_NAME = "YOUR_WIFI_NAME";      // your WiFi name
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";  // your WiFi password
const int   RELAY_PIN = 7;                     // D7, change if you like
const bool  ACTIVE_LOW = true;                 // false if relay works backwards
// -----------------------------------------

bool lampOn = false;
WiFiServer server(80);

void driveRelay() {
  bool level = ACTIVE_LOW ? !lampOn : lampOn;
  digitalWrite(RELAY_PIN, level ? HIGH : LOW);
}

void sendPage(WiFiClient& c) {
  c.println("HTTP/1.1 200 OK");
  c.println("Content-Type: text/html");
  c.println("Connection: close");
  c.println();
  c.println("<!doctype html><html><head><meta name=viewport content='width=device-width,initial-scale=1'>");
  c.println("<title>EngTecks Relay</title></head><body style='font-family:sans-serif;text-align:center;padding:40px'>");
  c.println("<h1>Desk lamp</h1>");
  c.println(lampOn ? "<h2>ON</h2>" : "<h2>OFF</h2>");
  c.println("<p><a href='/on' style='font-size:28px;padding:16px 32px;background:#0a0;color:#fff;text-decoration:none;border-radius:10px'>Turn ON</a></p>");
  c.println("<p><a href='/off' style='font-size:28px;padding:16px 32px;background:#a00;color:#fff;text-decoration:none;border-radius:10px'>Turn OFF</a></p>");
  c.println("</body></html>");
}

void sendRedirect(WiFiClient& c) {
  c.println("HTTP/1.1 303 See Other");
  c.println("Location: /");
  c.println("Connection: close");
  c.println();
}

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  lampOn = false;
  driveRelay();

  Serial.print("Connecting to WiFi");
  WiFi.begin(WIFI_NAME, WIFI_PASS);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Open this address on your phone: http://");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("No WiFi. Check the name and password.");
  }
  server.begin();
  Serial.println("Web server started");
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  String req = client.readStringUntil('\n');
  req.trim();
  if (req.indexOf("/on") >= 0) {
    lampOn = true;
    driveRelay();
    sendRedirect(client);
  } else if (req.indexOf("/off") >= 0) {
    lampOn = false;
    driveRelay();
    sendRedirect(client);
  } else {
    sendPage(client);
  }
  delay(1);
  client.stop();
}
