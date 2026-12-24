// ===================================================
// Young Engineer | Day 10 | Practical-19: Motor forward motion
// Version: 2026-12-23 19:23
// ===================================================
// The L293D motor driver chip controls the motor.
// It needs 3 signals for one motor:
//   EN  (Enable)  : HIGH = driver ON,  LOW = driver OFF
//   IN1 and IN2   : decide the DIRECTION
//
//   IN1 = HIGH,  IN2 = LOW   ->  Motor turns FORWARD
//
// Connect the motor to the MOTOR1 connector.
// Use the 9V adapter / battery and keep switch SW1 on VCC.

#define MOTOR_EN   6    // enable pin (speed) for the motors
#define MOTOR_IN1  2    // Motor 1 - input 1
#define MOTOR_IN2  4    // Motor 1 - input 2

void setup() {
  Serial.begin(9600);
  Serial.println("Day10_P19 v2026-12-23 19:23");  // shows which code is loaded

  pinMode(MOTOR_EN,  OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  digitalWrite(MOTOR_EN, HIGH);    // turn the motor driver ON

  // ----- Forward -----
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
  Serial.println("Motor: FORWARD");
}

void loop() {
  // Nothing to repeat - the motor keeps turning forward
}
