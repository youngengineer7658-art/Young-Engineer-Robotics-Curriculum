// ===================================================
// Young Engineer | Day 12 | Practical-23: Motor brake vs free stop
// Version: 2026-12-23 20:02
// ===================================================
// There are 2 ways to stop a motor with the L293D:
//
//   FREE STOP (coast): EN = LOW
//       The driver lets go of the motor -> it slows down by itself.
//   BRAKE:             EN = HIGH, IN1 = LOW, IN2 = LOW
//       The driver holds the motor -> it stops almost at once.
//
//   SELECT -> run 2 seconds, then BRAKE
//   UP     -> run 2 seconds, then FREE STOP
// Put a wheel on the motor and watch how fast it stops!
//
// Connect the motor to the MOTOR1 connector.
// Use the 9V adapter / battery and keep switch SW1 on VCC.
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#define MOTOR_EN   6    // enable pin for the motors
#define MOTOR_IN1  2    // Motor 1 - input 1
#define MOTOR_IN2  4    // Motor 1 - input 2
#define BTN_PIN    A6   // all buttons are on pin A6

void setup() {
  Serial.begin(9600);
  Serial.println("Day12_P23 v2026-12-23 20:02");  // shows which code is loaded
  Serial.println("SELECT = run + BRAKE,   UP = run + FREE STOP");

  pinMode(MOTOR_EN,  OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  digitalWrite(MOTOR_EN, LOW);     // motor OFF at start
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)

  // ----- SELECT: run, then BRAKE -----
  if (value > 600 && value <= 829) {
    Serial.println("Running...");
    digitalWrite(MOTOR_EN, HIGH);
    digitalWrite(MOTOR_IN1, HIGH);   // forward
    digitalWrite(MOTOR_IN2, LOW);
    delay(2000);

    Serial.println("BRAKE! (stops quickly)");
    digitalWrite(MOTOR_IN1, LOW);    // both inputs LOW
    digitalWrite(MOTOR_IN2, LOW);    // EN stays HIGH -> brake
    delay(1000);

    digitalWrite(MOTOR_EN, LOW);     // release the motor
  }

  // ----- UP: run, then FREE STOP -----
  if (value > 829 && value <= 901) {
    Serial.println("Running...");
    digitalWrite(MOTOR_EN, HIGH);
    digitalWrite(MOTOR_IN1, HIGH);   // forward
    digitalWrite(MOTOR_IN2, LOW);
    delay(2000);

    Serial.println("FREE STOP (slows down by itself)");
    digitalWrite(MOTOR_EN, LOW);     // driver lets go of the motor
    delay(1000);
  }
}
