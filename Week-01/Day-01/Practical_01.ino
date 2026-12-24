// ===================================================
// Young Engineer | Day 1 | Practical-1: Blink an RGB LED
// Version: 2026-12-21 21:52
// ===================================================

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(9600);
  Serial.println("Day01_P01 v2026-12-21 21:52");   // shows which code is loaded

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  // LED 0 (rightmost LED) ON - Red colour
  pixels.setPixelColor(0, pixels.Color(255, 0, 0));
  pixels.show();             // send the colour to the LED
  delay(500);                // wait 0.5 second

  // All LEDs OFF
  pixels.clear();
  pixels.show();
  delay(500);                // wait 0.5 second
}
