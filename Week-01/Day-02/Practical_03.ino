// ===================================================
// Young Engineer | Day 2 | Practical-3: Blink 5 times using a for loop
// Version: 2026-12-21 22:06
// ===================================================

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(9600);
  Serial.println("Day02_P03 v2026-12-21 22:06");   // shows which code is loaded

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  // for loop: repeat the code inside { } 5 times
  // i starts at 1, and goes up by 1 each time until it reaches 5
  for (int i = 1; i <= 5; i++) {
    Serial.print("Blink number: ");
    Serial.println(i);       // shows 1, 2, 3, 4, 5

    // LED 0 ON - Red colour
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));
    pixels.show();
    delay(300);

    // LED OFF
    pixels.clear();
    pixels.show();
    delay(300);
  }

  // After 5 blinks, wait 2 seconds before starting again
  Serial.println("Done! Waiting 2 seconds...");
  delay(2000);
}
