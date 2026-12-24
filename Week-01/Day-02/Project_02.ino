// ===================================================
// Young Engineer | Day 2 | Project-2: SOS Light Signal
// Version: 2026-12-23 17:42
// ===================================================
// SOS in Morse code:  S = . . .   O = - - -   S = . . .
// Short blink (.) = 200 ms,  Long blink (-) = 600 ms

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(9600);
  Serial.println("Day02_PR02 v2026-12-23 17:42");  // shows which code is loaded

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
  pixels.clear();            // start with all LEDs OFF
  pixels.show();
}

void loop() {
  // ----- S : 3 short blinks -----
  for (int i = 0; i < 3; i++) {
    pixels.fill(pixels.Color(255, 0, 0));  // all LEDs Red
    pixels.show();
    delay(200);                            // short ON
    pixels.clear();
    pixels.show();
    delay(200);                            // gap
  }
  delay(400);                              // gap between letters

  // ----- O : 3 long blinks -----
  for (int i = 0; i < 3; i++) {
    pixels.fill(pixels.Color(255, 0, 0));  // all LEDs Red
    pixels.show();
    delay(600);                            // long ON
    pixels.clear();
    pixels.show();
    delay(200);                            // gap
  }
  delay(400);                              // gap between letters

  // ----- S : 3 short blinks -----
  for (int i = 0; i < 3; i++) {
    pixels.fill(pixels.Color(255, 0, 0));  // all LEDs Red
    pixels.show();
    delay(200);                            // short ON
    pixels.clear();
    pixels.show();
    delay(200);                            // gap
  }

  delay(1500);                             // pause before SOS repeats
}
