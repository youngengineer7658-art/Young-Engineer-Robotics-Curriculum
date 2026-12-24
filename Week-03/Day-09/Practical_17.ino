// ===================================================
// Young Engineer | Day 9 | Practical-17: Run the fan using a transistor
// Version: 2026-12-23 18:53
// ===================================================
// The fan needs more current than an Arduino pin can give.
// So the pin controls a TRANSISTOR (Q1), and the transistor
// switches the fan ON and OFF - like a small electronic switch.
//
//   Pin D9 HIGH -> transistor ON  -> fan ON
//   Pin D9 LOW  -> transistor OFF -> fan OFF
//
// Connect the fan to the FAN connector on the board.

#define FAN_PIN  9      // fan transistor is connected to pin D9

void setup() {
  Serial.begin(9600);
  Serial.println("Day09_P17 v2026-12-23 18:53");  // shows which code is loaded

  pinMode(FAN_PIN, OUTPUT);     // D9 will give output (HIGH / LOW)
}

void loop() {
  digitalWrite(FAN_PIN, HIGH);  // fan ON
  Serial.println("Fan ON");
  delay(3000);                  // run for 3 seconds

  digitalWrite(FAN_PIN, LOW);   // fan OFF
  Serial.println("Fan OFF");
  delay(3000);                  // stop for 3 seconds
}
