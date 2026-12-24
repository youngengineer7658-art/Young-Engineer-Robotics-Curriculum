// ===================================================
// Young Engineer | Day 14 | Practical-28: Turn test
// Version: 2026-12-24 00:34
// ===================================================
// To TURN, the two wheels must move differently:
//
//   Car          Left motor   Right motor
//   TURN LEFT    reverse      forward
//   TURN RIGHT   forward      reverse
//
// (One wheel goes forward, the other goes back -> the car spins on the spot.)
//
//   UP   -> turn LEFT  for 0.5 s   (left LEDs blink Yellow, like an indicator)
//   DOWN -> turn RIGHT for 0.5 s   (right LEDs blink Yellow)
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

int turnTime = 500;        // how long to turn (ms)

void setup() {
  Serial.begin(9600);
  Serial.println("Day14_P28 v2026-12-24 00:34");  // shows which code is loaded
  Serial.println("UP = turn LEFT,  DOWN = turn RIGHT");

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

  // ----- UP: TURN LEFT -----
  if (value > 829 && value <= 901) {
    delay(500);                      // time to take your hand away
    Serial.println("Turn LEFT");

    pixels.clear();
    for (int i = 4; i < 8; i++) pixels.setPixelColor(i, pixels.Color(255, 150, 0));  // left LEDs
    pixels.show();

    digitalWrite(LEFT_IN1, LOW);   digitalWrite(LEFT_IN2, HIGH);   // left wheel back
    digitalWrite(RIGHT_IN1, HIGH); digitalWrite(RIGHT_IN2, LOW);   // right wheel forward
    delay(turnTime);

    // Stop
    digitalWrite(LEFT_IN1, LOW);   digitalWrite(LEFT_IN2, LOW);
    digitalWrite(RIGHT_IN1, LOW);  digitalWrite(RIGHT_IN2, LOW);
    pixels.clear();
    pixels.show();
  }

  // ----- DOWN: TURN RIGHT -----
  if (value > 901 && value <= 981) {
    delay(500);                      // time to take your hand away
    Serial.println("Turn RIGHT");

    pixels.clear();
    for (int i = 0; i < 4; i++) pixels.setPixelColor(i, pixels.Color(255, 150, 0));  // right LEDs
    pixels.show();

    digitalWrite(LEFT_IN1, HIGH);  digitalWrite(LEFT_IN2, LOW);    // left wheel forward
    digitalWrite(RIGHT_IN1, LOW);  digitalWrite(RIGHT_IN2, HIGH);  // right wheel back
    delay(turnTime);

    // Stop
    digitalWrite(LEFT_IN1, LOW);   digitalWrite(LEFT_IN2, LOW);
    digitalWrite(RIGHT_IN1, LOW);  digitalWrite(RIGHT_IN2, LOW);
    pixels.clear();
    pixels.show();
  }
}
