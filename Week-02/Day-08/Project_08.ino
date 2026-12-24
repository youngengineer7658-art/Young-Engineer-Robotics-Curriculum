// ===================================================
// Young Engineer | Day 8 | Project-8: Pedestrian Crossing Signal
// Version: 2026-12-23 18:51
// ===================================================
// Normally the signal is GREEN for cars.
// A person who wants to cross the road presses the SELECT button:
//   1. GREEN stays 2 more seconds (cars get time to see)
//   2. YELLOW for 2 seconds        (cars get ready to stop)
//   3. RED for cars = WALK for people, with an 8-second countdown
//      (8 LEDs ON = 8 seconds left ... 1 LED ON = 1 second left)
//   4. Back to GREEN for cars
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int walkSeconds = 8;       // time for people to cross the road

void setup() {
  Serial.begin(9600);
  Serial.println("Day08_PR08 v2026-12-23 18:51");  // shows which code is loaded
  Serial.println("=== PEDESTRIAN CROSSING ===");

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)

  pixels.fill(pixels.Color(0, 255, 0));   // start: GREEN for cars
  pixels.show();
  Serial.println("GREEN for cars - press SELECT to cross");
}

void loop() {
  int value = analogRead(BTN_PIN);                     // read the buttons
  bool selectPressed = (value > 600 && value <= 829);  // SELECT range

  if (selectPressed == true) {
    Serial.println("Button pressed - please wait...");

    // ----- 1. GREEN for 2 more seconds -----
    delay(2000);

    // ----- 2. YELLOW for 2 seconds -----
    pixels.fill(pixels.Color(255, 150, 0));
    pixels.show();
    Serial.println("YELLOW - cars get ready to stop");
    delay(2000);

    // ----- 3. RED for cars = WALK for people, with countdown -----
    Serial.println("RED for cars - WALK now!");
    for (int sec = walkSeconds; sec > 0; sec--) {
      pixels.clear();
      for (int i = 0; i < sec; i++) {                 // 'sec' LEDs ON
        pixels.setPixelColor(i, pixels.Color(255, 0, 0));
      }
      pixels.show();
      Serial.print("  Walk: ");
      Serial.println(sec);
      delay(1000);
    }

    // ----- 4. Back to GREEN for cars -----
    pixels.fill(pixels.Color(0, 255, 0));
    pixels.show();
    Serial.println("GREEN for cars - press SELECT to cross");
  }
}
