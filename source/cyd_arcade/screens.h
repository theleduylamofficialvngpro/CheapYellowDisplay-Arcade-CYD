// ============================================================================
//  screens.h - boot, Bruce-style carousel menu, Remote info, Config, Calibration
// ============================================================================
#pragma once
#include <WiFi.h>
#include <time.h>
#include "games2.h"

enum Scr { S_BOOT, S_MENU, S_SNAKE, S_PONG, S_FLAPPY, S_BREAKOUT, S_INVADERS, S_REMOTE, S_CONFIG, S_WIFI, S_KEYB, S_CALIB };
Scr scr = S_BOOT;

bool apMode = false; uint32_t lastWebMs = 0;
const char* AP_SSID = "CYD-Arcade";
String apPassS = "cyd12345";
#define AP_PASS (apPassS.c_str())
int fpsShown = 0;
int bootPct = 0; const char* bootMsg = "Starting";

inline bool webActive() { return millis() - lastWebMs < 3000; }
void go(Scr s);

// time settings + helpers
bool use24 = true, showSec = true; int tzHours = 7;
const char* statusTitle = nullptr;
void timeStr(char* o, size_t n) {
  time_t t0 = time(nullptr);
  if (t0 < 1700000000) { strcpy(o, showSec ? "--:--:--" : "--:--"); return; }
  struct tm t; localtime_r(&t0, &t);
  int h = t.tm_hour; const char* ap = "";
  if (!use24) { ap = h >= 12 ? " PM" : " AM"; h = h % 12; if (!h) h = 12; }
  if (showSec) snprintf(o, n, use24 ? "%02d:%02d:%02d%s" : "%d:%02d:%02d%s", h, t.tm_min, t.tm_sec, ap);
  else         snprintf(o, n, use24 ? "%02d:%02d%s" : "%d:%02d%s", h, t.tm_min, ap);
}
// toast + boot ticker
String toastMsg; uint32_t toastUntil = 0;
void toast(const char* m, int ms = 1800) { toastMsg = m; toastUntil = millis() + ms; dirty(0, 192, SW, 48); }
void drawToast() {
  if (millis() >= toastUntil) return;
  int w = min(300, 40 + (int)toastMsg.length() * 11);
  fRR(160 - w / 2, 200, w, 30, 15, AC);
  txt(toastMsg.c_str(), 160, 215, MC_DATUM, C565(255, 255, 255), &FreeMonoBold9pt7b);
}

// ------------------------------------------------------------ status bar ---
void drawStatus() {
  char b[20]; timeStr(b, sizeof(b));
  txt(b, 12, 14, ML_DATUM, AC, &FreeMonoBold9pt7b);
  if (statusTitle) txt(statusTitle, 188, 14, MC_DATUM, FG, &FreeMonoBold9pt7b);
  // wifi bars
  int rs = WiFi.RSSI(), lit = apMode ? 0 : (rs > -55 ? 4 : rs > -65 ? 3 : rs > -75 ? 2 : (WiFi.status() == WL_CONNECTED ? 1 : 0));
  for (int i = 0; i < 4; i++) fR(232 + i * 6, 20 - (i + 1) * 4, 4, (i + 1) * 4, i < lit ? AC : ACD);
  if (apMode) txt("AP", 262, 14, ML_DATUM, AC, &FreeMonoBold9pt7b);
  // web link globe
  uint16_t gc = webActive() ? AC : ACD; int gx = 294, gy = 13;
  fC(gx, gy, 8, gc); fC(gx, gy, 6, BG);
  hl(gx - 8, gy, 17, gc); fR(gx, gy - 8, 1, 17, gc); fC(gx, gy, 4, BG); fR(gx - 4, gy - 1, 9, 1, gc);
  spr.drawEllipse(gx - gOX, gy - gOY, 4, 8, gc);
  if (webActive()) fC(gx + 7, gy - 6, 3, GRN);
  hl(8, 27, 304, ACD);
}

