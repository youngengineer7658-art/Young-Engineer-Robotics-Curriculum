// ===================================================
// Young Engineer | Day 3 | Practical-6: Button controlling LED
// Version: 2026-12-23 17:54
// ===================================================
// Hold the SELECT button  -> LED ON
// Release the button      -> LED OFF
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

bool ledIsOn = false;   // remembers if the LED is ON or OFF

void setup() {
  Serial.begin(9600);
  Serial.println("Day03_P06 v2026-12-23 17:54");  // shows which code is loaded
  Serial.println("Hold SELECT to turn the LED ON");

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)

  // SELECT button gives a value between 600 and 829
  if (value > 600 && value <= 829) {
    if (ledIsOn == false) {          // LED was OFF, now turn it ON
      pixels.setPixelColor(0, pixels.Color(255, 0, 0));  // LED 0 Red
      pixels.show();
      Serial.print("LED ON   (button value: ");
      Serial.print(value);
      Serial.println(")");
      ledIsOn = true;
    }
  } else {
    if (ledIsOn == true) {           // LED was ON, now turn it OFF
      pixels.clear();
      pixels.show();
      Serial.println("LED OFF");
      ledIsOn = false;
    }
  }
}
