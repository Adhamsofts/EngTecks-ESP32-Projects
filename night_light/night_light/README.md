# ESP32 Auto Night Light (EngTecks Project 1)

A light sensor (LDR) controls an LED. The darker the room, the brighter the LED.

## Parts
- ESP32 dev board (ESP32 DevKit style)
- LDR (light dependent resistor)
- 10k ohm resistor
- 1 LED
- 220 ohm resistor
- Breadboard and jumper wires

## Wiring
```
3V3 ---[ LDR ]---+--- GPIO 34
                 |
               [10k]
                 |
                GND

GPIO 4 ---[220 ohm]---|>|--- GND      (LED long leg toward the resistor)
```

## Upload
1. Install the Arduino IDE and the "esp32 by Espressif Systems" board package (version 3.x or newer).
2. Select board "ESP32 Dev Module" and open `night_light.ino`.
3. Upload, then open the Serial Monitor at 115200 baud.

## Calibrate
Cover the LDR and note the `light=` number, then shine a lamp on it and note that number.
Put them in `DARK_READING` and `BRIGHT_READING` at the top of the sketch.

## Troubleshooting
- LED never turns off: swap the two numbers or check the LDR is on the 3V3 side.
- LED stays dim: check the resistor is 10k and the LED is the right way round.

The sketch compiles for `esp32:esp32:esp32` (arduino-esp32 core). Not yet tested on a physical board by the author of this repo's automation.
