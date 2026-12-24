// ===================================================
// Young Engineer | Day 8 | Practical-15: Traffic light code
// Version: 2026-12-23 18:38
// ===================================================
// We use 3 LEDs as a traffic light:
//   LED 0 = RED     (STOP)
//   LED 1 = YELLOW  (GET READY)
//   LED 2 = GREEN   (GO)
//
// Sequence:  RED 5 s  ->  GREEN 5 s  ->  YELLOW 2 s  ->  back to RED

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs

#define RED_LED     0   // LED number for red
#define YELLOW_LED  1   // LED number for yellow
#define GREEN_LED   2   // LED number for green

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int redTime    = 5000;   // time for RED    in ms (5 seconds)
int greenTime  = 5000;   // time for GREEN  in ms (5 seconds)
int yellowTime = 2000;   // time for YELLOW in ms (2 seconds)

void setup() {
  Serial.begin(9600);
  Serial.println("Day08_P15 v2026-12-23 18:38");  // shows which code is loaded

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  // ----- RED : STOP -----
  pixels.clear();
  pixels.setPixelColor(RED_LED, pixels.Color(255, 0, 0));
  pixels.show();
  Serial.println("RED    - STOP");
  delay(redTime);

  // ----- GREEN : GO -----
  pixels.clear();
  pixels.setPixelColor(GREEN_LED, pixels.Color(0, 255, 0));
  pixels.show();
  Serial.println("GREEN  - GO");
  delay(greenTime);

  // ----- YELLOW : GET READY TO STOP -----
  pixels.clear();
  pixels.setPixelColor(YELLOW_LED, pixels.Color(255, 150, 0));
  pixels.show();
  Serial.println("YELLOW - GET READY TO STOP");
  delay(yellowTime);
}
