// ============================================================================
//  settings.h - settings table, Config pages, Wi-Fi scan, on-screen keyboard
// ============================================================================
#pragma once
#include "screens.h"
#include <ESPmDNS.h>

int scrTimeoutIdx = 0, streamQ = 0, fpsCapIdx = 1, accV = 0;
bool lightTheme = false, showFps = false, screenOff = false;
uint32_t lastAct = 0;
String webType;                                   // characters typed on the web page
const int TO_SEC[4] = {0, 30, 60, 300};
const char* TO_NAME[4] = {"Off", "30 sec", "1 min", "5 min"};

void bootTick(int pct, const char* msg) {
  bootPct = pct; bootMsg = msg; Scr o = scr; scr = S_BOOT; dirtyAll(); flushDirty(); scr = o; dirtyAll();
}

// ---- one table drives both the device UI and the web UI ----------------------
struct SetDef { const char* k; void* p; bool isBool; int lo, hi; void (*ap)(); };
void apAcc() { setAccent(accV); }
void apBr()  { setBright(brightLvl); }
void apInv() { tft.invertDisplay(invertOn); }
void apLt()  { setTheme(lightTheme); setAccent(accV); }
void apVol() { bool o = soundOn; if (o) beep(1000, 90); }
void apTz()  { configTime(tzHours * 3600, 0, "pool.ntp.org", "time.google.com"); }
const SetDef SETS[] = {
  {"acc", &accV, false, 0, NPAL - 1, apAcc},   {"br", &brightLvl, false, 1, 10, apBr},
  {"inv", &invertOn, true, 0, 1, apInv},        {"lt", &lightTheme, true, 0, 1, apLt},
  {"snd", &soundOn, true, 0, 1, nullptr},   {"vol", &volLvl, false, 1, 10, apVol},       {"clk", &menuClick, true, 0, 1, nullptr},
  {"sto", &scrTimeoutIdx, false, 0, 3, nullptr},{"gq", &quality, false, 0, 2, nullptr},
  {"sq", &streamQ, false, 0, 1, nullptr},       {"fps", &fpsCapIdx, false, 0, 2, nullptr},
  {"df", &diff, false, 0, 2, nullptr},          {"sfps", &showFps, true, 0, 1, nullptr},
  {"h24", &use24, true, 0, 1, nullptr},         {"tz", &tzHours, false, -12, 14, apTz},
  {"ssec", &showSec, true, 0, 1, nullptr},
};
const int NSET = sizeof(SETS) / sizeof(SETS[0]);
const SetDef* sfind(const char* k) { for (int i = 0; i < NSET; i++) if (!strcmp(SETS[i].k, k)) return &SETS[i]; return nullptr; }
int sget(const char* k) { const SetDef* d = sfind(k); if (!d) return 0; return d->isBool ? *(bool*)d->p : *(int*)d->p; }
void sset(const char* k, int v) {
  const SetDef* d = sfind(k); if (!d) return;
  v = constrain(v, d->lo, d->hi);
  if (d->isBool) { *(bool*)d->p = v; prefs.putBool(k, v); } else { *(int*)d->p = v; prefs.putInt(k, v); }
  if (d->ap) d->ap();
  dirtyAll();
}
void scyc(const char* k, int dir) {               // cycle (wrap) or step (clamp) a value
  const SetDef* d = sfind(k); if (!d) return;
  int v = sget(k) + (dir < 0 ? -1 : 1);
  if (strcmp(k, "br") && strcmp(k, "tz") && strcmp(k, "vol")) { if (v > d->hi) v = d->lo; if (v < d->lo) v = d->hi; }
  sset(k, v);
}
void loadSettings() {
  for (int i = 0; i < NSET; i++) {
    const SetDef& d = SETS[i];
    if (d.isBool) *(bool*)d.p = prefs.getBool(d.k, !strcmp(d.k, "inv") ? INV_DEFAULT : (!strcmp(d.k, "lt") || !strcmp(d.k, "sfps")) ? false : true);
    else {
      int def = !strcmp(d.k, "br") ? 8 : !strcmp(d.k, "vol") ? 3 : !strcmp(d.k, "gq") ? 2 : !strcmp(d.k, "fps") ? 1 : !strcmp(d.k, "df") ? 1 : !strcmp(d.k, "tz") ? 7 : 0;
      *(int*)d.p = constrain(prefs.getInt(d.k, def), d.lo, d.hi);
    }
  }
  setTheme(lightTheme); setAccent(accV);
  apPassS = prefs.getString("appass", "cyd12345");
  snBest = prefs.getInt("sbest", 0); fbBest = prefs.getInt("fbest", 0); boBest = prefs.getInt("bbest", 0); ivBest = prefs.getInt("ibest", 0);
}

