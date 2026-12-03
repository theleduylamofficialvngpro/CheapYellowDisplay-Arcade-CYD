// ============================================================================
//  CYD ARCADE  -  ESP32-2432S028 (Cheap Yellow Display)
//  Bruce / RetroArch-style carousel menu
//  Games: Snake · Ping Pong · Flappy Bird · Breakout · Invaders
//  Web  : D-Pad + live Remote Desktop + settings + typing, Wi-Fi setup
//  Settings: display / sound / Wi-Fi (on-screen keyboard) / games / time / system
//
//  Libraries: TFT_eSPI (use User_Setup.h from this folder), XPT2046_Touchscreen
//  Board    : ESP32 Dev Module (Arduino-ESP32 2.x or 3.x)
// ============================================================================
#include <WebServer.h>
#include "settings.h"
#include "web_ui.h"

WebServer server(80);

inline bool isGame(Scr s) { return s == S_SNAKE || s == S_PONG || s == S_FLAPPY || s == S_BREAKOUT || s == S_INVADERS; }

void drawScene() {
  statusTitle = nullptr;
  switch (scr) {
    case S_BOOT:     drawBoot(); break;
    case S_MENU:     drawMenu(); break;
    case S_SNAKE:    snakeDraw(); break;
    case S_PONG:     pongDraw(); break;
    case S_FLAPPY:   flappyDraw(); break;
    case S_BREAKOUT: breakoutDraw(); break;
    case S_INVADERS: invadersDraw(); break;
    case S_REMOTE:   drawRemote(); break;
    case S_CONFIG:   drawConfig(); break;
    case S_WIFI:     drawWifiList(); break;
    case S_KEYB:     drawKeyb(); break;
    case S_CALIB:    drawCalib(); break;
  }
  if (isGame(scr)) {
    partsDraw();
    if (showFps) { char b[12]; snprintf(b, sizeof(b), "%d fps", fpsShown); txt(b, 314, 231, MR_DATUM, DIMC, &FreeMono9pt7b); }
  }
  drawToast();
}
void go(Scr s) {
  Scr prev = scr; scr = s; dirtyAll(); partsClear(); confirmId = -1;
  switch (s) {
    case S_SNAKE: snakeStart(); break;
    case S_PONG: pongStart(); break;
    case S_FLAPPY: flappyStart(); break;
    case S_BREAKOUT: breakoutStart(); break;
    case S_INVADERS: invadersStart(); break;
    case S_CALIB: calStart(); break;
    case S_WIFI: wifiScanStart(); break;
    case S_CONFIG: if (prev == S_MENU) { cfgPage = PG_MAIN; cfgSel = 0; } break;
    default: break;
  }
}

// ---------------------------------------------------------------- web ------
const char* appName() {
  switch (scr) { case S_MENU: return "Menu"; case S_SNAKE: return "Snake"; case S_PONG: return "Ping Pong"; case S_FLAPPY: return "Flappy Bird";
    case S_BREAKOUT: return "Breakout"; case S_INVADERS: return "Invaders"; case S_REMOTE: return "Remote"; case S_CONFIG: return "Settings";
    case S_WIFI: return "Wi-Fi"; case S_KEYB: return "Keyboard"; case S_CALIB: return "Calibrate"; default: return "Boot"; }
}
String jesc(const String& s) { String o; for (unsigned i = 0; i < s.length(); i++) { char c = s[i]; if (c == '"' || c == '\\') o += '\\'; if (c >= 32) o += c; } return o; }

