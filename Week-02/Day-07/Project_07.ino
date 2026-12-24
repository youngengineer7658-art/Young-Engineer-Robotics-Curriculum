// ===================================================
// Young Engineer | Day 7 | Project-7: Mood Lamp
// Version: 2026-12-23 18:36
// ===================================================
// Choose your MOOD with a button - the lamp shows a matching light:
//   SELECT -> HAPPY : warm yellow light
//   UP     -> CALM  : soft blue "breathing" light
//   DOWN   -> PARTY : moving rainbow
//   BACK   -> SLEEP : dim orange light that slowly fades OFF
// Turn the knob to change the brightness.
//
// Button values on our board (pin A6):
//   SELECT = 796,  UP = 862,  DOWN = 940,  BACK = 1023,  No button = 0

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs
#define BTN_PIN    A6   // all buttons are on pin A6
#define POT_PIN    A7   // potentiometer is connected to pin A7

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int  mood = 0;             // 0 = none, 1 = Happy, 2 = Calm, 3 = Party, 4 = Sleep
int  breath = 0;           // brightness for the Calm "breathing" light
int  breathStep = 3;       // +3 = getting brighter, -3 = getting dimmer
long partyHue = 0;         // colour for the Party rainbow
int  sleepLevel = 255;     // brightness for the Sleep fade

void setup() {
  Serial.begin(9600);
  Serial.println("Day07_PR07 v2026-12-23 18:36");  // shows which code is loaded
  Serial.println("=== MOOD LAMP ===");
  Serial.println("SELECT = Happy, UP = Calm, DOWN = Party, BACK = Sleep");
  Serial.println("Knob = brightness");

  pixels.begin();            // start the RGB LEDs
}

void loop() {
  // ----- 1. Which mood button is pressed? -----
  int value = analogRead(BTN_PIN);
  int newMood = 0;
  if      (value > 981) newMood = 4;   // BACK   -> Sleep
  else if (value > 901) newMood = 3;   // DOWN   -> Party
  else if (value > 829) newMood = 2;   // UP     -> Calm
  else if (value > 600) newMood = 1;   // SELECT -> Happy

  if (newMood != 0 && newMood != mood) {
    mood = newMood;
    if (mood == 1) Serial.println("Mood: HAPPY");
    if (mood == 2) Serial.println("Mood: CALM");
    if (mood == 3) Serial.println("Mood: PARTY");
    if (mood == 4) { Serial.println("Mood: SLEEP"); sleepLevel = 255; }
  }

  // ----- 2. Knob sets the brightness (5 to 100, safe for the board) -----
  int potValue = analogRead(POT_PIN);
  pixels.setBrightness(map(potValue, 0, 1023, 5, 100));

  // ----- 3. Show the light for the mood -----
  if (mood == 1) {
    // HAPPY: warm yellow
    pixels.fill(pixels.Color(255, 160, 0));
  }
  else if (mood == 2) {
    // CALM: blue light that slowly gets brighter and dimmer
    breath = breath + breathStep;
    if (breath >= 255) { breath = 255; breathStep = -3; }
    if (breath <= 10)  { breath = 10;  breathStep =  3; }
    pixels.fill(pixels.Color(0, breath / 3, breath));
  }
  else if (mood == 3) {
    // PARTY: moving rainbow
    for (int i = 0; i < NUMPIXELS; i++) {
      long hue = partyHue + (i * 65536L / NUMPIXELS);
      pixels.setPixelColor(i, pixels.gamma32(pixels.ColorHSV(hue)));
    }
    partyHue = partyHue + 400;
    if (partyHue >= 65536) partyHue = partyHue - 65536;
  }
  else if (mood == 4) {
    // SLEEP: dim orange that fades to OFF in about 5 seconds
    if (sleepLevel > 0) sleepLevel = sleepLevel - 1;
    pixels.fill(pixels.Color(sleepLevel, sleepLevel / 4, 0));
  }
  else {
    pixels.clear();          // no mood chosen yet
  }

  pixels.show();
  delay(20);
}
