// ===================================================
// Young Engineer | Day 1 | Practical-2: Change RGB LED blink speed
// Version: 2026-12-21 21:56
// ===================================================

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int blinkTime = 100;    // blink speed in milliseconds (1000 ms = 1 second)
                        // Try: 1000 = slow, 500 = medium, 100 = fast

void setup() {
  Serial.begin(9600);
  Serial.println("Day01_P02 v2026-12-21 21:56");   // shows which code is loaded

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  // LED 0 ON - Red colour
  pixels.setPixelColor(0, pixels.Color(255, 0, 0));
  pixels.show();
  delay(blinkTime);          // wait for blinkTime

  // All LEDs OFF
  pixels.clear();
  pixels.show();
  delay(blinkTime);          // wait for blinkTime
}
