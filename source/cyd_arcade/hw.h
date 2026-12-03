// ============================================================================
//  hw.h - pins, PWM (backlight + speaker), unified input (touch / BOOT / web)
// ============================================================================
#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <XPT2046_Touchscreen.h>
#include <Preferences.h>
#include "gfx.h"

#define PIN_BL   21
#define PIN_SPK  26
#define PIN_BOOT 0
#define T_CLK 25
#define T_MISO 39
#define T_MOSI 32
#define T_CS 33
#define T_IRQ 36

Preferences prefs;
#ifdef TFT_INVERSION_ON
  #define INV_DEFAULT true
#else
  #define INV_DEFAULT false
#endif
bool invertOn = INV_DEFAULT;
bool soundOn = true, menuClick = true;
int  brightLvl = 8;                                  // 1..10

#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  #define PWM_BL_INIT()  ledcAttach(PIN_BL, 5000, 8)
  #define PWM_BL(v)      ledcWrite(PIN_BL, v)
  #define PWM_SPK_INIT() ledcAttach(PIN_SPK, 2000, 8)
  #define PWM_TONE(f)    ledcWriteTone(PIN_SPK, f)
  #define PWM_SPK_DUTY(v) ledcWrite(PIN_SPK, v)
#else
  #define PWM_BL_INIT()  do { ledcSetup(0, 5000, 8); ledcAttachPin(PIN_BL, 0); } while (0)
  #define PWM_BL(v)      ledcWrite(0, v)
  #define PWM_SPK_INIT() do { ledcSetup(2, 2000, 8); ledcAttachPin(PIN_SPK, 2); } while (0)
  #define PWM_TONE(f)    ledcWriteTone(2, f)
  #define PWM_SPK_DUTY(v) ledcWrite(2, v)
#endif

void setBright(int l) { brightLvl = constrain(l, 1, 10); PWM_BL(brightLvl * 255 / 10); }
uint32_t beepOff = 0;
int volLvl = 3;                                      // 1..10 (speaker duty cycle = loudness)
const uint8_t VOL_DUTY[10] = {1, 2, 3, 5, 8, 13, 21, 34, 64, 128};
void beep(int f, int ms) {
  if (!soundOn) return;
  PWM_TONE(f); PWM_SPK_DUTY(VOL_DUTY[constrain(volLvl, 1, 10) - 1]);
  beepOff = millis() + ms;
}
void beepTick() { if (beepOff && millis() > beepOff) { PWM_TONE(0); beepOff = 0; } }

// ---- input ------------------------------------------------------------------
enum { K_UP = 1, K_DN = 2, K_LT = 4, K_RT = 8, K_OK = 16, K_BK = 32 };
struct Touch { bool down = false, just = false, rel = false; int x = 0, y = 0, sx = 0, sy = 0; uint32_t t0 = 0; } T;
struct WebTouch { volatile bool down = false, latch = false; volatile int x = 0, y = 0; } WT;
volatile uint8_t webHeld = 0, webLatch = 0;
uint8_t kHeld = 0, kPrev = 0, kPress = 0;
int  cal[4] = {200, 3700, 240, 3800};                // raw x0,x1,y0,y1
int  rawX = 0, rawY = 0; bool physNow = false;

SPIClass tsSPI(VSPI);
XPT2046_Touchscreen ts(T_CS, T_IRQ);

void touchBegin() { tsSPI.begin(T_CLK, T_MISO, T_MOSI, T_CS); ts.begin(tsSPI); ts.setRotation(1); }

void inputUpdate() {
  static uint32_t lastDown = 0;
  uint32_t now = millis();
  T.just = false; T.rel = false;
  int nx = T.x, ny = T.y; physNow = false;
  bool want = false;
  if (ts.tirqTouched() && ts.touched()) {
    TS_Point p = ts.getPoint(); rawX = p.x; rawY = p.y; physNow = true; want = true;
    nx = constrain(map(p.x, cal[0], cal[1], 0, SW - 1), 0, SW - 1);
    ny = constrain(map(p.y, cal[2], cal[3], 0, SH - 1), 0, SH - 1);
  }
  if (WT.down || WT.latch) { want = true; nx = WT.x; ny = WT.y; WT.latch = false; }
  if (want) {
    lastDown = now;
    if (!T.down) { T.just = true; T.sx = nx; T.sy = ny; T.t0 = now; }
    T.down = true; T.x = nx; T.y = ny;
  } else if (T.down && now - lastDown > 60) { T.down = false; T.rel = true; }

  kHeld = webHeld | (digitalRead(PIN_BOOT) == LOW ? K_BK : 0);
  kPress = (kHeld & ~kPrev) | webLatch; webLatch = 0; kPrev = kHeld;
}
bool inBack() { return T.just && T.x < 44 && T.y < 30; }   // top-left corner = back
