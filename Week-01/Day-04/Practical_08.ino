// ===================================================
// Young Engineer | Day 4 | Practical-8: Counter with button press
// Version: 2026-12-24 14:49
// ===================================================
// Every press of SELECT adds 1 to the count (one more LED turns ON).
// After 8, the count starts again from 0.
// The count is shown on the LEDs and in the Serial Monitor.
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int count = 0;             // our counter starts at 0
bool wasPressed = false;   // remembers if ANY button is already being held

void setup() {
  Serial.begin(9600);
  Serial.println("Day04_P08 v2026-12-24 14:49");  // shows which code is loaded
  Serial.println("Press SELECT to count");
  Serial.println("Count: 0");

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
  pixels.clear();
  pixels.show();
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)
  bool anyPressed = (value > 600);   // is any button pressed?

  // A button has just been pressed
  if (anyPressed == true && wasPressed == false) {

    // Wait a moment and read again (the first reading can be wrong)
    delay(30);
    value = analogRead(BTN_PIN);

    // Only SELECT counts
    if (value > 600 && value <= 829) {
      count = count + 1;
      if (count > 8) {               // only 8 LEDs, so start again
        count = 0;
      }

      Serial.print("Count: ");
      Serial.println(count);

      // Show the count on the LEDs: turn ON 'count' number of LEDs
      pixels.clear();
      for (int i = 0; i < count; i++) {
        pixels.setPixelColor(i, pixels.Color(0, 255, 0));  // Green
      }
      pixels.show();
    }
  }

  wasPressed = anyPressed;           // remember the button for next time
}
