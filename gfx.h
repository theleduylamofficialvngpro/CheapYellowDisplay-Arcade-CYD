// ============================================================================
//  gfx.h  -  drawing layer: accent theme, dirty-rect renderer, icons
//  Every screen is a pure function of state (drawScene), rendered into a small
//  16-bit sprite chunk and pushed to the TFT.  The same function feeds the web
//  "Remote Desktop", so the browser sees exactly what the CYD shows.
// ============================================================================
#pragma once
#include <Arduino.h>
#include <TFT_eSPI.h>

#define SW 320
#define SH 240
#define C565(r,g,b) ((uint16_t)((((r)&0xF8)<<8)|(((g)&0xFC)<<3)|((b)>>3)))

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite spr = TFT_eSprite(&tft);
int gOX = 0, gOY = 0;                       // origin of the sprite chunk on screen

uint16_t BG   = 0x0000;                      // theme colours (set by setTheme)
uint16_t FG   = 0xFFFF;
uint16_t DIMC = C565(96, 92, 112);
uint16_t PANEL= C565(16, 12, 28);
int quality = 2;                             // 0 low (no anti-alias) 1 medium 2 high (+effects)
int diff = 1;                                // 0 easy 1 normal 2 hard
const uint16_t RED  = C565(255, 64, 80);
const uint16_t GRN  = C565(48, 224, 96);
uint16_t AC, ACD, ACL, ACP;                 // accent, dim, light, panel-tint

struct Pal { const char* name; uint16_t c; };
const Pal PALS[] = {
  {"Purple", C565(138, 43, 226)}, {"Cyan",   C565(0, 200, 255)},
  {"Green",  C565(40, 220, 90)},  {"Orange", C565(255, 140, 0)},
  {"Pink",   C565(255, 60, 160)}, {"Red",    C565(240, 50, 50)},
  {"Blue",   C565(60, 120, 255)}, {"Yellow", C565(250, 210, 0)}
};
const int NPAL = sizeof(PALS) / sizeof(PALS[0]);

uint16_t mix565(uint16_t a, uint16_t b, int t) {   // t 0..255 : a -> b
  int r1 = (a >> 11) & 31, g1 = (a >> 5) & 63, b1 = a & 31;
  int r2 = (b >> 11) & 31, g2 = (b >> 5) & 63, b2 = b & 31;
  r1 += (r2 - r1) * t / 255; g1 += (g2 - g1) * t / 255; b1 += (b2 - b1) * t / 255;
  return (r1 << 11) | (g1 << 5) | b1;
}
void setTheme(bool light) {
  if (light) { BG = C565(244, 242, 250); FG = C565(24, 20, 36); DIMC = C565(120, 114, 140); PANEL = C565(228, 224, 240); }
  else       { BG = 0x0000; FG = 0xFFFF; DIMC = C565(96, 92, 112); PANEL = C565(16, 12, 28); }
}
void setAccent(int i) {
  AC  = PALS[i % NPAL].c;
  ACD = mix565(AC, BG, 150);
  ACL = mix565(AC, FG, 110);
  ACP = mix565(AC, BG, 215);
}
String accentHex() {
  uint16_t c = AC; char b[10];
  snprintf(b, sizeof(b), "#%02x%02x%02x", ((c >> 11) & 31) * 255 / 31, ((c >> 5) & 63) * 255 / 63, (c & 31) * 255 / 31);
  return String(b);
}

