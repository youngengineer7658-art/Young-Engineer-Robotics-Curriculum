// ===================================================
// Young Engineer | Day 11 | Project-11: Soft-Start Fan
// Version: 2026-12-23 19:58
// ===================================================
// A soft-start fan does not jump to full speed at once.
// It speeds up slowly, and slows down slowly - like a real ceiling fan.
// This is easier on the motor and on the battery.
//
//   SELECT -> fan starts slowly and reaches full speed (about 3 s)
//   BACK   -> fan slows down slowly and stops        (about 3 s)
// The LEDs show the speed as a green bar.
//
// Connect the fan to the FAN connector (pin D9 - a PWM pin).
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define FAN_PIN    9    // fan transistor - a PWM pin
#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

bool fanIsOn = false;      // remembers if the fan is running

void setup() {
  Serial.begin(9600);
  Serial.println("Day11_PR11 v2026-12-23 19:58");  // shows which code is loaded
  Serial.println("=== SOFT-START FAN ===  SELECT = start,  BACK = stop");

  pinMode(FAN_PIN, OUTPUT);
  analogWrite(FAN_PIN, 0);      // fan OFF

  pixels.begin();               // start the RGB LEDs
  pixels.setBrightness(50);     // keep brightness low (safe for the board)
  pixels.clear();
  pixels.show();
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)

  // ----- SELECT: soft START (speed goes UP slowly) -----
  if (value > 600 && value <= 829 && fanIsOn == false) {
    Serial.println("Starting slowly...");

    for (int speed = 0; speed <= 255; speed = speed + 5) {
      analogWrite(FAN_PIN, speed);           // set fan speed (PWM)

      // Green bar: 0 to 8 LEDs
      int leds = map(speed, 0, 255, 0, 8);
      pixels.clear();
      for (int i = 0; i < leds; i++) {
        pixels.setPixelColor(i, pixels.Color(0, 255, 0));
      }
      pixels.show();

      delay(60);                             // 52 steps x 60 ms = about 3 s
    }

    Serial.println("Full speed!");
    fanIsOn = true;
  }

  // ----- BACK: soft STOP (speed goes DOWN slowly) -----
  if (value > 981 && fanIsOn == true) {
    Serial.println("Slowing down...");

    for (int speed = 255; speed >= 0; speed = speed - 5) {
      analogWrite(FAN_PIN, speed);           // set fan speed (PWM)

      // Green bar: 8 to 0 LEDs
      int leds = map(speed, 0, 255, 0, 8);
      pixels.clear();
      for (int i = 0; i < leds; i++) {
        pixels.setPixelColor(i, pixels.Color(0, 255, 0));
      }
      pixels.show();

      delay(60);
    }

    analogWrite(FAN_PIN, 0);                 // make sure the fan is OFF
    Serial.println("Fan stopped");
    fanIsOn = false;
  }
}
