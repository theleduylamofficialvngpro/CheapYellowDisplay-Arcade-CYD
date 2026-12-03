// ============================================================================
//  games.h - Snake + Ping Pong.  Each game: start(), update(dt), draw()
//  update() marks only the screen areas that changed (dirty rects).
// ============================================================================
#pragma once
#include "hw.h"

void overlayPanel(const char* title, const char* l1, const char* l2) {
  fRR(52, 84, 216, 78, 12, AC);
  fRR(54, 86, 212, 74, 10, PANEL, AC);
  txt(title, 160, 106, MC_DATUM, ACL, &FreeMonoBold18pt7b);
  if (l1) txt(l1, 160, 134, MC_DATUM, FG, &FreeMonoBold9pt7b);
  if (l2) txt(l2, 160, 150, MC_DATUM, DIMC, &FreeMono9pt7b);
}

// ============================================================ SNAKE =========
#define SN_CS 12
#define SN_C  26
#define SN_R  17
#define SN_X0 4
#define SN_Y0 30
int8_t snx[SN_C * SN_R + 2], sny[SN_C * SN_R + 2];
int snLen, snDir, snQ[2], snQn, apX, apY, snScore, snBest;
uint8_t snState = 0;                 // 0 ready, 1 play, 2 over
uint32_t snLast, snDead, snPulse;
int snDelay;
int snBase() { return diff == 0 ? 175 : diff == 1 ? 150 : 120; }
const int DX[4] = {0, 1, 0, -1}, DY[4] = {-1, 0, 1, 0};

