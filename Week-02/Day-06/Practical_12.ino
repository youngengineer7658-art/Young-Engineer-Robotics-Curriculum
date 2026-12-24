// ===================================================
// Young Engineer | Day 6 | Practical-12: Rainbow pattern
// Version: 2026-12-23 18:24
// ===================================================
// Colours can also be chosen by "Hue" (colour wheel number):
//   0      = Red
//   21845  = Green
//   43690  = Blue
//   65535  = back to Red
// pixels.ColorHSV(hue) gives the colour for that hue.
// Each LED gets a different hue, and all hues move -> a moving rainbow!

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(9600);
  Serial.println("Day06_P12 v2026-12-23 18:24");  // shows which code is loaded

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  // Move the starting colour around the colour wheel (0 to 65535)
  for (long startHue = 0; startHue < 65536; startHue = startHue + 256) {

    // Give each of the 8 LEDs its own colour (spread over the wheel)
    for (int i = 0; i < NUMPIXELS; i++) {
      long hue = startHue + (i * 65536L / NUMPIXELS);
      pixels.setPixelColor(i, pixels.gamma32(pixels.ColorHSV(hue)));
      // gamma32() makes the colours look more natural to our eyes
    }

    pixels.show();           // send all colours to the LEDs
    delay(10);               // speed of the rainbow (bigger = slower)
  }
}