// ---------------------------------------------------------------- wifi -----
String pendingSsid;
bool wifiTryConnect(const String& ss, const String& pw) {
  bootTick(8, "Connecting...");
  WiFi.disconnect(); WiFi.mode(WIFI_AP_STA); WiFi.begin(ss.c_str(), pw.c_str());
  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 12000) { bootTick(10 + (millis() - t0) / 140, "Connecting..."); delay(80); }
  if (WiFi.status() == WL_CONNECTED) {
    prefs.putString("ssid", ss); prefs.putString("pass", pw);
    apMode = false; WiFi.softAPdisconnect(true); WiFi.mode(WIFI_STA);
    apTz(); MDNS.begin("cyd-arcade"); toast("Connected!", 2200); return true;
  }
  WiFi.disconnect(); toast("Could not connect", 2500); return false;
}

// ------------------------------------------------------------ keyboard -----
struct Key { int16_t x, y, w, h; char c; uint8_t code; };      // code: 0 char 1 shift 2 del 3 sym 4 space 5 ok
Key kbK[48]; int kbN = 0, kbMode = 0, kbMin = 1, kbPress = -1; uint32_t kbHoldT = 0, kbRep = 0;
String kbText, kbTitle, kbOk = "OK"; bool kbMask = true; void (*kbCb)(const String&) = nullptr; Scr kbRet = S_CONFIG;
const char* KB_ROWS[3][4] = {{"1234567890", "qwertyuiop", "asdfghjkl", "zxcvbnm"},
                             {"1234567890", "QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"},
                             {"1234567890", "!@#$%^&*()", "-_=+;:'/\\", ".,?[]{}"}};
