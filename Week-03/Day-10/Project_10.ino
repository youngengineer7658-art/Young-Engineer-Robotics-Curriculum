// ===================================================
// Young Engineer | Day 10 | Project-10: Automatic Wiper
// Version: 2026-12-23 19:30
// ===================================================
// Like a car's windscreen wiper:
//   the motor turns FORWARD a little, then REVERSE a little,
//   then waits, and repeats by itself.
// Turn the knob to set the waiting time between wipes:
//   knob left  = fast wiping (no wait)   -> heavy rain
//   knob right = slow wiping (3 s wait)  -> light rain
//
// Connect the motor to the MOTOR1 connector.
// Use the 9V adapter / battery and keep switch SW1 on VCC.

#define MOTOR_EN   6    // enable pin (speed) for the motors
#define MOTOR_IN1  2    // Motor 1 - input 1
#define MOTOR_IN2  4    // Motor 1 - input 2
#define POT_PIN    A7   // potentiometer (knob)

int wipeTime = 600;        // time for one sweep in ms

void setup() {
  Serial.begin(9600);
  Serial.println("Day10_PR10 v2026-12-23 19:30");  // shows which code is loaded
  Serial.println("=== AUTOMATIC WIPER ===  Knob = wait between wipes");

  pinMode(MOTOR_EN,  OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  digitalWrite(MOTOR_EN, HIGH);    // turn the motor driver ON
}

void loop() {
  // ----- Sweep one way (forward) -----
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
  delay(wipeTime);

  // Short stop before changing direction (protects the motor)
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);
  delay(100);

  // ----- Sweep back (reverse) -----
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, HIGH);
  delay(wipeTime);

  // ----- Stop and wait -----
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);

  int potValue = analogRead(POT_PIN);              // knob: 0 to 1023
  int waitTime = map(potValue, 0, 1023, 0, 3000);  // wait: 0 to 3 seconds

  Serial.print("Wipe!   Next wipe after: ");
  Serial.print(waitTime);
  Serial.println(" ms");

  delay(waitTime);
}
