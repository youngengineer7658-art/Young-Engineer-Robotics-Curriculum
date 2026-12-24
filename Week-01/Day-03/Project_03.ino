// ===================================================
// Young Engineer | Day 3 | Project-3: Smart Toggle Switch
// Version: 2026-12-24 14:42
// ===================================================
// Press SELECT once   -> Light ON
// Press SELECT again  -> Light OFF
// (Just like the light switch in your room!)
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

bool lightIsOn  = false;   // remembers if the light is ON or OFF
bool wasPressed = false;   // remembers if ANY button is already being held

void setup() {
  Serial.begin(9600);
  Serial.println("Day03_PR03 v2026-12-24 14:42");  // shows which code is loaded
  Serial.println("Press SELECT to switch the light ON/OFF");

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

    // Wait a moment and read again.
    // While a button is being pressed, the value passes through other
    // numbers for a very short time - the second reading is the correct one.
    delay(30);
    value = analogRead(BTN_PIN);

    // Only SELECT changes the light
    if (value > 600 && value <= 829) {
      lightIsOn = !lightIsOn;          // flip: ON becomes OFF, OFF becomes ON

      if (lightIsOn == true) {
        pixels.fill(pixels.Color(255, 255, 255));  // all LEDs White
        Serial.println("Light ON");
      } else {
        pixels.clear();                            // all LEDs OFF
        Serial.println("Light OFF");
      }
      pixels.show();
    }
  }

  wasPressed = anyPressed;           // remember the button for next time
}
