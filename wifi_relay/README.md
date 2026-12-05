# WiFi Relay Switch - ESP32 and Arduino UNO R4 WiFi

Turn any low-voltage lamp into a WiFi lamp. The board joins your WiFi, runs a small
web server on port 80, and a page on your phone switches a relay on or off.
No cloud, no app, no account, no subscription.

Video: https://youtu.be/JfuHhhMdIVU

## What you need

- ESP32 DevKit V1 (ESP-WROOM-32) or Arduino UNO R4 WiFi
- 1-channel relay module, 5V coil, with an IN pin
- A low-voltage load: 5V or 12V lamp, LED strip, small fan
- 3 jumper wires
- USB power

A plain Arduino UNO has no WiFi. The UNO R4 WiFi does.

## Wiring

ESP32 DevKit V1:

| Relay module | ESP32 |
| --- | --- |
| VCC | VIN (5V) |
| GND | GND |
| IN | GPIO 26 |

Arduino UNO R4 WiFi:

| Relay module | UNO R4 WiFi |
| --- | --- |
| VCC | 5V |
| GND | GND |
| IN | D7 |

Three wires on each board. Nothing else.

## Code

- `wifi_relay_esp32/wifi_relay_esp32.ino` - uses WiFi.h and WebServer.h
- `wifi_relay_uno_r4/wifi_relay_uno_r4.ino` - uses WiFiS3.h and answers the request by hand

Both were compiled with arduino-cli before publishing:

- ESP32: fqbn `esp32:esp32:esp32`, esp32 core 4.0.0, 75 percent of flash
- UNO R4 WiFi: fqbn `arduino:renesas_uno:unor4wifi`, renesas_uno 1.6.0, 23 percent of flash

## Tweak it

Both sketches have four lines marked `TWEAK THESE`:

1. `WIFI_NAME` - your WiFi name
2. `WIFI_PASS` - your WiFi password
3. `RELAY_PIN` - 26 on the ESP32, 7 on the UNO R4 WiFi
4. `ACTIVE_LOW` - true for most cheap relay modules. If the lamp turns on when you press OFF, set it to false.

Other easy changes:

- Lamp back on after a power cut: set `lampOn = true;` before `setup()` runs.
- Add a wall button: one more pin with `INPUT_PULLUP`, and `lampOn = !lampOn;` in the loop.
- Change the page text or colors: the `page()` function on the ESP32, `sendPage()` on the UNO R4.

## How to use it

1. Upload the sketch for your board.
2. Open the Serial Monitor at 115200 baud (9600 on the UNO R4 sketch).
3. The board prints an address like `http://192.168.1.42`.
4. Open that address in a phone browser on the same WiFi.
5. Tap ON or OFF.

If nothing prints, the WiFi name or password is wrong. If the page loads but the relay
does not click, check `ACTIVE_LOW` and the IN wire.

## Safety

This project switches low voltage only: 5V or 12V lamps, LED strips, small fans.
Do not switch mains voltage with a breadboard setup. A relay clicking does not make
mains wiring safe. If you are not sure how to work around mains, stop and ask someone
who does.

## Photo credits

- ESP32 DevKit photo: Ubahnverleih, Wikimedia Commons, CC0 1.0
- Arduino UNO R4 WiFi photo: Lomrjyo, Wikimedia Commons, CC BY-SA 4.0
