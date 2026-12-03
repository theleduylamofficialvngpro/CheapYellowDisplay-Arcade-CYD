// ============================================================================
//  games2.h - Breakout + Invaders (swipe left/right to move)
// ============================================================================
#pragma once
#include "games.h"

// ============================================================ BREAKOUT ======
#define BO_COLS 10
#define BO_ROWS 6
#define BO_W 28
#define BO_H 11
#define BO_PX 30
#define BO_PY 13
#define BO_X0 10
#define BO_Y0 38
#define BO_PADY 212
#define BO_PADH 8
bool boBrick[BO_ROWS][BO_COLS];
int boLeft, boLives, boScore, boLevel, boBest, boLastTx;
uint8_t boState = 0;                           // 0 ready, 1 play, 2 over
float boX = 160, boBX, boBY, boVX, boVY, boPW = 54; uint32_t boDead;
const uint8_t BO_PAL[BO_ROWS] = {5, 3, 7, 2, 1, 0};

float boSpeed() { return min(340.0f, (float)((diff == 0 ? 170 : diff == 1 ? 200 : 235) + (boLevel - 1) * 12)); }
void boBall() { boState = 0; boBX = boX; boBY = BO_PADY - 5; boVX = boVY = 0; dirtyAll(); }
void boLevelInit() {
  for (int r = 0; r < BO_ROWS; r++) for (int c = 0; c < BO_COLS; c++) boBrick[r][c] = true;
  boLeft = BO_ROWS * BO_COLS; boBall();
}
void breakoutStart() {
  boLevel = 1; boScore = 0; boLives = diff == 0 ? 4 : diff == 1 ? 3 : 2; boPW = diff == 0 ? 62 : diff == 1 ? 54 : 46; boX = SW / 2;
  partsClear(); boLevelInit();
}
void breakoutUpdate(float dt) {
  uint32_t now = millis();
  float opx = boX, obx = boBX, oby = boBY;
  if (T.down) { if (T.just) boLastTx = T.x; else { boX += (T.x - boLastTx) * 1.7f; boLastTx = T.x; } }
  if (kHeld & K_LT) boX -= 330 * dt;
  if (kHeld & K_RT) boX += 330 * dt;
  boX = constrain(boX, boPW / 2 + 8, SW - 8 - boPW / 2);
  if (boState == 0) {
    boBX = boX; boBY = BO_PADY - 5;
    if ((T.rel && abs(T.x - T.sx) < 10 && abs(T.y - T.sy) < 10) || (kPress & K_OK) || (kPress & K_UP)) {
      float a = random(-25, 26) * PI / 180.0f; boState = 1; boVX = boSpeed() * sin(a); boVY = -boSpeed() * cos(a); beep(600, 20);
    }
  } else if (boState == 2) {
    if (now - boDead > 600 && (T.just || (kPress & K_OK))) breakoutStart();
  } else {
    float sp = boSpeed(); int n = max(1, (int)ceil(sp * dt / 3.0f)); float sd = dt / n;
    for (int i = 0; i < n && boState == 1; i++) {
      float px = boBX, py = boBY; boBX += boVX * sd; boBY += boVY * sd;
      if (boBX < 11) { boBX = 11; boVX = fabs(boVX); beep(300, 10); }
      if (boBX > SW - 11) { boBX = SW - 11; boVX = -fabs(boVX); beep(300, 10); }
      if (boBY < 33) { boBY = 33; boVY = fabs(boVY); beep(300, 10); }
      if (boVY > 0 && boBY + 4 >= BO_PADY && py + 4 <= BO_PADY + 3 && fabs(boBX - boX) <= boPW / 2 + 4) {
        float o = constrain((boBX - boX) / (boPW / 2), -1.0f, 1.0f), a = o * 58 * PI / 180.0f;
        boVX = sp * sin(a); boVY = -sp * cos(a); boBY = BO_PADY - 4; beep(520, 15);
      }
      int c0 = (int)((boBX - BO_X0) / BO_PX), r0 = (int)((boBY - BO_Y0) / BO_PY);
      bool hit = false;
      for (int r = r0 - 1; r <= r0 + 1 && !hit; r++) for (int c = c0 - 1; c <= c0 + 1 && !hit; c++) {
        if (r < 0 || c < 0 || r >= BO_ROWS || c >= BO_COLS || !boBrick[r][c]) continue;
        int bx = BO_X0 + c * BO_PX, by = BO_Y0 + r * BO_PY;
        if (boBX >= bx - 3 && boBX <= bx + BO_W + 3 && boBY >= by - 3 && boBY <= by + BO_H + 3) {
          boBrick[r][c] = false; boLeft--; hit = true;
          if (py < by - 1 || py > by + BO_H + 1) boVY = -boVY; else boVX = -boVX;
          boScore += (BO_ROWS - r) * 10; if (boScore > boBest) { boBest = boScore; }
          dirty(bx - 1, by - 1, BO_W + 2, BO_H + 2); dirty(0, 0, SW, 28);
          burst(bx + BO_W / 2, by + BO_H / 2, PALS[BO_PAL[r]].c, 10); beep(380 + (BO_ROWS - r) * 90, 18);
        }
      }
      if (boLeft == 0) { boLevel++; beep(1300, 120); boLevelInit(); return; }
      if (boBY > SH + 6) {
        boLives--; beep(160, 220);
        if (boLives <= 0) { boState = 2; boDead = now; prefs.putInt("bbest", boBest); dirtyAll(); }
        else boBall();
        dirty(0, 0, SW, 28); return;
      }
    }
  }
  dirty((int)min(obx, boBX) - 8, (int)min(oby, boBY) - 8, (int)fabs(boBX - obx) + 17, (int)fabs(boBY - oby) + 17);
  if ((int)opx != (int)boX) dirty((int)min(opx, boX) - 34, BO_PADY - 2, (int)fabs(boX - opx) + 70, BO_PADH + 4);
}
void breakoutDraw() {
  spr.fillSprite(BG);
  ring(2, 2, SW - 4, SH - 4, 8, 1, ACD);
  chevron(14, 14, -1, 5, DIMC);
  char b[20]; snprintf(b, sizeof(b), "SCORE %04d", boScore); txt(b, 28, 14, ML_DATUM, FG, &FreeMonoBold9pt7b);
  snprintf(b, sizeof(b), "LV %d", boLevel);                    txt(b, 170, 14, MC_DATUM, ACL, &FreeMonoBold9pt7b);
  for (int i = 0; i < boLives; i++) fC(304 - i * 14, 14, 4, AC);
  for (int r = 0; r < BO_ROWS; r++) for (int c = 0; c < BO_COLS; c++) if (boBrick[r][c]) {
    int bx = BO_X0 + c * BO_PX, by = BO_Y0 + r * BO_PY; uint16_t col = PALS[BO_PAL[r]].c;
    fRR(bx, by, BO_W, BO_H, 3, col); fR(bx + 3, by + 1, BO_W - 6, 2, mix565(col, FG, 110));
  }
  fRR((int)boX - (int)boPW / 2, BO_PADY, (int)boPW, BO_PADH, 4, AC); fR((int)boX - (int)boPW / 2 + 5, BO_PADY + 1, (int)boPW - 10, 2, ACL);
  if (quality > 0) fC((int)boBX, (int)boBY, 7, ACD);
  fC((int)boBX, (int)boBY, 4, FG, quality > 0 ? ACD : BG);
  if (boState == 0) txt("swipe to move  -  tap to launch", 160, 186, MC_DATUM, DIMC, &FreeMono9pt7b);
  if (boState == 2) { char l[28]; snprintf(l, sizeof(l), "Score %d  Best %d", boScore, boBest); overlayPanel("GAME OVER", l, "tap to retry"); }
}

