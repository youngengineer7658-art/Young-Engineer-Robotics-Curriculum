// ===================================================
// Young Engineer | Day 5 | Practical-9: Read potentiometer value
// Version: 2026-12-23 18:10
// ===================================================
// Turn the knob (potentiometer) and see its value: 0 to 1023
// Fully left = 0,  Middle = about 512,  Fully right = 1023

#define POT_PIN A7          // potentiometer is connected to pin A7

int lastValue = -1;         // last value we printed (-1 = nothing printed yet)
const int THRESHOLD = 5;    // ignore small changes (noise) up to 5

void setup() {
  Serial.begin(9600);
  Serial.println("Day05_P09 v2026-12-23 18:10");  // shows which code is loaded
  Serial.println("Turn the knob...");
}

void loop() {
  int potValue = analogRead(POT_PIN);   // read the knob (0 to 1023)

  // abs() gives the difference without a minus sign
  // Example: abs(500 - 510) = 10
  // Print only when the knob really moves (more than THRESHOLD)
  if (abs(potValue - lastValue) > THRESHOLD) {
    Serial.print("Potentiometer Value = ");
    Serial.println(potValue);

    lastValue = potValue;               // remember this value
  }

  delay(50);                            // read 20 times per second
}
