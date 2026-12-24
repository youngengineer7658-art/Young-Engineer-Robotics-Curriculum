// ===================================================
// Young Engineer | Day 12 | Practical-24: Change motor direction with button
// Version: 2026-12-23 20:08
// ===================================================
//   UP   -> motor turns FORWARD  (LED 0 Green)
//   DOWN -> motor turns REVERSE  (LED 0 Blue)
//   BACK -> motor STOPS (brake)  (LED 0 Red)
// Before changing direction, the motor stops for a moment (safer for the motor).
//
// Connect the motor to the MOTOR1 connector.
// Use the 9V adapter / battery and keep switch SW1 on VCC.
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define MOTOR_EN   6    // enable pin for the motors
#define MOTOR_IN1  2    // Motor 1 - input 1
#define MOTOR_IN2  4    // Motor 1 - input 2
#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int direction = 0;         // 0 = stopped, 1 = forward, 2 = reverse

void setup() {
  Serial.begin(9600);
  Serial.println("Day12_P24 v2026-12-23 20:08");  // shows which code is loaded
  Serial.println("UP = Forward,  DOWN = Reverse,  BACK = Stop");

  pinMode(MOTOR_EN,  OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);
  digitalWrite(MOTOR_EN, HIGH);    // driver ON
  digitalWrite(MOTOR_IN1, LOW);    // motor stopped
  digitalWrite(MOTOR_IN2, LOW);

  pixels.begin();                  // start the RGB LEDs
  pixels.setBrightness(50);        // keep brightness low (safe for the board)
  pixels.setPixelColor(0, pixels.Color(255, 0, 0));   // Red = stopped
  pixels.show();
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)

  // ----- UP: FORWARD -----
  if (value > 829 && value <= 901 && direction != 1) {
    digitalWrite(MOTOR_IN1, LOW);    // short stop first
    digitalWrite(MOTOR_IN2, LOW);
    delay(200);

    digitalWrite(MOTOR_IN1, HIGH);   // forward
    digitalWrite(MOTOR_IN2, LOW);
    pixels.setPixelColor(0, pixels.Color(0, 255, 0));  // Green
    pixels.show();
    Serial.println("FORWARD");
    direction = 1;
  }

  // ----- DOWN: REVERSE -----
  if (value > 901 && value <= 981 && direction != 2) {
    digitalWrite(MOTOR_IN1, LOW);    // short stop first
    digitalWrite(MOTOR_IN2, LOW);
    delay(200);

    digitalWrite(MOTOR_IN1, LOW);    // reverse
    digitalWrite(MOTOR_IN2, HIGH);
    pixels.setPixelColor(0, pixels.Color(0, 0, 255));  // Blue
    pixels.show();
    Serial.println("REVERSE");
    direction = 2;
  }

  // ----- BACK: STOP (brake) -----
  if (value > 981 && direction != 0) {
    digitalWrite(MOTOR_IN1, LOW);    // both LOW + EN HIGH = brake
    digitalWrite(MOTOR_IN2, LOW);
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));  // Red
    pixels.show();
    Serial.println("STOP");
    direction = 0;
  }
}