void snCellDirty(int cx, int cy) { dirty(SN_X0 + cx * SN_CS - 2, SN_Y0 + cy * SN_CS - 2, SN_CS + 4, SN_CS + 4); }
void snPlaceApple() {
  for (int tries = 0; tries < 400; tries++) {
    int x = random(SN_C), y = random(SN_R); bool ok = true;
    for (int i = 0; i < snLen; i++) if (snx[i] == x && sny[i] == y) { ok = false; break; }
    if (ok) { apX = x; apY = y; return; }
  }
}
void snakeStart() {
  snLen = 4; snDir = 1; snQn = 0; snScore = 0; snDelay = snBase(); snState = 0;
  for (int i = 0; i < snLen; i++) { snx[i] = SN_C / 2 - i; sny[i] = SN_R / 2; }
  snPlaceApple(); snLast = millis(); dirtyAll();
}
void snTurn(int d) {
  if (snState == 0) { snState = 1; snLast = millis(); dirtyAll(); }
  if (snState != 1) return;
  int last = snQn ? snQ[snQn - 1] : snDir;
  if (d == last || d == (last + 2) % 4) return;
  if (snQn < 2) snQ[snQn++] = d;
}
void snStep() {
  if (snQn) { snDir = snQ[0]; snQ[0] = snQ[1]; snQn--; }
  int nx = snx[0] + DX[snDir], ny = sny[0] + DY[snDir];
  bool eat = (nx == apX && ny == apY);
  bool hit = nx < 0 || ny < 0 || nx >= SN_C || ny >= SN_R;
  if (!hit) for (int i = 0; i < snLen - (eat ? 0 : 1); i++) if (snx[i] == nx && sny[i] == ny) { hit = true; break; }
  if (hit) {
    snState = 2; snDead = millis(); beep(140, 280);
    if (snScore > snBest) { snBest = snScore; prefs.putInt("sbest", snBest); }
    dirtyAll(); return;
  }
  int tx = snx[snLen - 1], ty = sny[snLen - 1];
  if (eat) snLen++;
  memmove(&snx[1], &snx[0], (snLen - 1)); memmove(&sny[1], &sny[0], (snLen - 1));
  snx[0] = nx; sny[0] = ny;
  snCellDirty(nx, ny); snCellDirty(snx[1], sny[1]);
  snCellDirty(tx, ty); snCellDirty(snx[snLen - 1], sny[snLen - 1]); snCellDirty(snx[snLen - 2], sny[snLen - 2]);
  if (eat) {
    snScore++; snCellDirty(apX, apY); snPlaceApple(); snCellDirty(apX, apY);
    snDelay = max(58, snBase() - snScore * 3); beep(880, 45);
    burst(SN_X0 + apX * SN_CS + 6, SN_Y0 + apY * SN_CS + 6, RED, 8); dirty(0, 0, SW, 28);
  }
}
void snakeUpdate() {
  uint32_t now = millis();
  if (kPress & K_UP) snTurn(0); if (kPress & K_RT) snTurn(1);
  if (kPress & K_DN) snTurn(2); if (kPress & K_LT) snTurn(3);
  if (T.down && !T.just) {                           // swipe
    int dx = T.x - T.sx, dy = T.y - T.sy;
    if (abs(dx) > 16 || abs(dy) > 16) {
      if (abs(dx) > abs(dy)) snTurn(dx > 0 ? 1 : 3); else snTurn(dy > 0 ? 2 : 0);
      T.sx = T.x; T.sy = T.y;
    }
  }
  if (snState == 0 && (T.just || (kPress & K_OK))) snTurn(snDir);
  if (snState == 2 && now - snDead > 600 && (T.just || (kPress & K_OK))) snakeStart();
  if (snState == 1 && now - snLast >= (uint32_t)snDelay) { snLast += snDelay; if (now - snLast > 300) snLast = now; snStep(); }
  if (now - snPulse > 250) { snPulse = now; snCellDirty(apX, apY); }
}
void snakeDraw() {
  spr.fillSprite(BG);
  // HUD
  chevron(14, 14, -1, 6, DIMC);
  char b[24]; snprintf(b, sizeof(b), "SCORE %03d", snScore);
  txt(b, 30, 14, ML_DATUM, FG, &FreeMonoBold9pt7b);
  snprintf(b, sizeof(b), "BEST %03d", snBest);
  txt(b, 312, 14, MR_DATUM, ACL, &FreeMonoBold9pt7b);
  // board
  ring(SN_X0 - 3, SN_Y0 - 3, SN_C * SN_CS + 6, SN_R * SN_CS + 6, 6, 2, AC);
  uint16_t ca = PANEL, cb = mix565(PANEL, BG, 140);
  for (int y = 0; y < SN_R; y++) for (int x = 0; x < SN_C; x++)
    fR(SN_X0 + x * SN_CS, SN_Y0 + y * SN_CS, SN_CS, SN_CS, ((x + y) & 1) ? ca : cb);
  // apple
  int ax = SN_X0 + apX * SN_CS + SN_CS / 2, ay = SN_Y0 + apY * SN_CS + SN_CS / 2 + 1;
  int ar = 5 + ((millis() / 250) & 1);
  fC(ax, ay, ar, RED, ((apX + apY) & 1) ? ca : cb); fC(ax - 2, ay - 2, 1, mix565(RED, FG, 170), RED);
  wline(ax, ay - ar, ax + 2, ay - ar - 3, 2, GRN);
  // snake
  for (int i = snLen - 1; i >= 0; i--) {
    int px = SN_X0 + snx[i] * SN_CS, py = SN_Y0 + sny[i] * SN_CS;
    int in = (i == snLen - 1 && snLen > 4) ? 3 : 1;
    uint16_t c = (i == 0) ? ACL : (((snx[i] + sny[i]) & 1) ? AC : mix565(AC, BG, 40));
    fRR(px + in, py + in, SN_CS - 2 * in, SN_CS - 2 * in, 4, c, ((snx[i] + sny[i]) & 1) ? ca : cb);
    if (i == 0) {
      int e1x, e1y, e2x, e2y;
      switch (snDir) {
        case 0:  e1x = 3; e1y = 4; e2x = 8; e2y = 4; break;
        case 1:  e1x = 8; e1y = 3; e2x = 8; e2y = 8; break;
        case 2:  e1x = 3; e1y = 8; e2x = 8; e2y = 8; break;
        default: e1x = 3; e1y = 3; e2x = 3; e2y = 8; break;
      }
      fC(px + e1x, py + e1y, 2, FG, c); fC(px + e2x, py + e2y, 2, FG, c);
      fR(px + e1x, py + e1y, 1, 1, BG); fR(px + e2x, py + e2y, 1, 1, BG);
    }
  }
  if (snState == 0) overlayPanel("SNAKE", "Swipe or D-Pad to start", "eat the apples");
  if (snState == 2) { snprintf(b, sizeof(b), "Score %d   Best %d", snScore, snBest); overlayPanel("GAME OVER", b, "tap to retry"); }
}

