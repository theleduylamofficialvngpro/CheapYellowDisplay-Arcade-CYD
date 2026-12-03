# CYD Arcade v3 (ESP32-2432S028)

Bruce/RetroArch-style carousel menu + 5 games + web Remote (D-Pad, live screen, settings, typing).

Games: Snake, Ping Pong, Flappy Bird, Breakout (swipe L/R), Invaders (swipe L/R, auto-fire).

## Install
1. Libraries: **TFT_eSPI** (Bodmer), **XPT2046_Touchscreen** (Paul Stoffregen).
2. Use `User_Setup.h` from this folder as TFT_eSPI's `User_Setup.h` (same as the CYD Clock: ST7789 + invert on).
3. Board: *ESP32 Dev Module*. Open `cyd_arcade.ino`, upload. First boot = 2-point touch calibration.

## Settings (on the CYD: Config)
* Display: accent colour, Dark/Light theme, brightness, invert colour, screen timeout
* Sound: sound on/off, **volume (10 levels, default low)**, menu clicks, test beep
* Wi-Fi: scan & connect with an on-screen keyboard, hotspot password, forget network
* Games: video quality (Low / Medium / High), stream quality, FPS cap, difficulty, show FPS, reset scores
* Time: 24-hour, UTC offset, seconds
* System: calibrate touch, reboot, factory reset
The same settings are on the web page (SETTINGS tab).

## Web
* No saved Wi-Fi -> hotspot **CYD-Arcade** / `cyd12345` -> open `192.168.4.1`.
* Connected -> IP shown in the Remote app, or `http://cyd-arcade.local`.
* Click/drag/swipe on the screen = touch. Arrow keys/WASD, Enter/Space = OK, Esc = back. Gamepads supported.
* When the CYD keyboard is open, type on your PC keyboard (or the box on the page).

## Controls
Menu: swipe / tap arrows. Snake: swipe. Pong: drag up/down. Flappy: tap. Breakout/Invaders: drag left/right.
Back: tap top-left corner, BOOT button, or B.
