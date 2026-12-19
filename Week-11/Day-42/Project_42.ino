/*
==================================================
Project-42 : Automatic Watering Timer (Final)
Board   : Young Engineer Board
Hardware:
  - Pump Output : D9 (direct)
  - Buttons     : A6 (resistor ladder)
  - Display     : 0.96" I2C OLED (U8g2)

Buttons:
  UP / DOWN -> selected time badhao / ghatao (sirf STOPPED mein)
  SELECT    -> WAIT <-> WATER edit badlo
  BACK      -> START / STOP automatic cycle

Cycle: WATER (pump ON) -> WAIT (pump OFF) -> WATER ... repeat
==================================================
*/

#include <Wire.h>
#include <U8g2lib.h>
#include <EEPROM.h>

#define PUMP_PIN    9
#define BUTTONS_PIN A6

// Calibrated button ranges
#define BTN_SELECT_MIN 920
#define BTN_SELECT_MAX 945
#define BTN_UP_MIN     845
#define BTN_UP_MAX     865
#define BTN_DOWN_MIN   780
#define BTN_DOWN_MAX   800
#define BTN_BACK_MIN   725
#define BTN_BACK_MAX   745

U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

// ---- Limits (seconds) ----
const unsigned long WAIT_MIN  = 5,  WAIT_MAX  = 21600;  // 5s se 6 ghante
const unsigned long WATER_MIN = 1,  WATER_MAX = 120;    // 1s se 2 min

// ---- Settings (default) ----
unsigned long waitSec  = 10;
unsigned long waterSec = 3;

// ---- EEPROM ----
#define EE_MAGIC_ADDR 0
#define EE_DATA_ADDR  2
const byte EE_MAGIC = 0x42;

// ---- State ----
bool running   = false;
bool pumpOn    = false;
bool editWait  = true;
unsigned long phaseStart = 0;
unsigned long cycleCount = 0;
unsigned long totalWaterSec = 0;

int lastBtn = 0;
unsigned long lastBtnTime = 0;
int lastShownSec = -1;
bool forceRedraw = true;

// ---------- EEPROM ----------
void saveSettings() {
  EEPROM.update(EE_MAGIC_ADDR, EE_MAGIC);
  EEPROM.put(EE_DATA_ADDR, waitSec);
  EEPROM.put(EE_DATA_ADDR + sizeof(unsigned long), waterSec);
}

void loadSettings() {
  if (EEPROM.read(EE_MAGIC_ADDR) != EE_MAGIC) return;
  unsigned long w, p;
  EEPROM.get(EE_DATA_ADDR, w);
  EEPROM.get(EE_DATA_ADDR + sizeof(unsigned long), p);
  if (w >= WAIT_MIN && w <= WAIT_MAX)   waitSec = w;
  if (p >= WATER_MIN && p <= WATER_MAX) waterSec = p;
}

// ---------- Helpers ----------
int readButton() {
  int v = analogRead(BUTTONS_PIN);
  if (v >= BTN_SELECT_MIN && v <= BTN_SELECT_MAX) return 4;
  if (v >= BTN_UP_MIN     && v <= BTN_UP_MAX)     return 1;
  if (v >= BTN_DOWN_MIN   && v <= BTN_DOWN_MAX)   return 2;
  if (v >= BTN_BACK_MIN   && v <= BTN_BACK_MAX)   return 3;
  return 0;
}

// Seconds ko "45s", "5m", "2m30s" jaisa text banata hai
void fmtTime(char* buf, unsigned long s) {
  unsigned long m = s / 60, r = s % 60;
  if (s < 60)      snprintf(buf, 12, "%lus", s);
  else if (r == 0) snprintf(buf, 12, "%lum", m);
  else             snprintf(buf, 12, "%lum%lus", m, r);
}

// Time badhne ke saath step bhi badhta hai
unsigned long stepUp(unsigned long v)   { return (v < 60) ? 5 : (v < 600) ? 30 : 300; }
unsigned long stepDown(unsigned long v) { return (v <= 60) ? 5 : (v <= 600) ? 30 : 300; }

void setPump(bool on) {
  pumpOn = on;
  digitalWrite(PUMP_PIN, on ? HIGH : LOW);
  phaseStart = millis();
  forceRedraw = true;
}