// ============================================================ INVADERS ======
#define IV_C 8
#define IV_R 4
#define IV_PX 27
#define IV_PY 22
#define IV_PLY 214
#define IV_SY 174
bool ivAlive[IV_R][IV_C], ivShield[4][40];
int ivLeft, ivLives, ivScore, ivLevel, ivBest, ivY, ivDir = 1, ivFrame, ivLastTx;
float ivX, plX = 160; uint8_t ivState = 0;
uint32_t ivStepT, ivInv, ivDead, ivFireT, ivEnemyT;
struct Bul { float x, y; bool on; } pB[3], eB[3];
const uint8_t IV_PAL[IV_R] = {5, 3, 2, 1};

void ivShieldsInit() {
  for (int b = 0; b < 4; b++) for (int i = 0; i < 40; i++) {
    int r = i / 8, c = i % 8; ivShield[b][i] = !(r >= 3 && (c == 3 || c == 4));
  }
}
void ivWave() {
  for (int r = 0; r < IV_R; r++) for (int c = 0; c < IV_C; c++) ivAlive[r][c] = true;
  ivLeft = IV_R * IV_C; ivX = 20; ivY = 40 + min(ivLevel - 1, 4) * 6; ivDir = 1; ivFrame = 0;
  for (int i = 0; i < 3; i++) pB[i].on = eB[i].on = false;
  ivStepT = ivFireT = ivEnemyT = millis(); ivShieldsInit(); dirtyAll();
}
void invadersStart() {
  ivLevel = 1; ivScore = 0; ivLives = diff == 0 ? 4 : diff == 1 ? 3 : 2; plX = SW / 2; ivState = 0; ivInv = 0;
  partsClear(); ivWave();
}
int ivInterval() { return (int)((ivLeft * 14 + 40) * (diff == 0 ? 1.3f : diff == 1 ? 1.0f : 0.8f)) / (1 + (ivLevel > 3)); }
bool ivShieldHit(float x, float y) {
  for (int b = 0; b < 4; b++) {
    int x0 = 34 + b * 76;
    if (x < x0 || x >= x0 + 32 || y < IV_SY || y >= IV_SY + 20) continue;
    int c = (int)(x - x0) / 4, r = (int)(y - IV_SY) / 4, i = r * 8 + c;
    if (!ivShield[b][i]) continue;
    ivShield[b][i] = false;
    int n = c + (random(2) ? 1 : -1); if (n >= 0 && n < 8 && random(3)) ivShield[b][r * 8 + n] = false;
    dirty(x0 - 2, IV_SY - 2, 36, 24); return true;
  }
  return false;
}
void ivBulBox(const Bul& b, float oy) { dirty((int)b.x - 4, (int)min(oy, b.y) - 6, 9, (int)fabs(b.y - oy) + 14); }
void invadersUpdate(float dt) {
  uint32_t now = millis();
  float opx = plX;
  if (T.down) { if (T.just) ivLastTx = T.x; else { plX += (T.x - ivLastTx) * 1.7f; ivLastTx = T.x; } }
  if (kHeld & K_LT) plX -= 220 * dt;
  if (kHeld & K_RT) plX += 220 * dt;
  plX = constrain(plX, 20, SW - 20);
  if (ivState == 0) { if ((T.rel) || (kPress & K_OK)) ivState = 1, ivStepT = ivFireT = ivEnemyT = now, dirtyAll(); }
  else if (ivState == 2) { if (now - ivDead > 600 && (T.just || (kPress & K_OK))) invadersStart(); }
  else {
    // auto fire
    int fireInt = diff == 0 ? 380 : diff == 1 ? 450 : 520;
    if (((now - ivFireT > (uint32_t)fireInt) || ((kPress & K_OK) && now - ivFireT > 160))) for (int i = 0; i < 3; i++) if (!pB[i].on) {
      pB[i] = {plX, (float)IV_PLY - 8, true}; ivFireT = now; beep(900, 12); break;
    }
    // player bullets
    for (int i = 0; i < 3; i++) if (pB[i].on) {
      float oy = pB[i].y; pB[i].y -= 270 * dt;
      bool kill = pB[i].y < 30;
      if (!kill && ivShieldHit(pB[i].x, pB[i].y)) kill = true;
      if (!kill) {
        int c = (int)((pB[i].x - ivX) / IV_PX), r = (int)((pB[i].y - ivY) / IV_PY);
        if (pB[i].x >= ivX && pB[i].y >= ivY && c >= 0 && c < IV_C && r >= 0 && r < IV_R && ivAlive[r][c]
            && pB[i].x - (ivX + c * IV_PX) < 20 && pB[i].y - (ivY + r * IV_PY) < 16) {
          ivAlive[r][c] = false; ivLeft--; kill = true; ivScore += (IV_R - r) * 10; if (ivScore > ivBest) ivBest = ivScore;
          int ax = (int)ivX + c * IV_PX, ay = ivY + r * IV_PY;
          dirty(ax - 2, ay - 2, 24, 20); dirty(0, 0, SW, 28);
          burst(ax + 10, ay + 8, PALS[IV_PAL[r]].c, 12); beep(250, 40);
        }
      }
      ivBulBox(pB[i], oy); if (kill) { pB[i].on = false; dirty((int)pB[i].x - 4, (int)pB[i].y - 8, 9, 20); }
    }
    // formation step
    if (now - ivStepT >= (uint32_t)ivInterval()) {
      ivStepT = now;
      int minC = IV_C, maxC = -1, maxR = -1;
      for (int r = 0; r < IV_R; r++) for (int c = 0; c < IV_C; c++) if (ivAlive[r][c]) { minC = min(minC, c); maxC = max(maxC, c); maxR = max(maxR, r); }
      float left = ivX + minC * IV_PX, right = ivX + maxC * IV_PX + 20;
      float ox = ivX; int oy = ivY;
      if ((ivDir > 0 && right + 5 > SW - 8) || (ivDir < 0 && left - 5 < 8)) { ivY += 10; ivDir = -ivDir; } else ivX += 5 * ivDir;
      ivFrame ^= 1;
      int dx0 = (int)min(ox, ivX) - 2, dx1 = (int)max(ox, ivX) + IV_C * IV_PX;
      dirty(dx0, oy - 2, dx1 - dx0, ivY - oy + IV_R * IV_PY + 4);
      if (ivY + maxR * IV_PY + 16 >= IV_SY + 18 && maxR >= 0) { ivState = 2; ivDead = now; beep(120, 400); prefs.putInt("ibest", ivBest); dirtyAll(); return; }
    }
    // enemy fire
    int eInt = (int)(random(700, 1400) * (diff == 0 ? 1.4f : diff == 1 ? 1.0f : 0.7f));
    if (now - ivEnemyT > (uint32_t)eInt) {
      ivEnemyT = now;
      int col = random(IV_C), row = -1;
      for (int r = IV_R - 1; r >= 0; r--) if (ivAlive[r][col]) { row = r; break; }
      if (row >= 0) for (int i = 0; i < 3; i++) if (!eB[i].on) { eB[i] = {ivX + col * IV_PX + 10, (float)ivY + row * IV_PY + 16, true}; break; }
    }
    for (int i = 0; i < 3; i++) if (eB[i].on) {
      float oy = eB[i].y; eB[i].y += (120 + ivLevel * 8) * dt;
      bool kill = eB[i].y > SH - 6;
      if (!kill && ivShieldHit(eB[i].x, eB[i].y)) kill = true;
      if (!kill && now > ivInv && fabs(eB[i].x - plX) < 14 && eB[i].y > IV_PLY && eB[i].y < IV_PLY + 9) {
        kill = true; ivLives--; ivInv = now + 1500; burst(plX, IV_PLY, RED, 14); beep(140, 300); dirty(0, 0, SW, 28);
        if (ivLives <= 0) { ivState = 2; ivDead = now; prefs.putInt("ibest", ivBest); dirtyAll(); return; }
      }
      ivBulBox(eB[i], oy); if (kill) { eB[i].on = false; dirty((int)eB[i].x - 4, (int)eB[i].y - 8, 9, 20); }
    }
    if (ivLeft == 0) { ivLevel++; beep(1300, 150); ivWave(); }
  }
  if ((int)opx != (int)plX || now < ivInv + 20) dirty((int)min(opx, plX) - 18, IV_PLY - 10, (int)fabs(plX - opx) + 38, 20);
}
void invadersDraw() {
  spr.fillSprite(BG);
  chevron(14, 14, -1, 5, DIMC);
  char b[20]; snprintf(b, sizeof(b), "SCORE %04d", ivScore); txt(b, 28, 14, ML_DATUM, FG, &FreeMonoBold9pt7b);
  snprintf(b, sizeof(b), "LV %d", ivLevel);                    txt(b, 170, 14, MC_DATUM, ACL, &FreeMonoBold9pt7b);
  for (int i = 0; i < ivLives; i++) fRR(292 - i * 18, 9, 14, 8, 2, AC);
  hl(8, 27, 304, ACD); hl(8, SH - 6, 304, ACD);
  for (int r = 0; r < IV_R; r++) for (int c = 0; c < IV_C; c++) if (ivAlive[r][c]) {
    int ax = (int)ivX + c * IV_PX, ay = ivY + r * IV_PY;
    if (vis(ax, ay, 20, 16)) drawAlien(ax, ay, 2, ivFrame, PALS[IV_PAL[r]].c);
  }
  for (int bk = 0; bk < 4; bk++) {
    int x0 = 34 + bk * 76; if (!vis(x0, IV_SY, 32, 20)) continue;
    for (int i = 0; i < 40; i++) if (ivShield[bk][i]) fR(x0 + (i % 8) * 4, IV_SY + (i / 8) * 4, 4, 4, GRN);
  }
  for (int i = 0; i < 3; i++) {
    if (pB[i].on) fR((int)pB[i].x - 1, (int)pB[i].y - 5, 3, 9, ACL);
    if (eB[i].on) { fR((int)eB[i].x - 1, (int)eB[i].y - 4, 3, 8, RED); fR((int)eB[i].x - 2, (int)eB[i].y - 1 + (((int)eB[i].y >> 2) & 1), 5, 2, RED); }
  }
  if (millis() >= ivInv || ((millis() / 90) & 1)) {
    fRR((int)plX - 13, IV_PLY, 26, 8, 3, AC); fRR((int)plX - 7, IV_PLY - 4, 14, 6, 2, AC); fR((int)plX - 1, IV_PLY - 9, 3, 6, ACL);
  }
  if (ivState == 0) overlayPanel("INVADERS", "Swipe left/right to move", "auto-fire  -  tap to start");
  if (ivState == 2) { char l[28]; snprintf(l, sizeof(l), "Score %d  Best %d", ivScore, ivBest); overlayPanel("GAME OVER", l, "tap to retry"); }
}
