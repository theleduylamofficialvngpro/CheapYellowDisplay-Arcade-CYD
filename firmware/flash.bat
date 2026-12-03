@echo off
REM Flash CYD Arcade (ESP32-2432S028). Needs Python + esptool:  pip install esptool
set /p PORT=Enter COM port (example COM5): 
python -m esptool --chip esp32 --port %PORT% --baud 460800 write_flash -z 0x0 cyd_arcade_full.bin
pause