void kbLayout() {
  kbN = 0; const int y0 = 66, P = 34, H = 30;
  auto add = [&](int x, int y, int w, char c, uint8_t code) { kbK[kbN++] = {(int16_t)x, (int16_t)y, (int16_t)w, (int16_t)H, c, code}; };
  for (int r = 0; r < 3; r++) {
    const char* s = KB_ROWS[kbMode][r]; int n = strlen(s), off = (r == 2) ? 16 : 0;
    for (int i = 0; i < n; i++) add(5 + off + (int)(i * 31.5f), y0 + r * P, 29, s[i], 0);
  }
  add(5, y0 + 3 * P, 44, 0, 1);
  const char* s = KB_ROWS[kbMode][3];
  for (int i = 0; i < (int)strlen(s); i++) add(54 + (int)(i * 31.5f), y0 + 3 * P, 29, s[i], 0);
  add(277, y0 + 3 * P, 38, 0, 2);
  add(5, y0 + 4 * P, 52, 0, 3); add(61, y0 + 4 * P, 166, ' ', 4); add(231, y0 + 4 * P, 84, 0, 5);
}
void kbOpen(const char* title, const String& init, bool mask, int minLen, const char* okLabel, void (*cb)(const String&), Scr ret) {
  kbTitle = title; kbText = init; kbMask = mask; kbMin = minLen; kbOk = okLabel; kbCb = cb; kbRet = ret; kbMode = 0; kbPress = -1;
  go(S_KEYB);
}
void drawKeyb() {
  spr.fillSprite(BG); kbLayout();
  chevron(14, 14, -1, 5, DIMC);
  String t = kbTitle; if (t.length() > 26) t = t.substring(0, 25) + "~";
  txt(t.c_str(), 28, 14, ML_DATUM, FG, &FreeMonoBold9pt7b);
  fRR(5, 32, 310, 28, 8, AC); fRR(7, 34, 306, 24, 6, PANEL, AC);
  int n = kbText.length(), start = max(0, n - 19), x = 14;
  if (n == 0) txt("type here", 14, 46, ML_DATUM, DIMC, &FreeMono9pt7b);
  for (int i = start; i < n; i++) {
    if (kbMask) fC(x + 6, 46, 4, FG); else { char b[2] = {kbText[i], 0}; txt(b, x, 46, ML_DATUM, FG, &FreeMonoBold12pt7b); }
    x += 14;
  }
  if ((millis() / 500) & 1) fR(x + 1, 38, 2, 16, AC);
  uint16_t ec = kbMask ? DIMC : AC;                                  // eye = show/hide
  spr.drawEllipse(298 - gOX, 46 - gOY, 8, 5, ec); fC(298, 46, 3, ec); if (kbMask) wline(290, 53, 306, 39, 2, ec);
  for (int i = 0; i < kbN; i++) {
    const Key& k = kbK[i]; bool pr = (i == kbPress); bool ok = k.code == 5;
    uint16_t bgc = pr ? AC : ok ? (kbText.length() >= (unsigned)kbMin ? mix565(AC, BG, 60) : ACD) : (k.code == 0 || k.code == 4) ? mix565(AC, BG, 225) : mix565(AC, BG, 190);
    fRR(k.x, k.y, k.w, k.h, 7, bgc);
    char b[2] = {k.c, 0}; uint16_t tc = (pr || ok) ? C565(255, 255, 255) : FG;
    if (k.code == 0) txt(b, k.x + k.w / 2, k.y + k.h / 2, MC_DATUM, tc, &FreeMonoBold12pt7b);
    else if (k.code == 1) txt(kbMode == 1 ? "AA" : "Aa", k.x + k.w / 2, k.y + 15, MC_DATUM, tc, &FreeMonoBold9pt7b);
    else if (k.code == 2) txt("DEL", k.x + k.w / 2, k.y + 15, MC_DATUM, tc, &FreeMonoBold9pt7b);
    else if (k.code == 3) txt(kbMode == 2 ? "abc" : "?123", k.x + k.w / 2, k.y + 15, MC_DATUM, tc, &FreeMonoBold9pt7b);
    else if (k.code == 4) txt("space", k.x + k.w / 2, k.y + 15, MC_DATUM, DIMC, &FreeMono9pt7b);
    else txt(kbOk.c_str(), k.x + k.w / 2, k.y + 15, MC_DATUM, tc, &FreeMonoBold9pt7b);
  }
}
void kbKey(int i) {
  const Key& k = kbK[i];
  if (k.code == 0 && kbText.length() < 63) { kbText += k.c; if (kbMode == 1) { kbMode = 0; dirtyAll(); } }
  else if (k.code == 1) { kbMode = kbMode == 1 ? 0 : 1; dirtyAll(); }
  else if (k.code == 2 && kbText.length()) kbText.remove(kbText.length() - 1);
  else if (k.code == 3) { kbMode = kbMode == 2 ? 0 : 2; dirtyAll(); }
  else if (k.code == 4 && kbText.length() < 63) kbText += ' ';
  else if (k.code == 5) { if (kbText.length() >= (unsigned)kbMin) { if (kbCb) kbCb(kbText); } else toast("Too short", 1200); return; }
  if (menuClick) beep(1500, 8);
  dirty(0, 28, SW, 36);
}
void keybUpdate() {
  if ((kPress & K_BK) || inBack()) { go(kbRet); return; }
  if (webType.length()) {
    for (unsigned i = 0; i < webType.length(); i++) {
      char c = webType[i];
      if (c == '\b') { if (kbText.length()) kbText.remove(kbText.length() - 1); }
      else if (c == '\n') { if (kbText.length() >= (unsigned)kbMin && kbCb) { kbCb(kbText); webType = ""; return; } }
      else if (c >= 32 && kbText.length() < 63) kbText += c;
    }
    webType = ""; dirty(0, 28, SW, 36);
  }
  uint32_t now = millis();
  if (T.just) {
    if (T.y >= 30 && T.y <= 62 && T.x > 276) { kbMask = !kbMask; dirty(0, 28, SW, 36); return; }
    kbPress = -1;
    for (int i = 0; i < kbN; i++) if (T.x >= kbK[i].x - 1 && T.x <= kbK[i].x + kbK[i].w + 1 && T.y >= kbK[i].y - 2 && T.y <= kbK[i].y + kbK[i].h + 2) { kbPress = i; break; }
    if (kbPress >= 0) { kbHoldT = now; kbRep = now; dirty(kbK[kbPress].x - 1, kbK[kbPress].y - 1, kbK[kbPress].w + 2, kbK[kbPress].h + 2); kbKey(kbPress); }
  } else if (T.down && kbPress >= 0 && kbK[kbPress].code == 2 && now - kbHoldT > 450 && now - kbRep > 70) { kbRep = now; kbKey(kbPress); }
  if (T.rel && kbPress >= 0) { int p = kbPress; kbPress = -1; if (p < kbN) dirty(kbK[p].x - 1, kbK[p].y - 1, kbK[p].w + 2, kbK[p].h + 2); }
  static uint32_t caret = 0; if (now - caret > 500) { caret = now; dirty(5, 32, 310, 28); }
}

