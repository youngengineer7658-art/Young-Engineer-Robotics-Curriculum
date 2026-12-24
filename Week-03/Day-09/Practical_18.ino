// ===================================================
// Young Engineer | Day 9 | Practical-18: Fan ON/OFF with button
// Version: 2026-12-23 19:13
// ===================================================
// SELECT -> Fan ON   (LED 0 turns Green)
// BACK   -> Fan OFF  (LED 0 turns Red)
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define FAN_PIN    9    // fan transistor is connected to pin D9
#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

bool fanIsOn = false;      // remembers if the fan is ON or OFF

void setup() {
  Serial.begin(9600);
  Serial.println("Day09_P18 v2026-12-23 19:13");  // shows which code is loaded
  Serial.println("SELECT = Fan ON,  BACK = Fan OFF");

  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);   // start with the fan OFF

  pixels.begin();               // start the RGB LEDs
  pixels.setBrightness(50);     // keep brightness low (safe for the board)
  pixels.setPixelColor(0, pixels.Color(255, 0, 0));  // LED 0 Red = fan OFF
  pixels.show();
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)

  // SELECT pressed and fan is OFF -> turn it ON
  if (value > 600 && value <= 829 && fanIsOn == false) {
    digitalWrite(FAN_PIN, HIGH);
    pixels.setPixelColor(0, pixels.Color(0, 255, 0));  // LED 0 Green
    pixels.show();
    Serial.println("Fan ON");
    fanIsOn = true;
  }

  // BACK pressed and fan is ON -> turn it OFF
  if (value > 981 && fanIsOn == true) {
    digitalWrite(FAN_PIN, LOW);
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));  // LED 0 Red
    pixels.show();
    Serial.println("Fan OFF");
    fanIsOn = false;
  }
}
