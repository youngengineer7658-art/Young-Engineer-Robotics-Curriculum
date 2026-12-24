// ===================================================
// Young Engineer | Day 4 | Practical-7: Multiple buttons with RGB LEDs
// Version: 2026-12-23 17:57
// ===================================================
// Each button turns ON a different LED in a different colour:
//   SELECT -> LED 0 Red
//   UP     -> LED 1 Green
//   DOWN   -> LED 2 Blue
//   BACK   -> LED 3 Yellow
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int lastButton = 0;     // 0 = none, 1 = SELECT, 2 = UP, 3 = DOWN, 4 = BACK

void setup() {
  Serial.begin(9600);
  Serial.println("Day04_P07 v2026-12-23 17:57");  // shows which code is loaded
  Serial.println("Press any button...");

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)
  int button = 0;                    // which button is pressed now

  pixels.clear();                    // start with all LEDs OFF

  // Check from the biggest value to the smallest
  if (value > 981) {                                   // BACK
    button = 4;
    pixels.setPixelColor(3, pixels.Color(255, 150, 0));  // LED 3 Yellow
  }
  else if (value > 901) {                              // DOWN
    button = 3;
    pixels.setPixelColor(2, pixels.Color(0, 0, 255));    // LED 2 Blue
  }
  else if (value > 829) {                              // UP
    button = 2;
    pixels.setPixelColor(1, pixels.Color(0, 255, 0));    // LED 1 Green
  }
  else if (value > 600) {                              // SELECT
    button = 1;
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));    // LED 0 Red
  }

  pixels.show();                     // send the colours to the LEDs

  // Print only when the button changes
  if (button != lastButton) {
    if (button == 1) Serial.println("SELECT -> LED 0 Red");
    if (button == 2) Serial.println("UP     -> LED 1 Green");
    if (button == 3) Serial.println("DOWN   -> LED 2 Blue");
    if (button == 4) Serial.println("BACK   -> LED 3 Yellow");
    if (button == 0) Serial.println("No button");
    lastButton = button;
  }
}