// ---------- Display ----------
void drawDisplay(int secLeft) {
  char b[14];
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_ncenB08_tr);
    u8g2.drawStr(5, 11, "WATERING TIMER");
    u8g2.drawHLine(0, 14, 128);

    fmtTime(b, waitSec);
    u8g2.drawStr(2, 26, (editWait && !running) ? ">WAIT :" : " WAIT :");
    u8g2.drawStr(62, 26, b);

    fmtTime(b, waterSec);
    u8g2.drawStr(2, 38, (!editWait && !running) ? ">WATER:" : " WATER:");
    u8g2.drawStr(62, 38, b);

    u8g2.drawStr(2, 50, " STATE:");
    if (!running)      u8g2.drawStr(62, 50, "STOPPED");
    else if (pumpOn)   u8g2.drawStr(62, 50, "WATERING");
    else               u8g2.drawStr(62, 50, "WAITING");

    if (running) {
      fmtTime(b, (unsigned long)secLeft);
      u8g2.drawStr(2, 62, " LEFT :");
      u8g2.drawStr(62, 62, b);
      snprintf(b, 8, "#%lu", cycleCount);
      u8g2.drawStr(100, 62, b);
    } else {
      u8g2.drawStr(2, 62, " BACK = START");
    }
  } while (u8g2.nextPage());
}

// ---------- Button actions ----------
void handleButton(int btn) {
  if (btn == 3) {                                   // BACK = START / STOP
    running = !running;
    if (running) {
      saveSettings();                               // start par settings save
      cycleCount = 1;
      setPump(true);
      Serial.println(F("[START] Auto cycle started, settings saved"));
    } else {
      setPump(false);
      Serial.print(F("[STOP] Cycles: "));
      Serial.print(cycleCount);
      Serial.print(F(" | Total watering: "));
      Serial.print(totalWaterSec);
      Serial.println(F("s"));
    }
  }
  else if (!running) {                              // baaki buttons sirf STOPPED mein
    if (btn == 4) {
      editWait = !editWait;
      Serial.println(editWait ? F("[EDIT] WAIT") : F("[EDIT] WATER"));
    }
    else if (btn == 1 || btn == 2) {
      unsigned long &val = editWait ? waitSec : waterSec;
      unsigned long mn = editWait ? WAIT_MIN : WATER_MIN;
      unsigned long mx = editWait ? WAIT_MAX : WATER_MAX;

      if (editWait) {
        if (btn == 1 && val + stepUp(val) <= mx)   val += stepUp(val);
        if (btn == 2 && val >= mn + stepDown(val)) val -= stepDown(val);
      } else {
        if (btn == 1 && val + 1 <= mx) val += 1;
        if (btn == 2 && val >= mn + 1) val -= 1;
      }
      Serial.print(F("[SET] WAIT="));  Serial.print(waitSec);
      Serial.print(F("s WATER="));     Serial.print(waterSec);
      Serial.println(F("s"));
    }
  }
  forceRedraw = true;
}

// ---------- Setup ----------
void setup() {
  Serial.begin(9600);
  delay(100);

  pinMode(PUMP_PIN, OUTPUT);
  pinMode(BUTTONS_PIN, INPUT);
  digitalWrite(PUMP_PIN, LOW);

  loadSettings();
  u8g2.begin();

  Serial.println(F("========================================"));
  Serial.println(F("  PROJECT-42 : AUTOMATIC WATERING TIMER "));
  Serial.println(F("========================================"));
  Serial.print(F("Loaded: WAIT="));  Serial.print(waitSec);
  Serial.print(F("s WATER="));       Serial.print(waterSec);
  Serial.println(F("s"));
  Serial.println(F("UP/DOWN=time  SELECT=WAIT/WATER  BACK=START/STOP"));
}

// ---------- Loop ----------
void loop() {
  // 1. Buttons
  int btn = readButton();
  if (btn != 0 && lastBtn == 0 && millis() - lastBtnTime > 150) {
    lastBtnTime = millis();
    handleButton(btn);
  }
  lastBtn = btn;

  // 2. Automatic timer
  unsigned long elapsed = millis() - phaseStart;
  unsigned long phaseMs = (pumpOn ? waterSec : waitSec) * 1000UL;

  if (running && elapsed >= phaseMs) {
    if (pumpOn) {
      totalWaterSec += waterSec;
      setPump(false);
      Serial.println(F("[TIMER] Watering done -> WAIT"));
    } else {
      cycleCount++;
      setPump(true);
      Serial.print(F("[TIMER] WATERING, cycle #"));
      Serial.println(cycleCount);
    }
    elapsed = 0;
    phaseMs = (pumpOn ? waterSec : waitSec) * 1000UL;
  }

  // 3. Display sirf tab update jab second badle ya kuch change ho
  int secLeft = (phaseMs > elapsed) ? (int)((phaseMs - elapsed + 999) / 1000) : 0;
  if (forceRedraw || (running && secLeft != lastShownSec)) {
    lastShownSec = secLeft;
    forceRedraw = false;
    drawDisplay(secLeft);
  }
}