// ------------------------------------------------------------------ boot ---
void drawBoot() {
  spr.fillSprite(BG);
  ring(2, 2, SW - 4, SH - 4, 8, 1, ACD);
  iPad(160, 82, AC);
  txtSp("CYD ARCADE", 160, 138, 4, FG, &FreeMonoBold18pt7b);
  txt(bootMsg, 160, 172, MC_DATUM, DIMC, &FreeMono9pt7b);
  fRR(70, 190, 180, 10, 5, ACP);
  int w = max(10, 180 * bootPct / 100);
  fRR(70, 190, w, 10, 5, AC, ACP);
}

// ------------------------------------------------------------------ menu ---
struct App { const char* name; const char* sub; Scr s; uint8_t icon; };
const App APPS[] = {
  {"Snake", "Eat. Grow. Repeat.", S_SNAKE, 0},
  {"Ping Pong", "Beat the CPU to 7", S_PONG, 1},
  {"Flappy Bird", "Tap to flap", S_FLAPPY, 4},
  {"Breakout", "Swipe left / right", S_BREAKOUT, 5},
  {"Invaders", "Swipe left / right", S_INVADERS, 6},
  {"Remote", "Web D-Pad + Screen", S_REMOTE, 2},
  {"Config", "Look and feel", S_CONFIG, 3},
};
const int NAPP = sizeof(APPS) / sizeof(APPS[0]);
int menuSel = 0, menuPrev = 0, menuDir = 0; uint32_t animT0 = 0;
const int ANIM_MS = 240, SLIDE = 210;

float ease(float t) { t = 1 - t; return 1 - t * t * t; }
bool menuAnimating() { return menuDir != 0 && millis() - animT0 < ANIM_MS; }
void menuMove(int d) {
  menuPrev = menuSel; menuSel = (menuSel + d + NAPP) % NAPP; menuDir = d; animT0 = millis(); if (menuClick) beep(1200, 12);
}
void drawMenu() {
  spr.fillSprite(BG);
  ring(2, 2, SW - 4, SH - 4, 8, 1, AC);
  statusTitle = nullptr; drawStatus();
  float t = 1; if (menuDir) { t = (millis() - animT0) / (float)ANIM_MS; if (t >= 1) { t = 1; menuDir = 0; } }
  float e = ease(t);
  int cy = 104;
  if (menuDir) {
    drawIcon(APPS[menuPrev].icon, 160 - (int)(menuDir * SLIDE * e), cy, mix565(AC, BG, (int)(200 * e)));
    drawIcon(APPS[menuSel].icon, 160 + (int)(menuDir * SLIDE * (1 - e)), cy, mix565(AC, BG, (int)(200 * (1 - e))));
    fR(4, 29, 50, 152, BG); fR(266, 29, 50, 152, BG);
  } else drawIcon(APPS[menuSel].icon, 160, cy, AC);
  chevron(26, 104, -1, 11, AC); chevron(294, 104, 1, 11, AC);
  txtSp(APPS[menuSel].name, 160, 188, strlen(APPS[menuSel].name) > 9 ? 0 : 5, AC, &FreeMonoBold18pt7b);
  txt(APPS[menuSel].sub, 160, 210, MC_DATUM, DIMC, &FreeMono9pt7b);
  for (int i = 0; i < NAPP; i++) fC(160 + (i - (NAPP - 1) * 0.5f) * 14, 228, i == menuSel ? 3 : 2, i == menuSel ? AC : ACD);
}
void menuUpdate() {
  if (kPress & K_LT) menuMove(-1);
  if (kPress & K_RT) menuMove(1);
  if (kPress & K_OK) { go(APPS[menuSel].s); return; }
  if (T.rel) {
    int dx = T.x - T.sx, dy = T.y - T.sy;
    if (abs(dx) > 40 && abs(dx) > abs(dy)) menuMove(dx > 0 ? -1 : 1);
    else if (abs(dx) < 16 && abs(dy) < 16 && T.sy > 28) {
      if (T.sx < 64) menuMove(-1); else if (T.sx > 256) menuMove(1); else go(APPS[menuSel].s);
    }
  }
  if (menuAnimating()) dirty(4, 28, 312, 210);
}

