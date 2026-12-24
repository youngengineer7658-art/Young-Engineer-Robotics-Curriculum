// ===================================================
// Young Engineer | Day 3 | Practical-5: Read button in Serial Monitor
// Version: 2026-12-24 14:46
// ===================================================
// All 4 buttons are connected to ONE pin: A6.
// Each button gives a different value on A6, so we can tell them apart:
//
//   Button        Value on A6
//   SELECT (S1)   about 796
//   UP     (S2)   about 862
//   DOWN   (S3)   about 940
//   BACK   (S4)   about 1023
//   No button     about 0
//
// This code prints the NAME of the button, only once per press.

#define BTN_PIN  A6     // all buttons are on pin A6

bool wasPressed = false;   // remembers if a button is already being held

void setup() {
  Serial.begin(9600);
  Serial.println("Day03_P05 v2026-12-24 14:46");  // shows which code is loaded
  Serial.println("Press any button...");
}

void loop() {
  int value = analogRead(BTN_PIN);   // read A6 (0 to 1023)
  bool anyPressed = (value > 600);   // is any button pressed?

  // A button has just been pressed
  if (anyPressed == true && wasPressed == false) {

    // Wait a moment and read again (the first reading can be wrong
    // while the button is still going down)
    delay(30);
    value = analogRead(BTN_PIN);

    // Check from the biggest value to the smallest
    if      (value > 981) Serial.println("BACK (S4)");
    else if (value > 901) Serial.println("DOWN (S3)");
    else if (value > 829) Serial.println("UP (S2)");
    else if (value > 600) Serial.println("SELECT (S1)");
  }

  wasPressed = anyPressed;           // remember the button for next time
}
