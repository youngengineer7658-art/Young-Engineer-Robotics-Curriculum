// ===================================================
// Young Engineer | Day 9 | Project-9: Timer Fan
// Version: 2026-12-23 19:16
// ===================================================
// Set a timer, start the fan, and it switches OFF by itself!
//
//   UP     -> add 5 seconds   (max 40 s)
//   DOWN   -> remove 5 seconds (min 5 s)
//   SELECT -> START the fan
//   BACK   -> STOP the fan early
//
// LEDs while setting: 1 Blue LED = 5 seconds  (e.g. 4 LEDs = 20 s)
// LEDs while running: Green bar that gets shorter as time runs out
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define FAN_PIN    9    // fan transistor is connected to pin D9
#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int timerSeconds = 10;     // timer value (starts at 10 seconds)
bool wasPressed = false;   // remembers if a button is already being held

void setup() {
  Serial.begin(9600);
  Serial.println("Day09_PR09 v2026-12-23 19:16");  // shows which code is loaded
  Serial.println("=== TIMER FAN ===");
  Serial.println("UP/DOWN = set time,  SELECT = start,  BACK = stop");

  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);   // fan OFF

  pixels.begin();               // start the RGB LEDs
  pixels.setBrightness(50);     // keep brightness low (safe for the board)

  Serial.print("Timer: ");
  Serial.print(timerSeconds);
  Serial.println(" s");
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)
  bool anyPressed = (value > 600);

  // ----- Show the timer setting: 1 Blue LED = 5 seconds -----
  pixels.clear();
  for (int i = 0; i < timerSeconds / 5; i++) {
    pixels.setPixelColor(i, pixels.Color(0, 0, 255));
  }
  pixels.show();

  // ----- Buttons (only at the moment a button is pressed) -----
  if (anyPressed == true && wasPressed == false) {

    if (value > 901 && value <= 981) {          // DOWN -> -5 s
      if (timerSeconds > 5) timerSeconds = timerSeconds - 5;
      Serial.print("Timer: ");
      Serial.print(timerSeconds);
      Serial.println(" s");
    }
    else if (value > 829 && value <= 901) {     // UP -> +5 s
      if (timerSeconds < 40) timerSeconds = timerSeconds + 5;
      Serial.print("Timer: ");
      Serial.print(timerSeconds);
      Serial.println(" s");
    }
    else if (value > 600 && value <= 829) {     // SELECT -> START
      Serial.println("Fan ON");
      digitalWrite(FAN_PIN, HIGH);

      bool stopped = false;
      for (int sec = timerSeconds; sec > 0 && stopped == false; sec--) {

        // Green bar: shorter as time runs out
        int barLeds = map(sec, 0, timerSeconds, 0, 8);
        pixels.clear();
        for (int i = 0; i < barLeds; i++) {
          pixels.setPixelColor(i, pixels.Color(0, 255, 0));
        }
        pixels.show();

        Serial.print("  Time left: ");
        Serial.print(sec);
        Serial.println(" s");

        // Wait 1 second, but check the BACK button 10 times
        for (int t = 0; t < 10; t++) {
          delay(100);
          if (analogRead(BTN_PIN) > 981) {      // BACK -> stop early
            stopped = true;
          }
        }
      }

      digitalWrite(FAN_PIN, LOW);               // fan OFF
      if (stopped == true) {
        Serial.println("Fan OFF (stopped by BACK)");
      } else {
        Serial.println("Fan OFF (time over)");
      }

      // Wait until all buttons are released
      while (analogRead(BTN_PIN) > 600) {
        delay(10);
      }
    }
  }

  wasPressed = anyPressed;           // remember the button for next time
}
