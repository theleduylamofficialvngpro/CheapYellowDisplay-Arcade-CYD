#!/bin/sh
# Flash CYD Arcade. Needs: pip install esptool.   Usage: ./flash.sh /dev/ttyUSB0
python3 -m esptool --chip esp32 --port "${1:-/dev/ttyUSB0}" --baud 460800 write_flash -z 0x0 cyd_arcade_full.bin
