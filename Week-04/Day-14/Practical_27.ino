// ===================================================
// Young Engineer | Day 14 | Practical-27: Forward/back test
// Version: 2026-12-24 00:32
// ===================================================
// Now both motors work together to move the CAR:
//
//   Car        Left motor   Right motor
//   FORWARD    forward      forward
//   BACK       reverse      reverse
//   STOP       stop         stop
//
// Put the car on the FLOOR (with free space in front and behind).
// Press SELECT: the car goes FORWARD 1.5 s, stops, then goes BACK 1.5 s.
//
// LEFT motor  -> MOTOR1 connector
// RIGHT motor -> MOTOR2 connector
// Use the 9V adapter / battery and keep switch SW1 on VCC.
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define MOTOR_EN   6    // enable pin for both motors
#define LEFT_IN1   2    // Left motor  (MOTOR1) - input 1
#define LEFT_IN2   4    // Left motor  (MOTOR1) - input 2
#define RIGHT_IN1  7    // Right motor (MOTOR2) - input 1
#define RIGHT_IN2  8    // Right motor (MOTOR2) - input 2
#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(9600);
  Serial.println("Day14_P27 v2026-12-24 00:32");  // shows which code is loaded
  Serial.println("Put the car on the floor and press SELECT");

  pinMode(MOTOR_EN,  OUTPUT);
  pinMode(LEFT_IN1,  OUTPUT);
  pinMode(LEFT_IN2,  OUTPUT);
  pinMode(RIGHT_IN1, OUTPUT);
  pinMode(RIGHT_IN2, OUTPUT);
  digitalWrite(MOTOR_EN, HIGH);    // driver ON

  pixels.begin();                  // start the RGB LEDs
  pixels.setBrightness(50);        // keep brightness low (safe for the board)
  pixels.clear();
  pixels.show();
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)

  if (value > 600 && value <= 829) { // SELECT -> start the test
    delay(1000);                     // 1 second to take your hand away

    // ----- FORWARD: both motors forward -----
    Serial.println("Car: FORWARD");
    pixels.fill(pixels.Color(0, 255, 0));      // Green
    pixels.show();
    digitalWrite(LEFT_IN1, HIGH);  digitalWrite(LEFT_IN2, LOW);
    digitalWrite(RIGHT_IN1, HIGH); digitalWrite(RIGHT_IN2, LOW);
    delay(1500);

    // ----- STOP -----
    Serial.println("Car: STOP");
    pixels.fill(pixels.Color(255, 0, 0));      // Red
    pixels.show();
    digitalWrite(LEFT_IN1, LOW);   digitalWrite(LEFT_IN2, LOW);
    digitalWrite(RIGHT_IN1, LOW);  digitalWrite(RIGHT_IN2, LOW);
    delay(1000);

    // ----- BACK: both motors reverse -----
    Serial.println("Car: BACK");
    pixels.fill(pixels.Color(0, 0, 255));      // Blue
    pixels.show();
    digitalWrite(LEFT_IN1, LOW);   digitalWrite(LEFT_IN2, HIGH);
    digitalWrite(RIGHT_IN1, LOW);  digitalWrite(RIGHT_IN2, HIGH);
    delay(1500);

    // ----- STOP -----
    Serial.println("Car: STOP  (test done - press SELECT again)");
    pixels.clear();
    pixels.show();
    digitalWrite(LEFT_IN1, LOW);   digitalWrite(LEFT_IN2, LOW);
    digitalWrite(RIGHT_IN1, LOW);  digitalWrite(RIGHT_IN2, LOW);
  }
}
