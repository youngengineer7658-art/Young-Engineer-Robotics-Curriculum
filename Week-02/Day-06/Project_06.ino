// ===================================================
// Young Engineer | Day 6 | Project-6: LED Chaser
// Version: 2026-12-23 18:26
// ===================================================
// A light runs from LED 0 to LED 7, then back to LED 0,
// with a small tail behind it - like a running light!
// Every round the colour changes (using the colour wheel / Hue).

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int  speed = 80;            // time on each LED in ms (smaller = faster)
long hue   = 0;             // colour of the running light

void setup() {
  Serial.begin(9600);
  Serial.println("Day06_PR06 v2026-12-23 18:26");  // shows which code is loaded

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  uint32_t headColour = pixels.ColorHSV(hue);        // bright head
  uint32_t tailColour = pixels.ColorHSV(hue, 255, 40); // dim tail (same colour, low brightness)

  // ----- Run forward: LED 0 -> LED 7 -----
  for (int i = 0; i < NUMPIXELS; i++) {
    pixels.clear();
    pixels.setPixelColor(i, headColour);             // head
    if (i > 0) {
      pixels.setPixelColor(i - 1, tailColour);       // tail behind the head
    }
    pixels.show();
    delay(speed);
  }

  // ----- Run back: LED 7 -> LED 0 -----
  for (int i = NUMPIXELS - 1; i >= 0; i--) {
    pixels.clear();
    pixels.setPixelColor(i, headColour);             // head
    if (i < NUMPIXELS - 1) {
      pixels.setPixelColor(i + 1, tailColour);       // tail behind the head
    }
    pixels.show();
    delay(speed);
  }

  // Next round: move to the next colour on the colour wheel
  hue = hue + 8192;          // 65536 / 8 = 8 different colours
  if (hue >= 65536) {
    hue = 0;
  }
}
