// ===================================================
// Young Engineer | Day 12 | Project-12: Mini Lift
// Version: 2026-12-23 20:13
// ===================================================
// A lift (elevator) with 4 floors. Each button calls the lift to a floor:
//   SELECT -> Ground floor (G)
//   UP     -> Floor 1
//   DOWN   -> Floor 2
//   BACK   -> Floor 3
// The motor turns FORWARD to go UP and REVERSE to go DOWN.
// Going one floor takes 1.5 seconds. At the floor, the motor BRAKES.
//
// LEDs show where the lift is:
//   G = LED 0-1,  Floor 1 = LED 2-3,  Floor 2 = LED 4-5,  Floor 3 = LED 6-7
//   Yellow while moving, Green when it stops at the floor.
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

int currentFloor = 0;      // the lift starts at the Ground floor
int floorTime = 1500;      // time to move one floor (ms)

void setup() {
  Serial.begin(9600);
  Serial.println("Day12_PR12 v2026-12-23 20:13");  // shows which code is loaded
  Serial.println("=== MINI LIFT ===");
  Serial.println("SELECT = G,  UP = 1,  DOWN = 2,  BACK = 3");

  pinMode(MOTOR_EN,  OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);
  digitalWrite(MOTOR_EN, HIGH);    // driver ON
  digitalWrite(MOTOR_IN1, LOW);    // motor stopped
  digitalWrite(MOTOR_IN2, LOW);

  pixels.begin();                  // start the RGB LEDs
  pixels.setBrightness(50);        // keep brightness low (safe for the board)

  // Show: lift at Ground floor (Green)
  pixels.clear();
  pixels.setPixelColor(0, pixels.Color(0, 255, 0));
  pixels.setPixelColor(1, pixels.Color(0, 255, 0));
  pixels.show();
  Serial.println("Lift at: G");
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)

  // ----- Which floor is called? -----
  int targetFloor = -1;              // -1 = no button
  if      (value > 981) targetFloor = 3;   // BACK
  else if (value > 901) targetFloor = 2;   // DOWN
  else if (value > 829) targetFloor = 1;   // UP
  else if (value > 600) targetFloor = 0;   // SELECT

  if (targetFloor != -1 && targetFloor != currentFloor) {
    Serial.print("Going to floor ");
    Serial.println(targetFloor);

    // ----- Move one floor at a time until we reach the target -----
    while (currentFloor != targetFloor) {

      if (targetFloor > currentFloor) {
        digitalWrite(MOTOR_IN1, HIGH);     // UP = forward
        digitalWrite(MOTOR_IN2, LOW);
        currentFloor = currentFloor + 1;
      } else {
        digitalWrite(MOTOR_IN1, LOW);      // DOWN = reverse
        digitalWrite(MOTOR_IN2, HIGH);
        currentFloor = currentFloor - 1;
      }

      // Show the floor we are moving to (Yellow = moving)
      pixels.clear();
      pixels.setPixelColor(currentFloor * 2,     pixels.Color(255, 150, 0));
      pixels.setPixelColor(currentFloor * 2 + 1, pixels.Color(255, 150, 0));
      pixels.show();

      delay(floorTime);                    // travel one floor
    }

    // ----- Arrived: BRAKE -----
    digitalWrite(MOTOR_IN1, LOW);
    digitalWrite(MOTOR_IN2, LOW);

    // Show the floor (Green = stopped here)
    pixels.clear();
    pixels.setPixelColor(currentFloor * 2,     pixels.Color(0, 255, 0));
    pixels.setPixelColor(currentFloor * 2 + 1, pixels.Color(0, 255, 0));
    pixels.show();

    Serial.print("Lift at: ");
    if (currentFloor == 0) Serial.println("G");
    else                   Serial.println(currentFloor);
  }
}