// ---- clipped, origin-aware primitives --------------------------------------
inline bool vis(int x, int y, int w, int h) {
  return !(x + w <= gOX || y + h <= gOY || x >= gOX + spr.width() || y >= gOY + spr.height());
}
inline void fR(int x, int y, int w, int h, uint16_t c) { if (vis(x, y, w, h)) spr.fillRect(x - gOX, y - gOY, w, h, c); }
inline void fRR(int x, int y, int w, int h, int r, uint16_t c, uint16_t bg = BG) {
  if (!vis(x, y, w, h)) return;
  if (quality == 0) spr.fillRoundRect(x - gOX, y - gOY, w, h, r, c);
  else spr.fillSmoothRoundRect(x - gOX, y - gOY, w, h, r, c, bg);
}
inline void ring(int x, int y, int w, int h, int r, int t, uint16_t c, uint16_t inner = BG) {
  if (!vis(x, y, w, h)) return;
  if (quality == 0) {
    spr.fillRoundRect(x - gOX, y - gOY, w, h, r, c);
    spr.fillRoundRect(x + t - gOX, y + t - gOY, w - 2 * t, h - 2 * t, max(1, r - t), inner);
    return;
  }
  spr.fillSmoothRoundRect(x - gOX, y - gOY, w, h, r, c, BG);
  spr.fillSmoothRoundRect(x + t - gOX, y + t - gOY, w - 2 * t, h - 2 * t, max(1, r - t), inner, c);
}
inline void fC(int x, int y, int r, uint16_t c, uint16_t bg = BG) {
  if (!vis(x - r, y - r, 2 * r + 1, 2 * r + 1)) return;
  if (quality == 0) spr.fillCircle(x - gOX, y - gOY, r, c);
  else spr.fillSmoothCircle(x - gOX, y - gOY, r, c, bg);
}
inline void tri(int x0, int y0, int x1, int y1, int x2, int y2, uint16_t c) {
  spr.fillTriangle(x0 - gOX, y0 - gOY, x1 - gOX, y1 - gOY, x2 - gOX, y2 - gOY, c);
}
inline void wline(float x0, float y0, float x1, float y1, float w, uint16_t c, uint16_t bg = BG) {
  if (quality == 0) {
    spr.drawLine(x0 - gOX, y0 - gOY, x1 - gOX, y1 - gOY, c);
    if (w > 1.5f) { spr.drawLine(x0 - gOX + 1, y0 - gOY, x1 - gOX + 1, y1 - gOY, c); spr.drawLine(x0 - gOX, y0 - gOY + 1, x1 - gOX, y1 - gOY + 1, c); }
    return;
  }
  spr.drawWideLine(x0 - gOX, y0 - gOY, x1 - gOX, y1 - gOY, w, c, bg);
}
inline void hl(int x, int y, int w, uint16_t c) { if (vis(x, y, w, 1)) spr.drawFastHLine(x - gOX, y - gOY, w, c); }

void txt(const char* s, int x, int y, uint8_t datum, uint16_t c, const GFXfont* f) {
  spr.setFreeFont(f); spr.setTextDatum(datum); spr.setTextColor(c);
  spr.drawString(s, x - gOX, y - gOY);
}
void txtSp(const char* s, int cx, int cy, int sp, uint16_t c, const GFXfont* f) {  // letter-spaced, centred
  spr.setFreeFont(f); spr.setTextDatum(ML_DATUM); spr.setTextColor(c);
  int n = strlen(s), tw = 0; char b[2] = {0, 0};
  for (int i = 0; i < n; i++) { b[0] = s[i]; tw += spr.textWidth(b); }
  tw += sp * (n - 1);
  int x = cx - tw / 2;
  for (int i = 0; i < n; i++) { b[0] = s[i]; spr.drawString(b, x - gOX, cy - gOY); x += spr.textWidth(b) + sp; }
}
void chevron(int x, int y, int dir, int sz, uint16_t c) {       // dir -1 = '<'  +1 = '>'
  wline(x - dir * sz / 2, y - sz, x + dir * sz / 2, y, 3.2, c);
  wline(x + dir * sz / 2, y, x - dir * sz / 2, y + sz, 3.2, c);
}

