<div align="center">

# 🎮 CYD ARCADE

### A RetroArch / Bruce-style game console for the **ESP32-2432S028 "Cheap Yellow Display"**

<img src="https://img.shields.io/badge/ESP32-2432S028-8a2be2?style=for-the-badge&logo=espressif&logoColor=white"> <img src="https://img.shields.io/badge/Arduino-IDE-00979D?style=for-the-badge&logo=arduino&logoColor=white"> <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white"> <img src="https://img.shields.io/badge/games-5-34e068?style=for-the-badge"> <img src="https://img.shields.io/badge/web-D--Pad%20%2B%20Remote%20Desktop-ff8c00?style=for-the-badge">

<img src="https://img.shields.io/badge/display-320%C3%97240%20landscape-ff3ca0?style=flat-square"> <img src="https://img.shields.io/badge/touch-XPT2046-00c8ff?style=flat-square"> <img src="https://img.shields.io/badge/audio-speaker%20%2B%2010%20volume%20levels-fad200?style=flat-square"> <img src="https://img.shields.io/badge/themes-8%20accents%20%C2%B7%20dark%2Flight-8a2be2?style=flat-square"> <img src="https://img.shields.io/badge/keyboard-on--screen%20QWERTY-3c78ff?style=flat-square"> <img src="https://img.shields.io/badge/Wi--Fi-STA%20%2B%20hotspot%20fallback-28dc5a?style=flat-square"> <img src="https://img.shields.io/badge/mDNS-cyd--arcade.local-f03232?style=flat-square"> <img src="https://img.shields.io/badge/gamepad-Web%20Gamepad%20API-ff8c00?style=flat-square">

<img src="https://img.shields.io/badge/core-arduino--esp32%202.0.9-E7352C?style=flat-square&logo=espressif&logoColor=white"> <img src="https://img.shields.io/badge/TFT__eSPI-2.5.44-8a2be2?style=flat-square"> <img src="https://img.shields.io/badge/flash-71%25%20(943%20KB)-34e068?style=flat-square"> <img src="https://img.shields.io/badge/RAM-15%25%20(52%20KB)-34e068?style=flat-square"> <img src="https://img.shields.io/badge/firmware-merged%20.bin%20%C2%B7%20offset%200x0-00c8ff?style=flat-square"> <img src="https://img.shields.io/badge/code-~1800%20lines-8c84a8?style=flat-square"> <img src="https://img.shields.io/badge/docs-English%20%2B%20Ti%E1%BA%BFng%20Vi%E1%BB%87t-ff3ca0?style=flat-square">

**Carousel menu · 5 games · live Remote Desktop · full settings · on-screen keyboard**

