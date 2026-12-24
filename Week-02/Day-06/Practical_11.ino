// ===================================================
// Young Engineer | Day 6 | Practical-11: Mix colours with R, G, B values
// Version: 2026-12-23 18:21
// ===================================================
// Every RGB LED has 3 tiny lights inside: Red, Green and Blue.
// Each one can be 0 (OFF) to 255 (full).
// By mixing them we can make any colour!
//
//   pixels.Color(R, G, B)

#include <Adafruit_NeoPixel.h>

#define LED_PIN    11   // RGB LEDs are connected to pin D11
#define NUMPIXELS  8    // Our board has 8 RGB LEDs

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(9600);
  Serial.println("Day06_P11 v2026-12-23 18:21");  // shows which code is loaded

  pixels.begin();            // start the RGB LEDs
  pixels.setBrightness(50);  // keep brightness low (safe for the board)

  //                          R    G    B
  pixels.setPixelColor(0, pixels.Color(255,   0,   0));  // Red
  pixels.setPixelColor(1, pixels.Color(  0, 255,   0));  // Green
  pixels.setPixelColor(2, pixels.Color(  0,   0, 255));  // Blue
  pixels.setPixelColor(3, pixels.Color(255, 255,   0));  // Yellow  = Red + Green
  pixels.setPixelColor(4, pixels.Color(  0, 255, 255));  // Cyan    = Green + Blue
  pixels.setPixelColor(5, pixels.Color(255,   0, 255));  // Magenta = Red + Blue
  pixels.setPixelColor(6, pixels.Color(255, 255, 255));  // White   = Red + Green + Blue
  pixels.setPixelColor(7, pixels.Color(255, 100,   0));  // Orange  = full Red + a little Green
  pixels.show();             // send all colours to the LEDs

  Serial.println("LED 0 = Red     (255,   0,   0)");
  Serial.println("LED 1 = Green   (  0, 255,   0)");
  Serial.println("LED 2 = Blue    (  0,   0, 255)");
  Serial.println("LED 3 = Yellow  (255, 255,   0)  Red + Green");
  Serial.println("LED 4 = Cyan    (  0, 255, 255)  Green + Blue");
  Serial.println("LED 5 = Magenta (255,   0, 255)  Red + Blue");
  Serial.println("LED 6 = White   (255, 255, 255)  All three");
  Serial.println("LED 7 = Orange  (255, 100,   0)  Red + a little Green");
}

void loop() {
  // Nothing to repeat - the colours stay ON
}