void hFrame() {                                      // RLE-compressed RGB565 snapshot (byte 0 = scale)
  lastWebMs = millis();
  WiFiClient c = server.client();
  c.print(F("HTTP/1.1 200 OK\r\nContent-Type: application/octet-stream\r\nCache-Control: no-store\r\nConnection: close\r\n\r\n"));
  const int sc = streamQ ? 2 : 1;
  uint8_t buf[1200]; int n = 0; uint16_t cur = 0; int run = 0;
  buf[n++] = sc;
  for (int y0 = 0; y0 < SH; y0 += 60) {
    if (!sprBegin(SW, 60)) break;
    gOX = 0; gOY = y0; drawScene();
    for (int y = 0; y < 60; y += sc) for (int x = 0; x < SW; x += sc) {
      uint16_t p = spr.readPixel(x, y);
      if (run && p == cur && run < 255) { run++; continue; }
      if (run) { buf[n++] = run; buf[n++] = cur & 255; buf[n++] = cur >> 8; if (n > 1190) { c.write(buf, n); n = 0; } }
      cur = p; run = 1;
    }
  }
  if (run) { buf[n++] = run; buf[n++] = cur & 255; buf[n++] = cur >> 8; }
  if (n) c.write(buf, n);
  c.flush(); c.stop();
  dirtyAll();
}
void ok200() { server.send(200, "text/plain", "ok"); }
void hKey() {
  lastWebMs = millis(); lastAct = millis();
  String k = server.arg("k"); bool d = server.arg("d") == "1"; uint8_t m = 0;
  if (k == "up") m = K_UP; else if (k == "down") m = K_DN; else if (k == "left") m = K_LT;
  else if (k == "right") m = K_RT; else if (k == "ok") m = K_OK; else if (k == "back") m = K_BK;
  if (d) { webHeld |= m; webLatch |= m; } else webHeld &= ~m;
  ok200();
}
void hTouch() {
  lastWebMs = millis();
  WT.x = constrain(server.arg("x").toInt(), 0, SW - 1); WT.y = constrain(server.arg("y").toInt(), 0, SH - 1);
  bool d = server.arg("d") == "1"; if (d) WT.latch = true; WT.down = d;
  ok200();
}
void hType() { lastWebMs = millis(); String s = server.arg("s"); if (webType.length() < 64) webType += s; ok200(); }
void hCfg() { lastWebMs = millis(); sset(server.arg("k").c_str(), server.arg("v").toInt()); ok200(); }
void hLaunch() {
  lastWebMs = millis(); int i = server.arg("i").toInt();
  if (i >= 0 && i < NAPP && scr != S_KEYB && scr != S_BOOT) { menuSel = i; go(APPS[i].s); }
  ok200();
}
void hState() {
  char tm[20]; timeStr(tm, sizeof(tm));
  String o = "{\"app\":\"" + String(appName()) + "\",\"ip\":\"" + ipStr() + "\",\"ssid\":\"" + jesc(apMode ? String(AP_SSID) : WiFi.SSID()) +
             "\",\"ap\":" + (apMode ? "true" : "false") + ",\"rssi\":" + String(WiFi.RSSI()) + ",\"heap\":" + String((unsigned)ESP.getFreeHeap()) +
             ",\"fps\":" + String(fpsShown) + ",\"accent\":\"" + accentHex() + "\",\"light\":" + (lightTheme ? "true" : "false") +
             ",\"time\":\"" + tm + "\",\"kb\":" + (scr == S_KEYB ? "true" : "false") + ",\"set\":{";
  for (int i = 0; i < NSET; i++) { if (i) o += ','; o += "\"" + String(SETS[i].k) + "\":" + String(sget(SETS[i].k)); }
  o += "},\"apps\":[";
  for (int i = 0; i < NAPP; i++) { if (i) o += ','; o += "\"" + String(APPS[i].name) + "\""; }
  server.send(200, "application/json", o + "]}");
}
void hScan() {
  int n = WiFi.scanNetworks(); String o = "[";
  for (int i = 0; i < n && i < 20; i++) {
    if (i) o += ',';
    o += "{\"s\":\"" + jesc(WiFi.SSID(i)) + "\",\"r\":" + String(WiFi.RSSI(i)) + ",\"e\":" + String(WiFi.encryptionType(i) != WIFI_AUTH_OPEN) + "}";
  }
  WiFi.scanDelete(); server.send(200, "application/json", o + "]");
}
void hSave() {
  prefs.putString("ssid", server.arg("ssid")); prefs.putString("pass", server.arg("pass"));
  server.send(200, "text/plain", "ok"); delay(400); ESP.restart();
}

