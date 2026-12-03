// TFT_eSPI User_Setup for ESP32-2432S028 (CYD).  Copy over TFT_eSPI/User_Setup.h
// (or reuse the one from your CYD Clock - it is the same board).
#define ST7789_DRIVER            // if colours/driver look wrong try ILI9341_DRIVER (and drop TFT_INVERSION_ON)
#define TFT_INVERSION_ON         // "invert color fix" from the Clock project
//#define TFT_RGB_ORDER TFT_BGR  // uncomment if red and blue are swapped
#define TFT_WIDTH  240
#define TFT_HEIGHT 320
#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST  -1
#define TFT_BL   21
#define TFT_BACKLIGHT_ON HIGH
#define USE_HSPI_PORT
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_GFXFF
#define SMOOTH_FONT
#define SPI_FREQUENCY       40000000
#define SPI_READ_FREQUENCY  20000000