// ---------------------------------------------------------------- remote ---
String ipStr() { return apMode ? WiFi.softAPIP().toString() : WiFi.localIP().toString(); }
void drawRemote() {
  spr.fillSprite(BG);
  ring(2, 2, SW - 4, SH - 4, 8, 1, AC);
  statusTitle = nullptr; drawStatus();
  chevron(18, 44, -1, 6, DIMC);
  txt("REMOTE", 34, 44, ML_DATUM, FG, &FreeMonoBold9pt7b);
  fRR(14, 62, 292, 112, 12, ACD); fRR(16, 64, 288, 108, 10, PANEL, ACD);
  txt(apMode ? "HOTSPOT ADDRESS" : "OPEN IN BROWSER", 160, 78, MC_DATUM, DIMC, &FreeMono9pt7b);
  String ip = ipStr();
  txt(ip.c_str(), 160, 106, MC_DATUM, AC, &FreeMonoBold18pt7b);
  if (apMode) {
    char b[48]; snprintf(b, sizeof(b), "Wi-Fi: %s", AP_SSID); txt(b, 160, 138, MC_DATUM, FG, &FreeMonoBold9pt7b);
    snprintf(b, sizeof(b), "Pass: %s", AP_PASS);               txt(b, 160, 156, MC_DATUM, FG, &FreeMonoBold9pt7b);
  } else {
    txt("http://cyd-arcade.local", 160, 138, MC_DATUM, FG, &FreeMonoBold9pt7b);
    String s = "Wi-Fi: " + WiFi.SSID(); txt(s.c_str(), 160, 156, MC_DATUM, DIMC, &FreeMono9pt7b);
  }
  bool w = webActive();
  fRR(60, 188, 200, 32, 16, w ? mix565(GRN, BG, 170) : ACP);
  fC(82, 204, 5, w ? GRN : DIMC);
  txt(w ? "Browser connected" : "Waiting for browser", 96, 204, ML_DATUM, w ? GRN : DIMC, &FreeMonoBold9pt7b);
}

// ----------------------------------------------------------- calibration ---
int calStep = 0; long calSX = 0, calSY = 0; int calN = 0; int calPt[2][2];
const int CAL_TX[2] = {24, 296}, CAL_TY[2] = {24, 216};
void calStart() { calStep = 0; calN = 0; calSX = calSY = 0; }
void drawCalib() {
  spr.fillSprite(BG);
  ring(2, 2, SW - 4, SH - 4, 8, 1, ACD);
  txt("TOUCH CALIBRATION", 160, 92, MC_DATUM, FG, &FreeMonoBold12pt7b);
  txt("Press and release the target", 160, 120, MC_DATUM, DIMC, &FreeMono9pt7b);
  int x = CAL_TX[calStep], y = CAL_TY[calStep];
  fC(x, y, 14, ACD); fC(x, y, 9, BG); fC(x, y, 3, AC);
  wline(x - 20, y, x + 20, y, 1, AC); wline(x, y - 20, x, y + 20, 1, AC);
}
void calibUpdate() {
  if (physNow) { calSX += rawX; calSY += rawY; calN++; }
  if (T.rel && calN > 3) {
    calPt[calStep][0] = calSX / calN; calPt[calStep][1] = calSY / calN; calN = 0; calSX = calSY = 0;
    if (calStep == 0) { calStep = 1; dirtyAll(); beep(900, 40); }
    else {
      float sx = (calPt[1][0] - calPt[0][0]) / (float)(CAL_TX[1] - CAL_TX[0]);
      float sy = (calPt[1][1] - calPt[0][1]) / (float)(CAL_TY[1] - CAL_TY[0]);
      cal[0] = calPt[0][0] - CAL_TX[0] * sx;  cal[1] = calPt[0][0] + (SW - 1 - CAL_TX[0]) * sx;
      cal[2] = calPt[0][1] - CAL_TY[0] * sy;  cal[3] = calPt[0][1] + (SH - 1 - CAL_TY[0]) * sy;
      prefs.putBytes("cal", cal, sizeof(cal)); beep(1400, 80); go(S_MENU);
    }
  } else if (T.rel) calN = 0;
}
