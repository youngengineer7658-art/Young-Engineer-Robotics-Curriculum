// ===================================================
// Young Engineer | Day 1 | Project-1: LED Torch
// Version: 2026-12-21 21:58
// ===================================================

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

// setup() runs only ONCE.
// Our torch only needs to turn ON once, so all the code is here.
void setup() {
  Serial.begin(9600);
  Serial.println("Day01_PR01 v2026-12-21 21:58");  // shows which code is loaded

  pixels.begin();             // start the RGB LEDs
  pixels.setBrightness(100);  // bright torch - never go above 100 (safe for the board)

  pixels.fill(pixels.Color(255, 255, 255));  // all 8 LEDs White
  pixels.show();              // send the colour to the LEDs
}

// loop() runs again and again.
// Nothing to repeat here, so it stays empty.
void loop() {
}
