// ===================================================
// Young Engineer | Day 4 | Project-4: Mini Voting Machine (3 parties)
// Version: 2026-12-23 18:07
// ===================================================
// SELECT          -> 1 vote for BJP  (Saffron)
// UP              -> 1 vote for SP   (Red)
// DOWN            -> 1 vote for BSP  (Blue)
// BACK short press -> show the result (winner's colour on all LEDs)
// BACK hold 2 sec  -> reset all votes to 0 (Green blinks 3 times)
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int bjpVotes = 0;          // votes for BJP
int spVotes  = 0;          // votes for SP
int bspVotes = 0;          // votes for BSP
bool wasPressed = false;   // remembers if a button is already being held

void setup() {
  Serial.begin(9600);
  Serial.println("Day04_PR04 v2026-12-23 18:07");  // shows which code is loaded
  Serial.println("=== MINI VOTING MACHINE ===");
  Serial.println("SELECT = BJP,  UP = SP,  DOWN = BSP");
  Serial.println("BACK = Result,  Hold BACK 2 sec = Reset");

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

    if (value > 981) {                         // BACK button
      // Count how long BACK is held (in steps of 10 ms)
      int holdTime = 0;
      while (analogRead(BTN_PIN) > 981 && holdTime < 2000) {
        delay(10);
        holdTime = holdTime + 10;
      }

      if (holdTime >= 2000) {
        // ----- Held for 2 seconds -> RESET -----
        bjpVotes = 0;
        spVotes  = 0;
        bspVotes = 0;
        Serial.println("All votes reset to 0");

        for (int i = 0; i < 3; i++) {          // Green blinks 3 times
          pixels.fill(pixels.Color(0, 255, 0));
          pixels.show();
          delay(200);
          pixels.clear();
          pixels.show();
          delay(200);
        }

        // Wait until BACK is released
        while (analogRead(BTN_PIN) > 600) {
          delay(10);
        }
      }
      else {
        // ----- Short press -> show RESULT -----
        Serial.print("RESULT ->  BJP: ");
        Serial.print(bjpVotes);
        Serial.print("   SP: ");
        Serial.print(spVotes);
        Serial.print("   BSP: ");
        Serial.println(bspVotes);

        if (bjpVotes > spVotes && bjpVotes > bspVotes) {
          Serial.println("Winner: BJP!");
          pixels.fill(pixels.Color(255, 80, 0));     // all Saffron
        }
        else if (spVotes > bjpVotes && spVotes > bspVotes) {
          Serial.println("Winner: SP!");
          pixels.fill(pixels.Color(255, 0, 0));      // all Red
        }
        else if (bspVotes > bjpVotes && bspVotes > spVotes) {
          Serial.println("Winner: BSP!");
          pixels.fill(pixels.Color(0, 0, 255));      // all Blue
        }
        else {
          Serial.println("It's a TIE!");
          pixels.fill(pixels.Color(255, 255, 255));  // all White
        }
        pixels.show();
        delay(2000);                                 // show result for 2 seconds
        pixels.clear();
        pixels.show();
      }
    }
    else {
      // One of the 3 vote buttons
      if (value > 901) {                       // DOWN -> BSP
        bspVotes = bspVotes + 1;
        Serial.print("Vote for BSP!   ");
        pixels.fill(pixels.Color(0, 0, 255));      // flash Blue
      }
      else if (value > 829) {                  // UP -> SP
        spVotes = spVotes + 1;
        Serial.print("Vote for SP!    ");
        pixels.fill(pixels.Color(255, 0, 0));      // flash Red
      }
      else {                                   // SELECT -> BJP
        bjpVotes = bjpVotes + 1;
        Serial.print("Vote for BJP!   ");
        pixels.fill(pixels.Color(255, 80, 0));     // flash Saffron
      }

      Serial.print("BJP: ");
      Serial.print(bjpVotes);
      Serial.print("   SP: ");
      Serial.print(spVotes);
      Serial.print("   BSP: ");
      Serial.println(bspVotes);

      pixels.show();
      delay(300);                              // flash for 0.3 second
      pixels.clear();
      pixels.show();
    }
  }

  wasPressed = anyPressed;           // remember the button for next time
}