// ------------------------------------------------------- wifi scan screen --
String wsSsid[16]; int wsRssi[16], wsN = -1, wsSel = 0, wsTop = 0; bool wsSec[16];
void wifiScanStart() { WiFi.scanDelete(); WiFi.scanNetworks(true); wsN = -1; wsSel = 0; wsTop = 0; dirtyAll(); }
void wifiScanPoll() {
  if (wsN != -1) return;
  int n = WiFi.scanComplete();
  if (n == -1) return;
  int m = 0;
  for (int i = 0; i < n && m < 16; i++) if (WiFi.SSID(i).length()) { wsSsid[m] = WiFi.SSID(i); wsRssi[m] = WiFi.RSSI(i); wsSec[m] = WiFi.encryptionType(i) != WIFI_AUTH_OPEN; m++; }
  for (int i = 0; i < m; i++) for (int j = i + 1; j < m; j++) if (wsRssi[j] > wsRssi[i]) { std::swap(wsSsid[i], wsSsid[j]); std::swap(wsRssi[i], wsRssi[j]); std::swap(wsSec[i], wsSec[j]); }
  WiFi.scanDelete(); wsN = m; dirtyAll();
}
void wifiPassDone(const String& pw) { bool ok = wifiTryConnect(pendingSsid, pw); go(ok ? S_CONFIG : S_WIFI); }
void wifiPick(int i) {
  pendingSsid = wsSsid[i];
  if (!wsSec[i]) { bool ok = wifiTryConnect(pendingSsid, ""); go(ok ? S_CONFIG : S_WIFI); }
  else kbOpen(("Password: " + pendingSsid).c_str(), "", true, 8, "Join", wifiPassDone, S_WIFI);
}
void drawWifiList() {
  spr.fillSprite(BG); ring(2, 2, SW - 4, SH - 4, 8, 1, AC);
  statusTitle = "Networks"; drawStatus();
  if (wsN == -1) {
    int d = (millis() / 250) % 4; char b[16] = "Scanning"; for (int i = 0; i < d; i++) strcat(b, ".");
    txt(b, 160, 110, MC_DATUM, ACL, &FreeMonoBold12pt7b);
  } else if (wsN == 0) txt("No networks found", 160, 110, MC_DATUM, DIMC, &FreeMonoBold9pt7b);
  for (int r = 0; r < 5; r++) {
    int i = wsTop + r; if (i >= wsN) break; int y = 32 + r * 33; bool s = (i == wsSel), cur = (!apMode && WiFi.SSID() == wsSsid[i]);
    fRR(12, y, 290, 29, 8, s ? AC : ACD); fRR(14, y + 2, 286, 25, 6, s ? ACP : PANEL, s ? AC : ACD);
    String n = wsSsid[i]; if (n.length() > 17) n = n.substring(0, 16) + "~";
    txt(n.c_str(), 24, y + 14, ML_DATUM, FG, &FreeMonoBold9pt7b);
    if (cur) fC(226, y + 14, 4, GRN);
    if (wsSec[i]) { fRR(238, y + 13, 10, 8, 2, DIMC); wline(240, y + 13, 240, y + 9, 1.5, DIMC); wline(246, y + 13, 246, y + 9, 1.5, DIMC); wline(240, y + 9, 246, y + 9, 1.5, DIMC); }
    int lit = wsRssi[i] > -55 ? 4 : wsRssi[i] > -65 ? 3 : wsRssi[i] > -75 ? 2 : 1;
    for (int k = 0; k < 4; k++) fR(262 + k * 8, y + 21 - (k + 1) * 4, 5, (k + 1) * 4, k < lit ? AC : ACD);
  }
  if (wsN > 5) { int bh = 165 * 5 / wsN, by = 32 + (165 - bh) * wsTop / max(1, wsN - 5); fRR(306, by, 4, bh, 2, ACD); }
  fRR(12, 202, 142, 30, 10, ACD); fRR(14, 204, 138, 26, 8, PANEL, ACD); txt("Rescan", 83, 217, MC_DATUM, FG, &FreeMonoBold9pt7b);
  fRR(166, 202, 142, 30, 10, ACD); fRR(168, 204, 138, 26, 8, PANEL, ACD); txt("Back", 237, 217, MC_DATUM, FG, &FreeMonoBold9pt7b);
}
void wifiListUpdate() {
  wifiScanPoll();
  if (wsN == -1) { static uint32_t a = 0; if (millis() - a > 250) { a = millis(); dirty(60, 90, 200, 40); } }
  if ((kPress & K_BK)) { go(S_CONFIG); return; }
  if (wsN > 0) {
    if (kPress & K_DN) { wsSel = min(wsN - 1, wsSel + 1); if (wsSel >= wsTop + 5) wsTop = wsSel - 4; dirtyAll(); }
    if (kPress & K_UP) { wsSel = max(0, wsSel - 1); if (wsSel < wsTop) wsTop = wsSel; dirtyAll(); }
    if (kPress & K_OK) { wifiPick(wsSel); return; }
  }
  if (T.rel) {
    int dx = T.x - T.sx, dy = T.y - T.sy;
    if (abs(dy) > 28 && abs(dy) > abs(dx) && wsN > 5) { wsTop = constrain(wsTop + (dy < 0 ? 2 : -2), 0, wsN - 5); dirtyAll(); }
    else if (abs(dx) < 14 && abs(dy) < 14) {
      if (T.sy >= 200) { if (T.sx < 160) wifiScanStart(); else go(S_CONFIG); return; }
      int r = (T.sy - 32) / 33, i = wsTop + r;
      if (T.sy >= 32 && r < 5 && i < wsN) { wsSel = i; wifiPick(i); }
    }
  }
}

