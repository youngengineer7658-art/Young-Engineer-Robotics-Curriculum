// ===================================================
// Young Engineer | Day 14 | Project-14: Dancing Robot
// Version: 2026-12-24 00:36
// ===================================================
// Press SELECT and the robot dances!  Dance steps:
//   1. Step forward, step back            (2 times)   - Green / Blue lights
//   2. Wiggle: left-right-left-right      (4 times)   - Yellow lights left/right
//   3. Big spin                           (1 time)    - Purple lights
//   4. Final pose                                     - White flash
//
// Put the car on the FLOOR with free space around it.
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
  Serial.println("Day14_PR14 v2026-12-24 00:36");  // shows which code is loaded
  Serial.println("=== DANCING ROBOT ===  Press SELECT to dance!");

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

  if (value > 600 && value <= 829) { // SELECT -> dance!
    delay(1000);                     // 1 second to take your hand away
    Serial.println("Let's dance!");

    // ===== Step 1: forward and back, 2 times =====
    Serial.println("Step 1: forward - back");
    for (int i = 0; i < 2; i++) {
      pixels.fill(pixels.Color(0, 255, 0));                       // Green
      pixels.show();
      digitalWrite(LEFT_IN1, HIGH);  digitalWrite(LEFT_IN2, LOW);   // forward
      digitalWrite(RIGHT_IN1, HIGH); digitalWrite(RIGHT_IN2, LOW);
      delay(400);

      pixels.fill(pixels.Color(0, 0, 255));                       // Blue
      pixels.show();
      digitalWrite(LEFT_IN1, LOW);   digitalWrite(LEFT_IN2, HIGH);  // back
      digitalWrite(RIGHT_IN1, LOW);  digitalWrite(RIGHT_IN2, HIGH);
      delay(400);
    }

    // ===== Step 2: wiggle left-right, 4 times =====
    Serial.println("Step 2: wiggle");
    for (int i = 0; i < 4; i++) {
      pixels.clear();
      for (int j = 4; j < 8; j++) pixels.setPixelColor(j, pixels.Color(255, 150, 0));  // left LEDs
      pixels.show();
      digitalWrite(LEFT_IN1, LOW);   digitalWrite(LEFT_IN2, HIGH);  // turn left
      digitalWrite(RIGHT_IN1, HIGH); digitalWrite(RIGHT_IN2, LOW);
      delay(200);

      pixels.clear();
      for (int j = 0; j < 4; j++) pixels.setPixelColor(j, pixels.Color(255, 150, 0));  // right LEDs
      pixels.show();
      digitalWrite(LEFT_IN1, HIGH);  digitalWrite(LEFT_IN2, LOW);   // turn right
      digitalWrite(RIGHT_IN1, LOW);  digitalWrite(RIGHT_IN2, HIGH);
      delay(200);
    }

    // ===== Step 3: big spin =====
    Serial.println("Step 3: big spin");
    pixels.fill(pixels.Color(180, 0, 255));                       // Purple
    pixels.show();
    digitalWrite(LEFT_IN1, HIGH);  digitalWrite(LEFT_IN2, LOW);     // spin right
    digitalWrite(RIGHT_IN1, LOW);  digitalWrite(RIGHT_IN2, HIGH);
    delay(1500);

    // ===== Step 4: stop and final pose =====
    digitalWrite(LEFT_IN1, LOW);   digitalWrite(LEFT_IN2, LOW);     // stop
    digitalWrite(RIGHT_IN1, LOW);  digitalWrite(RIGHT_IN2, LOW);
    Serial.println("Step 4: final pose!");
    for (int i = 0; i < 3; i++) {                                   // white flash x3
      pixels.fill(pixels.Color(255, 255, 255));
      pixels.show();
      delay(150);
      pixels.clear();
      pixels.show();
      delay(150);
    }

    Serial.println("Dance done! Press SELECT to dance again.");
  }
}
