// ===================================================
// Young Engineer | Day 7 | Practical-13: Change colour with button
// Version: 2026-12-23 18:28
// ===================================================
// Every press of SELECT changes the colour of all LEDs:
//   Red -> Green -> Blue -> Yellow -> Cyan -> Magenta -> White -> Red ...
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int colourNumber = 0;      // which colour is showing (0 to 6)
bool wasPressed = false;   // remembers if SELECT is already being held

void setup() {
  Serial.begin(9600);
  Serial.println("Day07_P13 v2026-12-23 18:28");  // shows which code is loaded
  Serial.println("Press SELECT to change the colour");

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)

  pixels.fill(pixels.Color(255, 0, 0));   // start with Red
  pixels.show();
  Serial.println("Colour: Red");
}

void loop() {
  int value = analogRead(BTN_PIN);                     // read the buttons
  bool selectPressed = (value > 600 && value <= 829);  // SELECT range

  // Do something only at the moment SELECT is pressed
  if (selectPressed == true && wasPressed == false) {

    colourNumber = colourNumber + 1;     // go to the next colour
    if (colourNumber > 6) {              // after the last colour, start again
      colourNumber = 0;
    }

    if (colourNumber == 0) { pixels.fill(pixels.Color(255,   0,   0)); Serial.println("Colour: Red"); }
    if (colourNumber == 1) { pixels.fill(pixels.Color(  0, 255,   0)); Serial.println("Colour: Green"); }
    if (colourNumber == 2) { pixels.fill(pixels.Color(  0,   0, 255)); Serial.println("Colour: Blue"); }
    if (colourNumber == 3) { pixels.fill(pixels.Color(255, 255,   0)); Serial.println("Colour: Yellow"); }
    if (colourNumber == 4) { pixels.fill(pixels.Color(  0, 255, 255)); Serial.println("Colour: Cyan"); }
    if (colourNumber == 5) { pixels.fill(pixels.Color(255,   0, 255)); Serial.println("Colour: Magenta"); }
    if (colourNumber == 6) { pixels.fill(pixels.Color(255, 255, 255)); Serial.println("Colour: White"); }

    pixels.show();             // send the new colour to the LEDs
    delay(50);                 // small wait so one press counts once
  }

  wasPressed = selectPressed;  // remember the button for next time
}