// ---------------------------------------------------------------- setup ----
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOOT, INPUT_PULLUP);
  prefs.begin("arcade", false);
  loadSettings();
  randomSeed(esp_random());

  tft.init(); tft.setRotation(1); tft.invertDisplay(invertOn); tft.fillScreen(BG);
  PWM_BL_INIT(); setBright(brightLvl);
  PWM_SPK_INIT(); PWM_TONE(0);
  touchBegin();
  bool calibrated = prefs.getBytesLength("cal") == sizeof(cal);
  if (calibrated) prefs.getBytes("cal", cal, sizeof(cal));

  bootTick(10, "Display ready");
  String ss = prefs.getString("ssid", ""), pw = prefs.getString("pass", "");
  WiFi.setHostname("cyd-arcade");
  if (ss.length()) {
    WiFi.mode(WIFI_STA); WiFi.begin(ss.c_str(), pw.c_str());
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) { bootTick(15 + (millis() - t0) / 150, "Connecting Wi-Fi"); delay(60); }
  }
  if (WiFi.status() == WL_CONNECTED) { apTz(); MDNS.begin("cyd-arcade"); bootTick(85, "Online"); }
  else { apMode = true; WiFi.mode(WIFI_AP_STA); WiFi.softAP(AP_SSID, AP_PASS); bootTick(85, "Hotspot mode"); }
  server.on("/", []() { server.send_P(200, "text/html", INDEX_HTML); });
  server.on("/frame", hFrame); server.on("/key", hKey); server.on("/touch", hTouch); server.on("/state", hState);
  server.on("/type", hType); server.on("/cfg", hCfg); server.on("/launch", hLaunch);
  server.on("/wifi/scan", hScan); server.on("/wifi/save", HTTP_POST, hSave);
  server.begin();
  bootTick(100, "Ready"); delay(350);
  lastAct = millis();
  go(calibrated ? S_MENU : S_CALIB);
}

// ----------------------------------------------------------------- loop ----
const int CAP_MS[3] = {33, 16, 1};
void loop() {
  static uint32_t lastT = 0, lastSec = 0, fpsT = 0; static int frames = 0;
  uint32_t now = millis();
  float dt = min(0.05f, (now - lastT) / 1000.0f); lastT = now;
  server.handleClient();
  inputUpdate(); beepTick();

  // screen timeout / wake
  if (T.down || kPress || kHeld) {
    lastAct = now;
    if (screenOff) { screenOff = false; setBright(brightLvl); T.just = T.rel = false; kPress = 0; }
  } else if (TO_SEC[scrTimeoutIdx] && !screenOff && scr != S_BOOT && scr != S_CALIB && now - lastAct > (uint32_t)TO_SEC[scrTimeoutIdx] * 1000) {
    screenOff = true; PWM_BL(0);
  }

  if (scr == S_SNAKE || scr == S_PONG || scr == S_FLAPPY || scr == S_BREAKOUT || scr == S_INVADERS || scr == S_REMOTE) {
    if ((kPress & K_BK) || inBack()) go(S_MENU);
  }
  switch (scr) {
    case S_MENU:     menuUpdate(); break;
    case S_SNAKE:    snakeUpdate(); break;
    case S_PONG:     pongUpdate(dt); break;
    case S_FLAPPY:   flappyUpdate(dt); break;
    case S_BREAKOUT: breakoutUpdate(dt); break;
    case S_INVADERS: invadersUpdate(dt); break;
    case S_CONFIG:   configUpdate(); break;
    case S_WIFI:     wifiListUpdate(); break;
    case S_KEYB:     keybUpdate(); break;
    case S_CALIB:    calibUpdate(); break;
    default: break;
  }
  if (isGame(scr)) partsUpdate(dt);
  if (toastUntil && now > toastUntil) { toastUntil = 0; dirty(0, 192, SW, 48); }
  if (now - lastSec >= 1000) {
    lastSec = now;
    if (scr == S_MENU || scr == S_CONFIG || scr == S_REMOTE || scr == S_WIFI) dirty(0, 0, SW, 30);
    if (scr == S_REMOTE) dirty(40, 184, 240, 40);
    if (showFps && isGame(scr)) dirty(240, 220, 80, 20);
  }
  flushDirty();
  frames++;
  if (now - fpsT >= 1000) { fpsShown = frames; frames = 0; fpsT = now; }
  while (millis() - now < (uint32_t)CAP_MS[fpsCapIdx]) delay(1);
}
