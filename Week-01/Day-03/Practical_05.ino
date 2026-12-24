// ===================================================
// Young Engineer | Day 3 | Practical-5: Read button in Serial Monitor
// Version: 2026-12-23 17:47
// ===================================================
// All 4 buttons (K1-K4) are connected to ONE pin: A6.
// Each button gives a different value on A6 (0 to 1023).
// This code prints the value only when a button is pressed.

#define BTN_PIN  A6     // all buttons are on pin A6

bool wasPressed = false;   // remembers if a button was already pressed

void setup() {
  Serial.begin(9600);
  Serial.println("Day03_P05 v2026-12-23 17:47");  // shows which code is loaded
  Serial.println("Press any button...");
}

void loop() {
  int value = analogRead(BTN_PIN);   // read A6 (0 to 1023)

  // A button is pressed when the value is more than 300
  if (value > 300 && wasPressed == false) {
    delay(20);                        // wait a little for the button to settle
    value = analogRead(BTN_PIN);      // read again

    Serial.print("Button value: ");
    Serial.println(value);

    wasPressed = true;                // print only once per press
  }

  // Button released (value is low again)
  if (value < 300) {
    wasPressed = false;
  }
}
