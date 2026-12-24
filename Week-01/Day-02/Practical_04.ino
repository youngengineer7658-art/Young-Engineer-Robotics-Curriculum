// ===================================================
// Young Engineer | Day 2 | Practical-4: Blink 2 RGB LEDs alternately
// Version: 2026-12-23 17:39
// ===================================================

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int blinkTime = 500;    // time for each LED in milliseconds

void setup() {
  Serial.begin(9600);
  Serial.println("Day02_P04 v2026-12-23 17:39");   // shows which code is loaded

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  // Step 1: LED 0 ON (Red), LED 1 OFF
  pixels.clear();
  pixels.setPixelColor(0, pixels.Color(255, 0, 0));   // LED 0 = Red
  pixels.show();
  delay(blinkTime);

  // Step 2: LED 1 ON (Blue), LED 0 OFF
  pixels.clear();
  pixels.setPixelColor(1, pixels.Color(0, 0, 255));   // LED 1 = Blue
  pixels.show();
  delay(blinkTime);
}
