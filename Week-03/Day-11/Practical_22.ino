// ===================================================
// Young Engineer | Day 11 | Practical-22: Create speed levels
// Version: 2026-12-23 19:51
// ===================================================
// Like the regulator of a ceiling fan: fixed speed levels.
//   UP   -> next speed level
//   DOWN -> lower speed level
//
//   Level 0 = OFF       (PWM   0)
//   Level 1 = Slow      (PWM 100)
//   Level 2 = Medium    (PWM 150)
//   Level 3 = Fast      (PWM 200)
//   Level 4 = Full      (PWM 255)
// The LEDs show the level: 1 LED = level 1, 2 LEDs = level 2 ...
//
// Connect the motor to the MOTOR1 connector.
// Use the 9V adapter / battery and keep switch SW1 on VCC.
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define MOTOR_EN   6    // enable pin (speed) - a PWM pin
#define MOTOR_IN1  2    // Motor 1 - input 1
#define MOTOR_IN2  4    // Motor 1 - input 2
#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int level = 0;             // current speed level (0 to 4)
bool wasPressed = false;   // remembers if a button is already being held

void setup() {
  Serial.begin(9600);
  Serial.println("Day11_P22 v2026-12-23 19:51");  // shows which code is loaded
  Serial.println("UP = faster,  DOWN = slower");

  pinMode(MOTOR_EN,  OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  // Direction: forward
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
  analogWrite(MOTOR_EN, 0);        // start: motor OFF

  pixels.begin();                  // start the RGB LEDs
  pixels.setBrightness(50);        // keep brightness low (safe for the board)
  pixels.clear();
  pixels.show();

  Serial.println("Level 0 - OFF");
}

void loop() {
  int value = analogRead(BTN_PIN);   // read the buttons (0 to 1023)
  bool anyPressed = (value > 600);

  // Do something only at the moment a button is pressed
  if (anyPressed == true && wasPressed == false) {

    if (value > 829 && value <= 901) {          // UP -> faster
      if (level < 4) level = level + 1;
    }
    else if (value > 901 && value <= 981) {     // DOWN -> slower
      if (level > 0) level = level - 1;
    }

    // Choose the PWM speed for this level
    int speed = 0;
    if (level == 0) { speed = 0;   Serial.println("Level 0 - OFF"); }
    if (level == 1) { speed = 100; Serial.println("Level 1 - Slow"); }
    if (level == 2) { speed = 150; Serial.println("Level 2 - Medium"); }
    if (level == 3) { speed = 200; Serial.println("Level 3 - Fast"); }
    if (level == 4) { speed = 255; Serial.println("Level 4 - Full"); }

    analogWrite(MOTOR_EN, speed);    // set the motor speed

    // Show the level on the LEDs
    pixels.clear();
    for (int i = 0; i < level; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 150, 255));  // Light blue
    }
    pixels.show();

    delay(50);                       // small wait so one press counts once
  }

  wasPressed = anyPressed;           // remember the button for next time
}
