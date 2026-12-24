// ===================================================
// Young Engineer | Day 11 | Practical-21: Control motor speed with PWM
// Version: 2026-12-23 19:47
// ===================================================
// PWM = switching the motor ON and OFF very fast.
// More ON time = more speed.
//   analogWrite(pin, 0)   -> always OFF  (speed 0%)
//   analogWrite(pin, 127) -> half ON     (speed ~50%)
//   analogWrite(pin, 255) -> always ON   (speed 100%)
//
// The EN pin (D6) of the L293D controls the speed.
// Turn the knob to change the motor speed.
//
// Connect the motor to the MOTOR1 connector.
// Use the 9V adapter / battery and keep switch SW1 on VCC.

#define MOTOR_EN   6    // enable pin (speed) - a PWM pin
#define MOTOR_IN1  2    // Motor 1 - input 1
#define MOTOR_IN2  4    // Motor 1 - input 2
#define POT_PIN    A7   // potentiometer (knob)

int lastSpeed = -1;        // last speed we printed

void setup() {
  Serial.begin(9600);
  Serial.println("Day11_P21 v2026-12-23 19:47");  // shows which code is loaded
  Serial.println("Turn the knob to change the motor speed...");

  pinMode(MOTOR_EN,  OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  // Direction: forward
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
}

void loop() {
  int potValue = analogRead(POT_PIN);           // knob: 0 to 1023
  int speed = map(potValue, 0, 1023, 0, 255);   // PWM: 0 to 255

  analogWrite(MOTOR_EN, speed);                 // set the motor speed

  // Print only when the speed really changes
  if (abs(speed - lastSpeed) > 5) {
    Serial.print("Speed: ");
    Serial.print(speed);
    Serial.print(" / 255   (");
    Serial.print(map(speed, 0, 255, 0, 100));   // speed in %
    Serial.println(" %)");
    lastSpeed = speed;
  }

  delay(20);
}
