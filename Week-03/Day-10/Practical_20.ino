// ===================================================
// Young Engineer | Day 10 | Practical-20: Motor reverse motion
// Version: 2026-12-23 19:25
// ===================================================
// To turn the motor the other way, we just swap IN1 and IN2:
//
//   IN1    IN2    Motor
//   HIGH   LOW    Forward   (Practical-19)
//   LOW    HIGH   Reverse   (this practical)
//
// Connect the motor to the MOTOR1 connector.
// Use the 9V adapter / battery and keep switch SW1 on VCC.

#define MOTOR_EN   6    // enable pin (speed) for the motors
#define MOTOR_IN1  2    // Motor 1 - input 1
#define MOTOR_IN2  4    // Motor 1 - input 2

void setup() {
  Serial.begin(9600);
  Serial.println("Day10_P20 v2026-12-23 19:25");  // shows which code is loaded

  pinMode(MOTOR_EN,  OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  digitalWrite(MOTOR_EN, HIGH);    // turn the motor driver ON

  // ----- Reverse -----
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, HIGH);
  Serial.println("Motor: REVERSE");
}

void loop() {
  // Nothing to repeat - the motor keeps turning in reverse
}
