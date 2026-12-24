// ===================================================
// Young Engineer | Day 5 | Project-5: Knob Speed Light
// Version: 2026-12-23 18:15
// ===================================================
// The knob controls how FAST the light blinks:
//   Knob left  -> slow blink (1 second)
//   Knob right -> very fast blink (0.05 second)

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define POT_PIN    A7   // potentiometer is connected to pin A7

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int lastSpeed = -1;         // last speed we printed

void setup() {
  Serial.begin(9600);
  Serial.println("Day05_PR05 v2026-12-23 18:15");  // shows which code is loaded
  Serial.println("Turn the knob to change the blink speed...");

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  int potValue = analogRead(POT_PIN);          // knob: 0 to 1023

  // Change 0-1023 into a blink time: 1000 ms (slow) to 50 ms (fast)
  int blinkTime = map(potValue, 0, 1023, 1000, 50);

  // Print only when the speed changes by more than 20 ms
  if (abs(blinkTime - lastSpeed) > 20) {
    Serial.print("Blink time: ");
    Serial.print(blinkTime);
    Serial.println(" ms");
    lastSpeed = blinkTime;
  }

  // All LEDs ON - Blue
  pixels.fill(pixels.Color(0, 0, 255));
  pixels.show();
  delay(blinkTime);

  // All LEDs OFF
  pixels.clear();
  pixels.show();
  delay(blinkTime);
}
