// ===================================================
// Young Engineer | Day 5 | Practical-10: Control LED brightness with potentiometer
// Version: 2026-12-23 18:13
// ===================================================
// Turn the knob:  left = LEDs OFF,  right = LEDs fully bright
// The knob gives 0 to 1023, but an LED colour uses 0 to 255.
// map() changes one range of numbers into another range.

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define POT_PIN    A7   // potentiometer is connected to pin A7

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int lastLevel = -1;         // last brightness we printed
const int THRESHOLD = 3;    // ignore very small changes

void setup() {
  Serial.begin(9600);
  Serial.println("Day05_P10 v2026-12-23 18:13");  // shows which code is loaded
  Serial.println("Turn the knob to change the brightness...");

  pixels.begin();             // start the RGB LEDs
  pixels.setBrightness(100);  // maximum limit - never go above 100 (safe for the board)
}

void loop() {
  int potValue = analogRead(POT_PIN);          // knob: 0 to 1023

  // Change 0-1023 into 0-255
  int level = map(potValue, 0, 1023, 0, 255);

  pixels.fill(pixels.Color(level, level, level));  // all LEDs White at this level
  pixels.show();

  // Print only when the brightness really changes
  if (abs(level - lastLevel) > THRESHOLD) {
    Serial.print("Knob: ");
    Serial.print(potValue);
    Serial.print("   ->   Brightness: ");
    Serial.println(level);
    lastLevel = level;
  }

  delay(20);
}
