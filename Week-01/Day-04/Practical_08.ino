// ===================================================
// Young Engineer | Day 4 | Practical-8: Counter with button press
// Version: 2026-12-23 17:59
// ===================================================
// SELECT -> count goes up by 1 (one more LED turns ON)
// BACK   -> count goes back to 0 (all LEDs OFF)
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
bool wasPressed = false;   // remembers if a button is already being held

void setup() {
  Serial.begin(9600);
  Serial.println("Day04_P08 v2026-12-23 17:59");  // shows which code is loaded
  Serial.println("SELECT = +1,  BACK = reset");
  Serial.println("Count: 0");

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
  pixels.clear();
  pixels.show();
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)
  bool anyPressed = (value > 600);   // is any button pressed?

  // Do something only at the moment a button is pressed
  if (anyPressed == true && wasPressed == false) {

    if (value > 981) {               // BACK -> reset
      count = 0;
    }
    else if (value <= 829) {         // SELECT -> add 1
      count = count + 1;
      if (count > 8) {               // only 8 LEDs, so start again
        count = 0;
      }
    }

    Serial.print("Count: ");
    Serial.println(count);

    // Show the count on the LEDs: turn ON 'count' number of LEDs
    pixels.clear();
    for (int i = 0; i < count; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 255, 0));  // Green
    }
    pixels.show();

    delay(50);                       // small wait so one press counts once
  }

  wasPressed = anyPressed;           // remember the button for next time
}