// ============================================================ PING PONG =====
#define PW 8
#define PH 46
#define PXP 16
#define PXA (SW - 16 - PW)
#define PTOP 7
#define PBOT (SH - 7)
#define PWIN 7
float pbx, pby, pvx, pvy, pyP = 120, pyA = 120;
int pSP, pSA; uint8_t pState = 0;    // 0 serve delay, 1 play, 2 over
uint32_t pT0, pDead; int pServeDir = 1;

void pongServe() {
  pbx = SW / 2; pby = SH / 2; pvx = 0; pvy = 0; pState = 0; pT0 = millis(); dirtyAll();
}
void pongStart() { pSP = pSA = 0; pyP = pyA = SH / 2; pServeDir = random(2) ? 1 : -1; pongServe(); }
void pongUpdate(float dt) {
  uint32_t now = millis();
  float oyP = pyP, oyA = pyA, ox = pbx, oy = pby;
  // player paddle: finger anywhere, or keys
  if (T.down && !(T.sx < 44 && T.sy < 30)) { float d = T.y - pyP, m = 700 * dt; pyP += constrain(d, -m, m); }
  if (kHeld & K_UP) pyP -= 300 * dt;
  if (kHeld & K_DN) pyP += 300 * dt;
  pyP = constrain(pyP, PTOP + PH / 2 + 1, PBOT - PH / 2 - 1);
  // CPU paddle
  float aim = (pvx > 0 && pbx > 110) ? pby : SH / 2;
  float d = aim - pyA, sp = (150 + min(pSP, 6) * 6) * (diff == 0 ? 0.8f : diff == 1 ? 1.0f : 1.25f);
  if (fabs(d) > 5) pyA += constrain(d, -sp * dt, sp * dt);
  pyA = constrain(pyA, PTOP + PH / 2 + 1, PBOT - PH / 2 - 1);

  if (pState == 0 && now - pT0 > 900) {
    pState = 1; float a = (random(-40, 41)) * PI / 180.0f;
    pvx = pServeDir * 190 * cos(a); pvy = 190 * sin(a);
  }
  if (pState == 2 && now - pDead > 600 && (T.just || (kPress & K_OK))) pongStart();
  if (pState == 1) {
    pbx += pvx * dt; pby += pvy * dt;
    if (pby < PTOP + 5) { pby = PTOP + 5; pvy = fabs(pvy); beep(300, 15); }
    if (pby > PBOT - 5) { pby = PBOT - 5; pvy = -fabs(pvy); beep(300, 15); }
    float spd = sqrt(pvx * pvx + pvy * pvy);
    if (pvx < 0 && pbx - 5 <= PXP + PW && pbx > PXP - 2 && fabs(pby - pyP) <= PH / 2 + 5) {
      float o = constrain((pby - pyP) / (PH / 2.0f), -1, 1), a = o * 55 * PI / 180.0f;
      spd = min(spd * 1.07f, 430.0f); pvx = spd * cos(a); pvy = spd * sin(a); pbx = PXP + PW + 5; beep(660, 25); burst(pbx, pby, AC, 6);
    }
    if (pvx > 0 && pbx + 5 >= PXA && pbx < PXA + PW + 2 && fabs(pby - pyA) <= PH / 2 + 5) {
      float o = constrain((pby - pyA) / (PH / 2.0f), -1, 1), a = o * 55 * PI / 180.0f;
      spd = min(spd * 1.07f, 430.0f); pvx = -spd * cos(a); pvy = spd * sin(a); pbx = PXA - 5; beep(520, 25); burst(pbx, pby, FG, 6);
    }
    bool sc = false;
    if (pbx < -8)      { pSA++; pServeDir = 1;  sc = true; }
    if (pbx > SW + 8)  { pSP++; pServeDir = -1; sc = true; }
    if (sc) {
      if (pSP >= PWIN || pSA >= PWIN) { pState = 2; pDead = now; beep(pSP > pSA ? 1100 : 160, 300); dirtyAll(); }
      else { beep(220, 120); pongServe(); }
      return;
    }
  }
  // dirty regions: ball swept box + both paddles
  int bx0 = (int)min(ox, pbx) - 12, by0 = (int)min(oy, pby) - 12;
  dirty(bx0, by0, (int)fabs(pbx - ox) + 25, (int)fabs(pby - oy) + 25);
  if ((int)oyP != (int)pyP) dirty(PXP - 3, (int)min(oyP, pyP) - PH / 2 - 3, PW + 6, (int)fabs(pyP - oyP) + PH + 6);
  if ((int)oyA != (int)pyA) dirty(PXA - 3, (int)min(oyA, pyA) - PH / 2 - 3, PW + 6, (int)fabs(pyA - oyA) + PH + 6);
}
void pongDraw() {
  spr.fillSprite(BG);
  ring(2, 2, SW - 4, SH - 4, 8, 2, ACD);
  for (int y = 12; y < SH - 14; y += 16) fR(158, y, 3, 9, ACD);
  char b[8];
  snprintf(b, sizeof(b), "%d", pSP); txt(b, 120, 40, MC_DATUM, AC, &FreeMonoBold24pt7b);
  snprintf(b, sizeof(b), "%d", pSA); txt(b, 200, 40, MC_DATUM, DIMC, &FreeMonoBold24pt7b);
  chevron(14, 14, -1, 5, ACD);
  fRR(PXP, (int)pyP - PH / 2, PW, PH, 4, AC);   fR(PXP + 5, (int)pyP - PH / 2 + 4, 1, PH - 8, ACL);
  fRR(PXA, (int)pyA - PH / 2, PW, PH, 4, FG);
  if (quality > 0) fC((int)pbx, (int)pby, 9, ACD);
  fC((int)pbx, (int)pby, 5, FG, quality > 0 ? ACD : BG);
  if (pState == 0 && pSP + pSA == 0) txt("drag to move", 160, 214, MC_DATUM, DIMC, &FreeMono9pt7b);
  if (pState == 2) {
    char l[24]; snprintf(l, sizeof(l), "%d  -  %d", pSP, pSA);
    overlayPanel(pSP > pSA ? "YOU WIN!" : "CPU WINS", l, "tap to play again");
  }
}