[Features](#-features) · [Quick start](#-quick-start) · [Games](#-games) · [Settings](#%EF%B8%8F-settings) · [Web remote](#-web-remote) · [Build](#-build-from-source) · [Troubleshooting](#-troubleshooting) · [Tiếng Việt](#-tiếng-việt-nhanh)

</div>

---

## ✨ Features

### 📊 At a glance

| 🎮 Games | 🎨 Accents | 🔊 Volume levels | ⚙️ Setting pages | 🖥️ Stream modes | 📶 Wi-Fi modes |
|:---:|:---:|:---:|:---:|:---:|:---:|
| **5** | **8** | **10** | **6** | **2** (Full / Half) | **2** (Station + Hotspot) |

### 🎠 Menu & interface

- **Bruce-style carousel** – large accent-coloured icon, label, subtitle, page dots, chevrons on both sides
- **Smooth slide animation** between apps (eased, ~240 ms)
- **Status bar** – clock (12 h / 24 h, optional seconds), Wi-Fi signal bars, **web-link globe** that lights up when a browser is connected, `AP` tag in hotspot mode
- **Touch everywhere** – swipe the carousel, tap arrows, tap the icon to launch; the D-Pad / BOOT button work too
- **Toast messages** – small pills for "Connected!", "Tap again to confirm", "Scores cleared"…
- **Animated boot screen** with progress bar while Wi-Fi connects
- **Dark / Light theme** and **8 accent colours** (Purple, Cyan, Green, Orange, Pink, Red, Blue, Yellow) – every screen, icon and the web page follow the accent
- **Screen timeout** (Off / 30 s / 1 min / 5 min) – first touch just wakes the screen

### 🕹️ Games

- 🐍 **Snake** – swipe or D-Pad, input queue for tight turns, animated apple, tapered tail, eyes that look where you go, speed-up per apple, saved best score
- 🏓 **Ping Pong** – drag-to-move paddle, angle depends on where the ball hits the paddle, ball speeds up per rally, CPU gets stronger as the score grows, first to 7
- 🐦 **Flappy Bird** – tap to flap, scrolling ground, star field, tilting beak, gap size and speed follow the difficulty
- 🧱 **Breakout** – **swipe left/right** (relative drag), rainbow brick rows, lives, levels, angle control with the paddle, explosion particles on **High** quality
- 👾 **Invaders** – **swipe left/right**, auto-fire, 3 bullets in flight, 4 destructible shields, marching formation that speeds up as aliens die, invulnerability blink after a hit, waves get harder
- 🏆 **Best scores** saved to flash for every game · 🎚️ **3 difficulties** change speed, lives, gaps and enemy fire rate

### 🖼️ Graphics engine

- **Dirty-rectangle renderer** – only the changed areas are redrawn and pushed over SPI
- **Every screen is a pure function of state** → the same code feeds the display *and* the web stream
- **Video quality** – Low (no anti-aliasing) · Medium (anti-aliased + glow/stars) · High (+ particle effects)
- **FPS cap** 30 / 60 / Max and an optional **on-screen FPS counter**
- Anti-aliased rounded rectangles, circles and wide lines; letter-spaced mono fonts like the Bruce firmware

### 🔊 Audio

- Beeps on the speaker (GPIO 26) for menu clicks, hits, scores and game over
- **10-level volume** (PWM duty control) – the default is quiet; **Sound** on/off and **Menu clicks** on/off

### 📶 Connectivity

- **Station mode** with saved credentials, **auto hotspot fallback** (`CYD-Arcade`, changeable password)
- **mDNS** – open `http://cyd-arcade.local`
- **NTP time** with configurable UTC offset
- **Wi-Fi scan list on the device** (sorted by signal, lock icon, "connected" dot) and a **full on-screen keyboard** – lower / upper / symbols, show-hide password, hold DEL to repeat
- Web page can also scan and save Wi-Fi

### 🌐 Web remote

- **Live Remote Desktop** of the CYD screen (RLE-compressed RGB565, Full or Half resolution)
- **Click, drag and swipe** on the page = touch on the CYD (so swipe games work from the browser)
- **D-Pad + A/B**, multi-touch, haptic feedback on phones, keyboard (`WASD`/arrows/Enter/Esc), **USB/Bluetooth gamepad** (Web Gamepad API)
- **Type on your PC keyboard** straight into the CYD on-screen keyboard
- **App launcher bar**, screenshot, fullscreen, pause
- **Settings tab** with every device setting (live) · **Wi-Fi tab** · page recolours itself to your accent
- Responsive layout for desktop, tablet and phone

### 🛠️ System

- **2-point touch calibration** (first boot + any time), stored in flash
- **Invert-colour switch** to fix panels that show negative colours
- **Reboot / Factory reset** with a "tap again to confirm" guard · **Reset scores**
- All settings persisted with `Preferences`; a **single settings table** drives both the device UI and the web API
- Pure Arduino C++ – no SD card, no external services, one 991 KB binary

### 🧩 Easy to extend

- Add a game in minutes: `start / update / draw` + one `APPS[]` entry (see [Build from source](#-build-from-source))
- Small, readable files – graphics, hardware, games, screens, settings, web UI are separate headers
- Documented HTTP API for scripting (see the endpoints table below)

### 🗺️ Ideas for later *(not promised)*

`OTA update from the web page` · `more games` · `weather / clock screen like CYD Clock` · `SD-card content` · `per-game high-score board on the web`

---

## 🚀 Quick start

### Option A – flash the ready-made firmware (no Arduino needed)

`firmware/cyd_arcade_full.bin` is **one merged image** (bootloader + partitions + app). Flash it at offset **`0x0`**.

| Where | How |
|---|---|
| 🪟 Windows | `pip install esptool` → run `firmware/flash.bat` → type your COM port (e.g. `COM5`) |
| 🐧 Linux / 🍎 macOS | `pip install esptool` → `./firmware/flash.sh /dev/ttyUSB0` |
| 🌐 Browser | Any ESP web flasher (Chrome/Edge): connect, choose `cyd_arcade_full.bin`, offset `0x0` |

> Stuck on **"Connecting…"**? Hold the **BOOT** button on the board while flashing starts.
> The other `.bin` files in `firmware/` are the separate parts (bootloader `0x1000`, partitions `0x8000`, boot_app0 `0xE000`, app `0x10000`) – you normally do **not** need them.

### First boot

1. **Touch calibration** – tap the two targets once.
2. **Menu** – swipe left/right, tap the icon to launch.
3. **Web** – open **Remote** in the menu to see the address, then open it in a browser.

```
No Wi-Fi saved  →  hotspot  CYD-Arcade  /  password  cyd12345  →  http://192.168.4.1
Wi-Fi connected →  IP shown in the Remote app  or  http://cyd-arcade.local
```

---

## 🕹️ Games

| Game | Control | Notes |
|---|---|---|
| 🐍 **Snake** | Swipe · D-Pad | Speeds up as you grow, best score saved |
| 🏓 **Ping Pong** | Drag finger up / down · Up / Down keys | First to 7 vs the CPU, ball speeds up each hit |
| 🐦 **Flappy Bird** | Tap anywhere · OK / Up | Pipe gap and speed depend on difficulty |
| 🧱 **Breakout** | **Swipe left / right** · Left / Right keys · tap to launch | 6 rows of bricks, lives, levels get faster |
| 👾 **Invaders** | **Swipe left / right** · Left / Right keys | Auto-fire, 4 destructible shields, waves speed up as aliens die |

**Back to menu:** tap the **top-left corner**, press the **BOOT** button, or **B** on the web pad.
Best scores are stored in flash (reset them in *Settings → Games*).

---

## ⚙️ Settings

Open **Config** in the menu. Everything below is also available in the web page's **Settings** tab.

| Page | Options |
|---|---|
| 🖼️ **Display** | Accent colour (8) · Dark / Light theme · Brightness (10 levels) · Invert colour · Screen timeout (Off / 30 s / 1 min / 5 min) |
| 🔊 **Sound** | Sound on/off · **Volume (10 levels)** · Menu clicks · Test beep |
| 📶 **Wi-Fi** | Scan & connect (with keyboard) · Hotspot password · Forget network |
| 🎮 **Games** | **Video quality** Low / Medium / High · Stream quality Full / Half · FPS cap 30 / 60 / Max · Difficulty Easy / Normal / Hard · Show FPS · Reset scores |
| 🕒 **Time** | 24-hour clock · UTC offset · Show seconds (time via NTP) |
| 🛠️ **System** | Calibrate touch · Reboot · Factory reset · Address |

**Video quality**

| Level | What it does |
|---|---|
| **Low** | No anti-aliasing – fastest on slow boards |
| **Medium** | Anti-aliased shapes, glow and starfield |
| **High** | Medium + particle effects (brick/alien explosions, sparks) |

---

## 🌐 Web remote

Open the address from the **Remote** app (or `http://cyd-arcade.local`).

- **Screen** – live view of the CYD. Click / drag / swipe on it = touch. Screenshot, fullscreen, pause.
- **App bar** – jump straight into any game.
- **Control tab** – D-Pad, **A** (OK) and **B** (Back). Multi-touch friendly, haptic feedback on phones.
- **Keyboard** – `← ↑ ↓ →` / `W A S D` move · `Enter` / `Space` OK · `Esc` back. USB / Bluetooth **gamepads** work too.
- **Typing** – when the CYD keyboard is open, type on your PC keyboard (or the box on the page).
- **Settings tab** – every setting above, applied instantly (accent colour even recolours the page).
- **Wi-Fi tab** – scan and save a network.

<details>
<summary><b>HTTP endpoints</b> (for hackers)</summary>

| Endpoint | Purpose |
|---|---|
| `GET /` | Web UI |
| `GET /frame` | One screen snapshot: byte 0 = scale (1 or 2), then RLE runs `[count, lo, hi]` of RGB565 |
| `GET /state` | JSON: app, IP, SSID, RSSI, heap, fps, accent, all settings, app list |
| `GET /key?k=up\|down\|left\|right\|ok\|back&d=1\|0` | Button down / up |
| `GET /touch?x=&y=&d=` | Touch at 320×240 coordinates |
| `GET /type?s=` | Characters for the on-screen keyboard (`%08` = backspace, `%0A` = enter) |
| `GET /cfg?k=&v=` | Change a setting (keys: `acc br inv lt snd vol clk sto gq sq fps df sfps h24 tz ssec`) |
| `GET /launch?i=` | Launch app by menu index |
| `GET /wifi/scan` · `POST /wifi/save` | Scan networks · save credentials and reboot |

</details>

---

## 🧠 How it works

```mermaid
flowchart LR
  I[Touch / BOOT / Web keys] --> U[Game or menu update]
  U -->|dirty rects| R[drawScene - pure function of state]
  R --> S[16-bit sprite chunk]
  S --> T[TFT 320x240]
  R -->|/frame request| E[RLE encoder] --> W[Browser canvas]
```

- Every screen is a **pure function of state** (`drawScene()`), so the web view shows exactly what the device shows.
- Only **dirty rectangles** are re-rendered and pushed to the display, which keeps the games smooth on a 40 MHz SPI bus.
- One settings table drives both the on-device UI and the web page.

---

## 🔧 Build from source

1. Install the **esp32** board package (tested with **2.0.9**), board **ESP32 Dev Module**, partition **Default 4MB**.
2. Library Manager → install **TFT_eSPI** (Bodmer, tested 2.5.44) and **XPT2046_Touchscreen** (Paul Stoffregen, tested 1.4). See `libraries.txt`.
3. Replace `Arduino/libraries/TFT_eSPI/User_Setup.h` with the `User_Setup.h` from this repo (ST7789 + inversion on).
4. Open `cyd_arcade/cyd_arcade.ino` and upload.
5. Time zone: change the default in *Settings → Time* (UTC offset).

**Project layout**

```
cyd-arcade/
├─ cyd_arcade/
│  ├─ cyd_arcade.ino   main: setup, loop, web server routes
│  ├─ gfx.h            theme, quality, dirty-rect renderer, particles, icons
│  ├─ hw.h             pins, PWM (backlight/speaker/volume), touch + key input
│  ├─ games.h          Snake, Ping Pong, Flappy Bird
│  ├─ games2.h         Breakout, Invaders
│  ├─ screens.h        boot, carousel menu, Remote card, status bar, calibration
│  ├─ settings.h       settings table, config pages, Wi-Fi list, keyboard
│  └─ web_ui.h         the web page (embedded)
├─ firmware/           ready-to-flash binaries + flash scripts
├─ User_Setup.h        TFT_eSPI config for the CYD
└─ libraries.txt
```

**Add your own game:** write `start / update / draw`, add an entry to `APPS[]` (screens.h), an icon in `gfx.h`, and a case in `drawScene()`, `go()` and `loop()`.

---

## 🩹 Troubleshooting

| Problem | Fix |
|---|---|
| Colours look negative / inverted | *Settings → Display → Invert colour* |
| Red and blue swapped | Uncomment `TFT_RGB_ORDER TFT_BGR` in `User_Setup.h`, rebuild |
| White / garbled screen | Switch `ST7789_DRIVER` ↔ `ILI9341_DRIVER` in `User_Setup.h` (drop `TFT_INVERSION_ON` for ILI9341) |
| Touch is off / mirrored | *Settings → System → Calibrate touch* |
| Speaker too loud | *Settings → Sound → Volume* |
| Games feel slow | *Settings → Games → Video quality = Low* and *FPS cap = Max* |
| Web view laggy | *Settings → Games → Stream quality = Half* |
| Can't reach the web page | Check the address in the **Remote** app; no Wi-Fi → join hotspot `CYD-Arcade` and open `192.168.4.1` |
| Forgot hotspot password | Factory reset (*Settings → System*) restores `cyd12345` |
| Stuck on "Connecting…" while flashing | Hold **BOOT** while flashing starts |

> **Status:** the firmware compiles cleanly (arduino-esp32 core 2.0.9, ~71 % flash / 15 % RAM). Please report anything odd you see on real hardware via an issue.

---

## 🇻🇳 Tiếng Việt nhanh

1. Nạp `firmware/cyd_arcade_full.bin` ở offset **0x0** (Windows: `pip install esptool` rồi chạy `firmware/flash.bat`).
2. Lần đầu bật: chạm 2 điểm để hiệu chỉnh cảm ứng.
3. Mở app **Remote** trên CYD để xem địa chỉ, rồi vào bằng trình duyệt (D-Pad + màn hình điều khiển từ xa).
4. Chưa có Wi-Fi: nối vào hotspot `CYD-Arcade` (mật khẩu `cyd12345`), mở `192.168.4.1`, hoặc vào **Config → Wi-Fi** trên CYD và nhập mật khẩu bằng bàn phím trên màn hình.
5. Loa to quá: **Config → Sound → Volume**. Màu bị ngược: **Config → Display → Invert colour**.

---

<div align="center">

Made for the Cheap Yellow Display 💛 · Libraries: [TFT_eSPI](https://github.com/Bodmer/TFT_eSPI) by Bodmer · [XPT2046_Touchscreen](https://github.com/PaulStoffregen/XPT2046_Touchscreen) by Paul Stoffregen

</div>