// ---- scene hook + dirty-rect renderer --------------------------------------
void drawScene();                                   // defined in the main sketch
struct Rc { int16_t x, y, w, h; };
Rc dl[24]; int dn = 0; bool dAll = true;
void dirtyAll() { dAll = true; }
void dirty(int x, int y, int w, int h) {
  if (dAll) return;
  if (x < 0) { w += x; x = 0; }  if (y < 0) { h += y; y = 0; }
  if (x + w > SW) w = SW - x;    if (y + h > SH) h = SH - y;
  if (w <= 0 || h <= 0) return;
  if (dn >= 24) { dAll = true; return; }
  dl[dn++] = {(int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h};
}
bool sprBegin(int w, int h) {
  spr.deleteSprite(); spr.setColorDepth(16);
  return spr.createSprite(w, h) != nullptr;
}
void renderRect(int x, int y, int w, int h) {
  int rows = max(1, 19200 / w);
  for (int yy = y; yy < y + h; yy += rows) {
    int hh = min(rows, y + h - yy);
    if (!sprBegin(w, hh)) return;
    gOX = x; gOY = yy;
    drawScene();
    spr.pushSprite(x, yy);
  }
}
void flushDirty() {
  if (dAll) renderRect(0, 0, SW, SH);
  else for (int i = 0; i < dn; i++) renderRect(dl[i].x, dl[i].y, dl[i].w, dl[i].h);
  dn = 0; dAll = false;
}

// ---- particles (only at quality 2) ------------------------------------------
struct Part { float x, y, vx, vy; uint8_t life, max; uint16_t c; bool on; } PT[28];
void burst(float x, float y, uint16_t c, int n) {
  if (quality < 2) return;
  for (int i = 0; i < 28 && n > 0; i++) if (!PT[i].on) {
    float a = random(0, 628) / 100.0f, s = random(30, 130);
    PT[i] = {x, y, cosf(a) * s, sinf(a) * s - 20, 22, 22, c, true}; n--;
  }
}
void partsUpdate(float dt) {
  int x0 = 999, y0 = 999, x1 = -999, y1 = -999; bool any = false;
  for (int i = 0; i < 28; i++) if (PT[i].on) {
    x0 = min(x0, (int)PT[i].x); y0 = min(y0, (int)PT[i].y); x1 = max(x1, (int)PT[i].x); y1 = max(y1, (int)PT[i].y);
    PT[i].x += PT[i].vx * dt; PT[i].y += PT[i].vy * dt; PT[i].vy += 220 * dt;
    if (--PT[i].life == 0) PT[i].on = false;
    x0 = min(x0, (int)PT[i].x); y0 = min(y0, (int)PT[i].y); x1 = max(x1, (int)PT[i].x); y1 = max(y1, (int)PT[i].y); any = true;
  }
  if (any) dirty(x0 - 3, y0 - 3, x1 - x0 + 8, y1 - y0 + 8);
}
void partsDraw() {
  for (int i = 0; i < 28; i++) if (PT[i].on) fR((int)PT[i].x, (int)PT[i].y, 2, 2, mix565(PT[i].c, BG, 255 - PT[i].life * 255 / PT[i].max));
}
void partsClear() { for (int i = 0; i < 28; i++) PT[i].on = false; }

// ---- icons (drawn at 1:1, ~110 px tall) -------------------------------------
void iGear(int cx, int cy, uint16_t c) {
  fC(cx, cy, 40, c);
  for (int k = 0; k < 8; k++) {
    float a = k * PI / 4 + PI / 8, ca = cos(a), sa = sin(a), px = -sa, py = ca;
    float x1 = cx + ca * 34 + px * 13, y1 = cy + sa * 34 + py * 13;
    float x2 = cx + ca * 34 - px * 13, y2 = cy + sa * 34 - py * 13;
    float x3 = cx + ca * 56 - px * 9,  y3 = cy + sa * 56 - py * 9;
    float x4 = cx + ca * 56 + px * 9,  y4 = cy + sa * 56 + py * 9;
    tri(x1, y1, x2, y2, x3, y3, c); tri(x1, y1, x3, y3, x4, y4, c);
  }
  fC(cx, cy, 19, BG);
}
void iSnake(int cx, int cy, uint16_t c) {
  const int N = 14;
  for (int i = 0; i < N; i++) {
    float t = i / (float)(N - 1);
    int x = cx - 50 + (int)(t * 92);
    int y = cy + 22 - (int)(t * 30) + (int)(sin(t * 6.0f) * 20);
    fC(x, y, 6 + (int)(t * 7), mix565(c, BG, (int)((1 - t) * 110)));
  }
  int hx = cx + 42, hy = cy - 8;
  fC(hx, hy, 17, c);
  fC(hx + 6, hy - 6, 4, FG); fC(hx + 6, hy + 6, 4, FG);
  fC(hx + 8, hy - 6, 2, BG); fC(hx + 8, hy + 6, 2, BG);
  wline(hx + 16, hy, hx + 28, hy, 2, RED);
  wline(hx + 28, hy, hx + 33, hy - 4, 2, RED); wline(hx + 28, hy, hx + 33, hy + 4, 2, RED);
  fC(cx - 44, cy - 34, 10, RED); fC(cx - 47, cy - 37, 3, mix565(RED, FG, 150));
  wline(cx - 44, cy - 44, cx - 38, cy - 52, 3, GRN);
}
void iPong(int cx, int cy, uint16_t c) {
  for (int i = 0; i < 8; i++) fR(cx - 1, cy - 54 + i * 14, 3, 8, mix565(c, BG, 140));
  fRR(cx - 56, cy - 34, 14, 58, 6, c);
  fRR(cx + 42, cy - 22, 14, 58, 6, FG);
  for (int i = 1; i <= 3; i++) fC(cx - 6 - i * 12, cy + 4 - i * 4 + 12, 7 - i, mix565(c, BG, 80 + i * 40));
  fC(cx + 8, cy - 8 + 12, 10, FG); fC(cx + 8, cy - 8 + 12, 6, c);
}
void iRemote(int cx, int cy, uint16_t c) {
  ring(cx - 54, cy - 46, 108, 74, 10, 6, c);
  fR(cx - 4, cy + 28, 8, 12, c); fRR(cx - 26, cy + 38, 52, 8, 4, c);
  fR(cx - 40, cy - 32, 34, 5, ACD); fR(cx - 40, cy - 22, 52, 5, ACD); fR(cx - 40, cy - 12, 26, 5, ACD);
  tri(cx + 6, cy - 30, cx + 6, cy + 4, cx + 30, cy - 8, FG);
  tri(cx + 15, cy - 8, cx + 24, cy - 8, cx + 24, cy + 14, FG);
  fC(cx + 40, cy - 38, 4, GRN);
}
void iPad(int cx, int cy, uint16_t c) {            // boot-screen gamepad
  fRR(cx - 40, cy - 20, 80, 42, 18, c);
  fR(cx - 28, cy - 3, 18, 6, BG); fR(cx - 22, cy - 9, 6, 18, BG);
  fC(cx + 18, cy - 8, 5, BG); fC(cx + 28, cy + 2, 5, BG);
}
void iFlappy(int cx, int cy, uint16_t c) {
  uint16_t d = mix565(c, BG, 90);
  fRR(cx + 28, cy - 58, 30, 46, 4, d); fRR(cx + 24, cy - 24, 38, 14, 4, c);
  fRR(cx + 28, cy + 24, 30, 36, 4, d);  fRR(cx + 24, cy + 14, 38, 14, 4, c);
  fC(cx - 14, cy + 2, 28, c);
  fC(cx - 26, cy + 8, 12, d); fC(cx - 26, cy + 8, 8, mix565(c, FG, 90), d);
  fC(cx - 2, cy - 10, 9, FG, c); fC(cx + 1, cy - 10, 4, BG, FG);
  tri(cx + 10, cy + 2, cx + 28, cy + 8, cx + 10, cy + 16, C565(255, 150, 0));
}
void iBreakout(int cx, int cy, uint16_t c) {
  const int cols[4] = {5, 3, 7, 2};
  for (int r = 0; r < 4; r++) for (int k = 0; k < 5; k++)
    fRR(cx - 56 + k * 23, cy - 52 + r * 15, 21, 12, 3, r == 3 && k == 2 ? BG : mix565(PALS[cols[r]].c, BG, c == AC ? 0 : 120));
  fC(cx + 18, cy + 22, 7, FG);
  for (int i = 1; i <= 3; i++) fC(cx + 18 - i * 6, cy + 22 + i * 7, 6 - i, mix565(c, BG, 70 + i * 50));
  fRR(cx - 30, cy + 46, 60, 11, 5, c);
}
const uint16_t ALIEN[2][8] = {
  {0x0FC, 0x1FE, 0x37B, 0x3FF, 0x0FC, 0x186, 0x303, 0x000},
  {0x0FC, 0x1FE, 0x37B, 0x3FF, 0x0FC, 0x0CC, 0x186, 0x000}};
void drawAlien(int x, int y, int sc, int frame, uint16_t c) {
  for (int r = 0; r < 8; r++) {
    uint16_t m = ALIEN[frame][r];
    for (int k = 0; k < 10; k++) if (m & (1 << (9 - k))) {
      // eye holes of the face (row 2, cols 3 and 6) are cut out
      fR(x + k * sc, y + r * sc, sc, sc, c);
    }
  }
}
void iInvaders(int cx, int cy, uint16_t c) {
  drawAlien(cx - 45, cy - 40, 9, 0, c);
  fRR(cx - 6, cy + 34, 12, 8, 2, FG); fR(cx - 2, cy + 6, 4, 20, ACL);
}
void drawIcon(int id, int cx, int cy, uint16_t c) {
  if (id == 5) { iBreakout(cx, cy, c); return; }
  if (id == 6) { iInvaders(cx, cy, c); return; }
  if (id == 0) iSnake(cx, cy, c); else if (id == 1) iPong(cx, cy, c);
  else if (id == 2) iRemote(cx, cy, c); else if (id == 4) iFlappy(cx, cy, c); else iGear(cx, cy, c);
}