// -------------------------------------------------------------- config -----
enum { PG_MAIN, PG_DISP, PG_SND, PG_WIFI, PG_GAME, PG_TIME, PG_SYS };
enum { RK_TEXT, RK_TOGGLE, RK_BAR, RK_GO, RK_SWATCH, RK_DANGER, RK_INFO };
int cfgPage = PG_MAIN, cfgSel = 0, confirmId = -1;
const int CFG_Y = 32, CFG_P = 29;
const char* PG_TITLE[] = {"Settings", "Display", "Sound", "Wi-Fi", "Games", "Time", "System"};
const int PG_ROWS[] = {7, 6, 5, 5, 7, 4, 5};
struct RowV { const char* label; char val[28]; uint8_t kind; bool on; int bar; };

void rowInfo(int p, int i, RowV& r) {
  r.val[0] = 0; r.on = false; r.bar = 0; r.kind = RK_GO;
  const char* QN[] = {"Low", "Medium", "High"}; const char* FN[] = {"30", "60", "Max"}; const char* DN[] = {"Easy", "Normal", "Hard"};
  switch (p) {
    case PG_MAIN: { const char* L[] = {"Display", "Sound", "Wi-Fi", "Games", "Time", "System", "Back"}; r.label = L[i]; break; }
    case PG_DISP:
      switch (i) {
        case 0: r.label = "Accent"; r.kind = RK_SWATCH; strcpy(r.val, PALS[accV].name); break;
        case 1: r.label = "Theme"; r.kind = RK_TEXT; strcpy(r.val, lightTheme ? "Light" : "Dark"); break;
        case 2: r.label = "Brightness"; r.kind = RK_TEXT; r.on = true; r.bar = brightLvl; break;
        case 3: r.label = "Invert color"; r.kind = RK_TOGGLE; r.on = invertOn; break;
        case 4: r.label = "Screen timeout"; r.kind = RK_TEXT; strcpy(r.val, TO_NAME[scrTimeoutIdx]); break;
        default: r.label = "Back"; }
      break;
    case PG_SND:
      switch (i) {
        case 0: r.label = "Sound"; r.kind = RK_TOGGLE; r.on = soundOn; break;
        case 1: r.label = "Volume"; r.kind = RK_TEXT; r.on = true; r.bar = volLvl; break;
        case 2: r.label = "Menu clicks"; r.kind = RK_TOGGLE; r.on = menuClick; break;
        case 3: r.label = "Test beep"; break;
        default: r.label = "Back"; }
      break;
    case PG_WIFI:
      switch (i) {
        case 0: r.label = "Network"; r.kind = RK_INFO; snprintf(r.val, 28, "%.14s", apMode ? "Hotspot" : WiFi.SSID().c_str()); break;
        case 1: r.label = "Scan & connect"; break;
        case 2: r.label = "Hotspot password"; break;
        case 3: r.label = "Forget network"; r.kind = RK_DANGER; break;
        default: r.label = "Back"; }
      break;
    case PG_GAME:
      switch (i) {
        case 0: r.label = "Video quality"; r.kind = RK_TEXT; strcpy(r.val, QN[quality]); break;
        case 1: r.label = "Stream quality"; r.kind = RK_TEXT; strcpy(r.val, streamQ ? "Half" : "Full"); break;
        case 2: r.label = "FPS cap"; r.kind = RK_TEXT; strcpy(r.val, FN[fpsCapIdx]); break;
        case 3: r.label = "Difficulty"; r.kind = RK_TEXT; strcpy(r.val, DN[diff]); break;
        case 4: r.label = "Show FPS"; r.kind = RK_TOGGLE; r.on = showFps; break;
        case 5: r.label = "Reset scores"; r.kind = RK_DANGER; break;
        default: r.label = "Back"; }
      break;
    case PG_TIME:
      switch (i) {
        case 0: r.label = "24-hour clock"; r.kind = RK_TOGGLE; r.on = use24; break;
        case 1: r.label = "UTC offset"; r.kind = RK_TEXT; snprintf(r.val, 28, "%+d", tzHours); break;
        case 2: r.label = "Show seconds"; r.kind = RK_TOGGLE; r.on = showSec; break;
        default: r.label = "Back"; }
      break;
    case PG_SYS:
      switch (i) {
        case 0: r.label = "Calibrate touch"; break;
        case 1: r.label = "Reboot"; break;
        case 2: r.label = "Factory reset"; r.kind = RK_DANGER; break;
        case 3: r.label = "Address"; r.kind = RK_INFO; strncpy(r.val, ipStr().c_str(), 27); r.val[27] = 0; break;
        default: r.label = "Back"; }
      break;
  }
}
void apPassDone(const String& p) { apPassS = p; prefs.putString("appass", p); toast("Saved - reboot to apply", 2400); go(S_CONFIG); }
bool danger(int p, int i) {
  int id = p * 16 + i;
  if (confirmId != id) { confirmId = id; toast("Tap again to confirm", 1600); dirtyAll(); return false; }
  confirmId = -1; return true;
}
void cfgAct(int p, int i, int dir) {
  if (i == PG_ROWS[p] - 1) {                       // Back row
    if (p == PG_MAIN) go(S_MENU); else { cfgPage = PG_MAIN; cfgSel = p - 1; confirmId = -1; dirtyAll(); }
    return;
  }
  int dd = dir < 0 ? -1 : 1;
  switch (p) {
    case PG_MAIN: cfgPage = i + 1; cfgSel = 0; confirmId = -1; dirtyAll(); break;
    case PG_DISP:
      if (i == 0) scyc("acc", dd); if (i == 1) sset("lt", !lightTheme); if (i == 2) scyc("br", dd);
      if (i == 3) sset("inv", !invertOn);        if (i == 4) scyc("sto", dd); break;
    case PG_SND:
      if (i == 0) { sset("snd", !soundOn); beep(1000, 40); } if (i == 1) scyc("vol", dd); if (i == 2) sset("clk", !menuClick); if (i == 3) { bool s = soundOn; soundOn = true; beep(1200, 120); soundOn = s; } break;
    case PG_WIFI:
      if (i == 1) { go(S_WIFI); return; }
      if (i == 2) { kbOpen("Hotspot password (8+)", apPassS, false, 8, "Save", apPassDone, S_CONFIG); return; }
      if (i == 3 && danger(p, i)) { prefs.remove("ssid"); prefs.remove("pass"); delay(200); ESP.restart(); } break;
    case PG_GAME:
      if (i == 0) scyc("gq", dd); if (i == 1) scyc("sq", dd); if (i == 2) scyc("fps", dd); if (i == 3) scyc("df", dd);
      if (i == 4) sset("sfps", !showFps);
      if (i == 5 && danger(p, i)) { snBest = fbBest = boBest = ivBest = 0; prefs.putInt("sbest", 0); prefs.putInt("fbest", 0); prefs.putInt("bbest", 0); prefs.putInt("ibest", 0); toast("Scores cleared"); } break;
    case PG_TIME:
      if (i == 0) sset("h24", !use24); if (i == 1) scyc("tz", dd); if (i == 2) sset("ssec", !showSec); break;
    case PG_SYS:
      if (i == 0) { go(S_CALIB); return; }
      if (i == 1) { delay(150); ESP.restart(); }
      if (i == 2 && danger(p, i)) { prefs.clear(); delay(200); ESP.restart(); } break;
  }
  dirtyAll();
}
void drawConfig() {
  spr.fillSprite(BG); ring(2, 2, SW - 4, SH - 4, 8, 1, AC);
  statusTitle = PG_TITLE[cfgPage]; drawStatus();
  for (int i = 0; i < PG_ROWS[cfgPage]; i++) {
    RowV r; rowInfo(cfgPage, i, r);
    int y = CFG_Y + i * CFG_P; bool s = (i == cfgSel); int rx = 296; uint16_t inner = s ? ACP : PANEL;
    fRR(12, y, 296, 26, 8, s ? AC : ACD); fRR(14, y + 2, 292, 22, 6, inner, s ? AC : ACD);
    txt(r.label, 24, y + 13, ML_DATUM, s ? FG : mix565(FG, BG, 60), &FreeMonoBold9pt7b);
    switch (r.kind) {
      case RK_GO: if (i != PG_ROWS[cfgPage] - 1) chevron(rx - 6, y + 13, 1, 6, AC); else chevron(rx - 6, y + 13, -1, 6, DIMC); break;
      case RK_TEXT:
        if (r.on) { int lv = r.bar; for (int k = 0; k < 10; k++) fRR(rx - 100 + k * 10, y + 6, 7, 14, 2, k < lv ? AC : ACD, inner); }
        else txt(r.val, rx, y + 13, MR_DATUM, ACL, &FreeMonoBold9pt7b);
        break;
      case RK_TOGGLE: fRR(rx - 44, y + 4, 44, 18, 9, r.on ? AC : ACD, inner); fC(r.on ? rx - 9 : rx - 35, y + 13, 6, C565(255, 255, 255), r.on ? AC : ACD); break;
      case RK_SWATCH: txt(r.val, rx - 26, y + 13, MR_DATUM, AC, &FreeMonoBold9pt7b); fC(rx - 10, y + 13, 7, AC, inner); break;
      case RK_DANGER: txt(confirmId == cfgPage * 16 + i ? "sure?" : "...", rx, y + 13, MR_DATUM, confirmId == cfgPage * 16 + i ? RED : DIMC, &FreeMonoBold9pt7b); break;
      case RK_INFO: txt(r.val, rx, y + 13, MR_DATUM, DIMC, &FreeMono9pt7b); break;
    }
  }
}
void configUpdate() {
  int n = PG_ROWS[cfgPage];
  if (kPress & K_UP) { cfgSel = (cfgSel + n - 1) % n; confirmId = -1; dirtyAll(); }
  if (kPress & K_DN) { cfgSel = (cfgSel + 1) % n; confirmId = -1; dirtyAll(); }
  if (kPress & K_LT) cfgAct(cfgPage, cfgSel, -1);
  if (kPress & K_RT) cfgAct(cfgPage, cfgSel, 1);
  if (kPress & K_OK) cfgAct(cfgPage, cfgSel, 1);
  if (kPress & K_BK) { cfgAct(cfgPage, n - 1, 0); return; }
  if (T.just && T.y >= CFG_Y) {
    int r = (T.y - CFG_Y) / CFG_P;
    if (r >= 0 && r < n) {
      if (cfgSel != r) confirmId = (confirmId == cfgPage * 16 + r) ? confirmId : -1;
      cfgSel = r; RowV rv; rowInfo(cfgPage, r, rv);
      bool half = (rv.kind == RK_TEXT || rv.kind == RK_SWATCH);
      cfgAct(cfgPage, r, (half && T.x < 170) ? -1 : 1);
    }
  }
}
