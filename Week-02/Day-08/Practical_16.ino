// ===================================================
// Young Engineer | Day 8 | Practical-16: Add a countdown before the light changes
// Version: 2026-12-23 18:49
// ===================================================
// The COLOUR shows the signal:   RED = STOP,  GREEN = GO,  YELLOW = GET READY
// The NUMBER of LEDs ON shows how many seconds are left.
//   5 LEDs ON = 5 seconds left,  4 LEDs ON = 4 seconds left ... 1 LED ON = 1 second left

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int redSeconds    = 5;   // seconds for RED
int greenSeconds  = 5;   // seconds for GREEN
int yellowSeconds = 2;   // seconds for YELLOW

void setup() {
  Serial.begin(9600);
  Serial.println("Day08_P16 v2026-12-23 18:49");  // shows which code is loaded

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  // ===== RED : STOP =====
  Serial.println("RED - STOP");
  for (int sec = redSeconds; sec > 0; sec--) {     // count down: 5, 4, 3, 2, 1
    pixels.clear();
    for (int i = 0; i < sec; i++) {                // turn ON 'sec' LEDs
      pixels.setPixelColor(i, pixels.Color(255, 0, 0));
    }
    pixels.show();
    Serial.println(sec);
    delay(1000);                                   // wait 1 second
  }

  // ===== GREEN : GO =====
  Serial.println("GREEN - GO");
  for (int sec = greenSeconds; sec > 0; sec--) {
    pixels.clear();
    for (int i = 0; i < sec; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 255, 0));
    }
    pixels.show();
    Serial.println(sec);
    delay(1000);
  }

  // ===== YELLOW : GET READY TO STOP =====
  Serial.println("YELLOW - GET READY");
  for (int sec = yellowSeconds; sec > 0; sec--) {
    pixels.clear();
    for (int i = 0; i < sec; i++) {
      pixels.setPixelColor(i, pixels.Color(255, 150, 0));
    }
    pixels.show();
    Serial.println(sec);
    delay(1000);
  }
}
