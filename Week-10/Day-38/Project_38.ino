/*
==================================================
Project-38 : Autonomous Path Navigator
Board   : Young Engineer Board / Auto-Botix
Hardware:
  - L293D : M11=D2, M12=D4, EN1=D6, M21=D7, M22=D8, EN2=D9
  - Ultrasonic on Servo : TRIG=D5, ECHO=A3, Servo=D10
  - RGB LEDs (8) : D11
  - Buzzer : D12
Logic:
  - Raasta khali -> FORWARD (green)
  - Obstacle <= 25 cm -> STOP, thoda BACK, SCAN left/right
  - Jahan zyada distance -> udhar TURN, phir FORWARD
  - Dono taraf band -> U-TURN
==================================================
*/

#include <Servo.h>
#include <Adafruit_NeoPixel.h>

#define TRIG_PIN   5
#define ECHO_PIN   A3
#define SERVO_PIN  10
#define BUZZER_PIN 12
#define RGB_PIN    11
#define NUM_LEDS   8

#define M11  2
#define M12  4
#define M_EN 6
#define M21  7
#define M22  8
#define M_EN2 9

// ---- Calibration ----
const int OBSTACLE_DIST = 25;     // cm, isse kam par ruko
const int CLEAR_MIN     = 20;     // cm, turn ke liye kam se kam khula raasta
const int ANGLE_LEFT    = 160;
const int ANGLE_RIGHT   = 20;
const int ANGLE_CENTER  = 90;
const unsigned long TURN_90_MS = 400;   // robot ko 90 degree ghumane ka time (apne robot se tune karo)
const unsigned long BACK_MS    = 300;

Servo scanServo;
Adafruit_NeoPixel rgb(NUM_LEDS, RGB_PIN, NEO_GRB + NEO_KHZ800);

// ---------- RGB ----------
void showColor(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < NUM_LEDS; i++) rgb.setPixelColor(i, rgb.Color(r, g, b));
  rgb.show();
}

// ---------- Motors ----------
// Note: Servo library Timer1 use karti hai, isliye D9 par analogWrite
// kaam nahi karta. Dono enable pins digitalWrite HIGH se full speed par hain.
void enableMotors(bool on) {
  digitalWrite(M_EN,  on ? HIGH : LOW);
  digitalWrite(M_EN2, on ? HIGH : LOW);
}

void stopMotors() {
  digitalWrite(M11, LOW); digitalWrite(M12, LOW);
  digitalWrite(M21, LOW); digitalWrite(M22, LOW);
  enableMotors(false);
}

void moveForward() {
  digitalWrite(M11, HIGH); digitalWrite(M12, LOW);
  digitalWrite(M21, HIGH); digitalWrite(M22, LOW);
  enableMotors(true);
}

void moveBackward() {
  digitalWrite(M11, LOW); digitalWrite(M12, HIGH);
  digitalWrite(M21, LOW); digitalWrite(M22, HIGH);
  enableMotors(true);
}

void turnLeft() {
  digitalWrite(M11, LOW);  digitalWrite(M12, HIGH);
  digitalWrite(M21, HIGH); digitalWrite(M22, LOW);
  enableMotors(true);
}

void turnRight() {
  digitalWrite(M11, HIGH); digitalWrite(M12, LOW);
  digitalWrite(M21, LOW);  digitalWrite(M22, HIGH);
  enableMotors(true);
}

// ---------- Distance ----------
int readOnce() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  if (duration == 0) return 400;          // echo nahi aaya = bahut door / khula
  return duration * 0.034 / 2;
}

// 3 readings ka median (noise kam karne ke liye)
int getDistance() {
  int a = readOnce(); delay(8);
  int b = readOnce(); delay(8);
  int c = readOnce();
  if (a > b) { int t = a; a = b; b = t; }
  if (b > c) { int t = b; b = c; c = t; }
  if (a > b) { int t = a; a = b; b = t; }
  return b;
}

int scanAt(int angle) {
  scanServo.write(angle);
  delay(450);                              // servo ko settle hone do
  return getDistance();
}

void beep(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER_PIN, HIGH); delay(80);
    digitalWrite(BUZZER_PIN, LOW);  delay(80);
  }
}

// ---------- Obstacle handling ----------
void avoidObstacle() {
  stopMotors();
  showColor(255, 0, 0);                    // Red = obstacle
  beep(2);
  Serial.println(F("[OBSTACLE] Stop - scanning"));

  // Thoda peeche, taki scan/turn ke liye jagah mile
  moveBackward();
  delay(BACK_MS);
  stopMotors();

  int leftDist  = scanAt(ANGLE_LEFT);
  int rightDist = scanAt(ANGLE_RIGHT);
  scanServo.write(ANGLE_CENTER);
  delay(300);

  Serial.print(F("Left: "));  Serial.print(leftDist);
  Serial.print(F(" cm | Right: ")); Serial.print(rightDist);
  Serial.println(F(" cm"));

  showColor(0, 0, 255);                    // Blue = turning

  if (leftDist < CLEAR_MIN && rightDist < CLEAR_MIN) {
    Serial.println(F("[PATH] Dono taraf band -> U-TURN"));
    turnRight();
    delay(TURN_90_MS * 2);
  }
  else if (leftDist > rightDist) {
    Serial.println(F("[PATH] LEFT khula hai -> turn left"));
    turnLeft();
    delay(TURN_90_MS);
  }
  else {
    Serial.println(F("[PATH] RIGHT khula hai -> turn right"));
    turnRight();
    delay(TURN_90_MS);
  }

  stopMotors();
  delay(150);
}

// ---------- Setup / Loop ----------
void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(M11, OUTPUT); pinMode(M12, OUTPUT); pinMode(M_EN, OUTPUT);
  pinMode(M21, OUTPUT); pinMode(M22, OUTPUT); pinMode(M_EN2, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  stopMotors();

  rgb.begin();
  rgb.setBrightness(80);
  showColor(0, 0, 0);

  scanServo.attach(SERVO_PIN);
  scanServo.write(ANGLE_CENTER);
  delay(1000);

  Serial.println(F("===================================="));
  Serial.println(F("  PROJECT-38 : AUTONOMOUS NAVIGATOR "));
  Serial.println(F("===================================="));

  beep(1);
  delay(1500);                             // start se pehle 1.5 sec ruko
}

void loop() {
  int distance = getDistance();

  Serial.print(F("Front: "));
  Serial.print(distance);
  Serial.println(F(" cm"));

  if (distance > 0 && distance <= OBSTACLE_DIST) {
    avoidObstacle();
  } else {
    showColor(0, 255, 0);                  // Green = forward
    moveForward();
  }

  delay(30);
}
