// ===================================================
// Young Engineer | Day 3 | Project-3: Smart Toggle Switch
// Version: 2026-12-23 17:55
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
bool wasPressed = false;   // remembers if SELECT is already being held

void setup() {
  Serial.begin(9600);
  Serial.println("Day03_PR03 v2026-12-23 17:55");  // shows which code is loaded
  Serial.println("Press SELECT to switch the light ON/OFF");

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
  pixels.clear();
  pixels.show();
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)

  // SELECT button gives a value between 600 and 829
  bool selectPressed = (value > 600 && value <= 829);

  // Do something only at the moment SELECT is pressed (not while holding)
  if (selectPressed == true && wasPressed == false) {
    lightIsOn = !lightIsOn;          // flip: ON becomes OFF, OFF becomes ON

    if (lightIsOn == true) {
      pixels.fill(pixels.Color(255, 255, 255));  // all LEDs White
      Serial.println("Light ON");
    } else {
      pixels.clear();                            // all LEDs OFF
      Serial.println("Light OFF");
    }
    pixels.show();

    delay(50);                       // small wait so one press counts once
  }

  wasPressed = selectPressed;        // remember the button for next time
}
