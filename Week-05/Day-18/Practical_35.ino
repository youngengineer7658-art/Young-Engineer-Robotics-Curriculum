/*
==================================================
Practical-35 : LED ON/OFF by Distance
Board   : Young Engineer Board
Hardware:
  - Ultrasonic : TRIG -> D5, ECHO -> A3
  - RGB LEDs   : D11 (8 NeoPixel)
Logic:
  - Distance <= 20 cm -> LED ON  (white)
  - Distance  > 20 cm -> LED OFF
==================================================
*/

#include <Adafruit_NeoPixel.h>

#define TRIG_PIN   5
#define ECHO_PIN   A3
#define LED_PIN    11
#define LED_COUNT  8

const int ON_DISTANCE = 20;   // cm, isse kam/barabar par LED ON

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000);  // 25 ms timeout
  if (duration == 0) return 999;                   // koi object nahi
  return duration * 0.034 / 2;
}

void ledOn() {
  for (int i = 0; i < LED_COUNT; i++)
    strip.setPixelColor(i, strip.Color(255, 255, 255));
  strip.show();
}

void ledOff() {
  strip.clear();
  strip.show();
}

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  strip.begin();
  strip.setBrightness(100);
  ledOff();

  Serial.println(F("===== PRACTICAL-35: LED BY DISTANCE ====="));
}

void loop() {
  int distance = getDistance();

  Serial.print(F("Distance: "));
  if (distance == 999) Serial.print(F("--"));
  else Serial.print(distance);
  Serial.print(F(" cm  |  LED: "));

  if (distance > 0 && distance <= ON_DISTANCE) {
    ledOn();
    Serial.println(F("ON"));
  } else {
    ledOff();
    Serial.println(F("OFF"));
  }

  delay(100);
}
