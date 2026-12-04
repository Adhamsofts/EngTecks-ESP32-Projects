// EngTecks - Project 1: ESP32 Auto Night Light
// A light sensor (LDR) controls an LED. The darker the room, the brighter the LED.
//
// Wiring:
//   3V3 -> LDR -> (junction) -> GPIO 34
//   junction -> 10k resistor -> GND
//   GPIO 4 -> 220 ohm resistor -> LED long leg (anode); LED short leg -> GND
//
// Tested to compile with the Arduino-ESP32 core 3.x or newer (uses ledcAttach).

const int LDR_PIN = 34;   // input-only ADC1 pin, fine to use while WiFi is on later
const int LED_PIN = 4;    // PWM output to the LED

const int PWM_FREQ = 5000;   // 5 kHz, no visible flicker
const int PWM_BITS = 8;      // duty range 0..255

// Calibrate these two numbers with your own sensor and room.
// Open the Serial Monitor, cover the LDR for DARK_READING, shine a lamp for BRIGHT_READING.
const int DARK_READING   = 300;    // reading in a dark room (0..4095)
const int BRIGHT_READING = 3000;   // reading in a bright room

int smoothed = 0;

int readLight() {
  long sum = 0;
  for (int i = 0; i < 16; i++) {   // average 16 samples to remove noise
    sum += analogRead(LDR_PIN);
    delay(2);
  }
  return sum / 16;
}

void setup() {
  Serial.begin(115200);
  ledcAttach(LED_PIN, PWM_FREQ, PWM_BITS);
  smoothed = readLight();
}

void loop() {
  int light = readLight();

  // Smooth the reading a little more so the LED fades instead of jumping.
  smoothed = (smoothed * 7 + light) / 8;

  // Dark -> bright LED, bright room -> LED off.
  int duty = map(smoothed, DARK_READING, BRIGHT_READING, 255, 0);
  duty = constrain(duty, 0, 255);
  ledcWrite(LED_PIN, duty);

  Serial.print("light=");
  Serial.print(smoothed);
  Serial.print("  led=");
  Serial.println(duty);

  delay(50);
}
