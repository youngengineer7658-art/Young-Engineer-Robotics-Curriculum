// ===================================================
// Young Engineer | Day 7 | Practical-14: Select RGB colour with potentiometer
// Version: 2026-12-23 18:30
// ===================================================
// Turn the knob to move around the colour wheel:
//   Red -> Yellow -> Green -> Cyan -> Blue -> Magenta -> back to Red
// Knob: 0 to 1023   ->   Hue: 0 to 65535 (using map)

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define POT_PIN    A7   // potentiometer is connected to pin A7

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int lastPot = -1;           // last knob value we printed

void setup() {
  Serial.begin(9600);
  Serial.println("Day07_P14 v2026-12-23 18:30");  // shows which code is loaded
  Serial.println("Turn the knob to choose a colour...");

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  int potValue = analogRead(POT_PIN);             // knob: 0 to 1023

  // Change 0-1023 into a hue on the colour wheel: 0-65535
  long hue = map(potValue, 0, 1023, 0, 65535);

  pixels.fill(pixels.gamma32(pixels.ColorHSV(hue)));  // all LEDs this colour
  pixels.show();

  // Print only when the knob moves
  if (abs(potValue - lastPot) > 10) {
    Serial.print("Knob: ");
    Serial.print(potValue);
    Serial.print("   Hue: ");
    Serial.print(hue);
    Serial.print("   Colour: ");

    // Name of the colour (the wheel is split into 6 parts)
    if      (hue <  5461) Serial.println("Red");
    else if (hue < 16384) Serial.println("Yellow");
    else if (hue < 27307) Serial.println("Green");
    else if (hue < 38229) Serial.println("Cyan");
    else if (hue < 49152) Serial.println("Blue");
    else if (hue < 60075) Serial.println("Magenta");
    else                  Serial.println("Red");

    lastPot = potValue;
  }

  delay(20);
}