// ============================================================ FLAPPY BIRD ===
#define FB_X     80
#define FB_GND   216
#define FB_PW    38
int fbGap = 76;
#define FB_GAP   fbGap
#define FB_N     4
#define FB_SPACE 150
float fbY, fbV, fbPX[FB_N]; int fbGapY[FB_N]; bool fbPass[FB_N];
int fbScore, fbBest; uint8_t fbState = 0;     // 0 ready, 1 play, 2 over
float fbScroll; uint32_t fbDead;

void fbPipeReset(int i, float x) { fbPX[i] = x; fbGapY[i] = random(52, FB_GND - 52 - FB_GAP + 1); fbPass[i] = false; }
void flappyStart() {
  fbGap = diff == 0 ? 90 : diff == 1 ? 76 : 64; partsClear();
  fbY = 110; fbV = 0; fbScore = 0; fbState = 0; fbScroll = 0;
  for (int i = 0; i < FB_N; i++) fbPipeReset(i, SW + 60 + i * FB_SPACE);
  dirtyAll();
}
void fbFlap() {
  if (fbState == 0) { fbState = 1; dirtyAll(); }
  if (fbState == 1) { fbV = -285; beep(700, 18); }
}
void flappyUpdate(float dt) {
  uint32_t now = millis();
  float oy = fbY;
  if ((T.just && !inBack()) || (kPress & (K_OK | K_UP))) {
    if (fbState == 2) { if (now - fbDead > 600) flappyStart(); }
    else fbFlap();
  }
  float speed = 95 + min(fbScore, 20) * 2.5f;
  if (fbState == 0) fbY = 110 + sin(now / 220.0f) * 7;
  if (fbState != 2) fbScroll += speed * dt;
  if (fbState == 1) {
    fbV += 900 * dt; fbY += fbV * dt;
    for (int i = 0; i < FB_N; i++) {
      fbPX[i] -= speed * dt;
      if (fbPX[i] < -FB_PW - 8) {
        float mx = 0; for (int j = 0; j < FB_N; j++) mx = max(mx, fbPX[j]);
        fbPipeReset(i, mx + FB_SPACE);
      }
      if (!fbPass[i] && fbPX[i] + FB_PW < FB_X - 8) { fbPass[i] = true; fbScore++; beep(1000, 40); dirty(90, 4, 140, 52); }
      bool inX = FB_X + 7 > fbPX[i] && FB_X - 7 < fbPX[i] + FB_PW;
      if (inX && (fbY - 7 < fbGapY[i] || fbY + 7 > fbGapY[i] + FB_GAP)) { fbState = 2; }
    }
    if (fbY + 8 >= FB_GND) { fbY = FB_GND - 8; fbState = 2; }
    if (fbY < 8) { fbY = 8; if (fbV < 0) fbV = 0; }
    if (fbState == 2) {
      fbDead = now; beep(150, 300);
      if (fbScore > fbBest) { fbBest = fbScore; prefs.putInt("fbest", fbBest); }
      dirtyAll(); return;
    }
  }
  // dirty: bird sweep, moving pipes, ground strip
  dirty(FB_X - 22, (int)min(oy, fbY) - 18, 44, (int)fabs(fbY - oy) + 38);
  if (fbState == 1) for (int i = 0; i < FB_N; i++)
    if (fbPX[i] < SW && fbPX[i] + FB_PW + 14 > 0) dirty((int)fbPX[i] - 8, 0, FB_PW + 22, FB_GND);
  if (fbState != 2) dirty(0, FB_GND, SW, SH - FB_GND);
}
void flappyDraw() {
  spr.fillSprite(BG);
  if (quality > 0) for (int i = 0; i < 24; i++) {     // fixed starfield
    int sx = (i * 97 + 13) % SW, sy = (i * 53 + 7) % (FB_GND - 20);
    fR(sx, sy, 2, 2, (i & 1) ? ACD : DIMC);
  }
  // pipes
  uint16_t pd = mix565(AC, BG, 100);
  for (int i = 0; i < FB_N; i++) {
    int px = (int)fbPX[i]; if (px > SW || px + FB_PW < -8) continue;
    int gy = fbGapY[i];
    fRR(px + 3, 0, FB_PW - 6, gy - 10, 3, pd);  fR(px + 8, 0, 4, gy - 10, AC);
    fRR(px, gy - 16, FB_PW, 16, 4, AC);          fR(px + 5, gy - 14, 4, 12, ACL);
    int by = gy + FB_GAP;
    fRR(px + 3, by + 10, FB_PW - 6, FB_GND - by - 10, 3, pd); fR(px + 8, by + 10, 4, FB_GND - by - 10, AC);
    fRR(px, by, FB_PW, 16, 4, AC);               fR(px + 5, by + 2, 4, 12, ACL);
  }
  // ground
  fR(0, FB_GND, SW, SH - FB_GND, PANEL); fR(0, FB_GND, SW, 3, AC);
  int off = (int)fbScroll % 24;
  for (int x = -24; x < SW + 24; x += 24) tri(x - off, SH, x - off + 12, FB_GND + 5, x - off + 24, SH, ACD);
  // bird
  int by2 = (int)fbY; float tilt = constrain(fbV / 400.0f, -0.6f, 1.0f);
  int ty = (int)(tilt * 6);
  fC(FB_X, by2, 11, ACD); fC(FB_X, by2, 9, ACL, ACD);
  fC(FB_X - 4, by2 + 3, 5, AC, ACL);
  fC(FB_X + 4, by2 - 3, 4, FG, ACL); fC(FB_X + 5, by2 - 3, 2, BG, FG);
  tri(FB_X + 8, by2 - 1 + ty / 2, FB_X + 16, by2 + 2 + ty, FB_X + 8, by2 + 4 + ty / 2, C565(255, 150, 0));
  // HUD
  chevron(14, 14, -1, 5, DIMC);
  char b[8]; snprintf(b, sizeof(b), "%d", fbScore);
  if (fbState != 0) txt(b, 160, 32, MC_DATUM, FG, &FreeMonoBold24pt7b);
  if (fbState == 0) { txt("TAP TO FLAP", 160, 76, MC_DATUM, FG, &FreeMonoBold12pt7b); txt("avoid the pipes", 160, 98, MC_DATUM, DIMC, &FreeMono9pt7b); }
  if (fbState == 2) { char l[28]; snprintf(l, sizeof(l), "Score %d   Best %d", fbScore, fbBest); overlayPanel("GAME OVER", l, "tap to retry"); }
}
