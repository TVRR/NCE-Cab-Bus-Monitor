/*
TFT Text Display Library
 11/12/26  rhq
 */

#ifndef tftq_h
#define tftq_h


#include <Adafruit_GFX.h>     // Core graphics library
#include <Adafruit_ST7735.h>  // Hardware-specific library for ST7735
#include <Adafruit_ST7789.h>  // Hardware-specific library for ST7789
#include <SPI.h>

// These pins will also work for the 1.8" TFT shield.
#define TFT_CS 10
#define TFT_RST 9  // Or set to -1 and connect to Arduino RESET pin
#define TFT_DC 8

// Option 1 (recommended): must use the hardware SPI pins
// (for UNO that's sclk = 13 and sid = 11) and pin 10 must be
// an output. This is much faster - also required if you want
// to use the microSD card (see the image drawing example)

// data display area
// keeps title in place
#define min_cPos 0
#define max_cPos 25
#define min_Line 2
#define max_Line 15
#define FSIZE1 1
#define FSIZE2 2
#define fHeight 8  // height of text in pixels
#define fWidth 6   // width of text in pixels
#define lineLen 26

#define NOCLEAR false
#define CLEAR true


// Color definitions
#define BLACK 0x0000
#define BROWN 0x82E7
#define RED 0xF800
#define ORANGE 0xFC00
#define YELLOW 0xFFE0
#define GREEN 0x07E0
#define BLUE 0x001F
#define VIOLET 0x81F3
#define GREY 0x9CD2
#define WHITE 0xFFFF
#define CYAN 0x07FF
#define MAGENTA 0xF81F
//y
//k


class tftq {
public:
  tftq(void);
  void begin(void);
  void printstr(char s[], byte cpos, byte linenum, byte fsize, bool clearline, uint16_t tc = WHITE, uint16_t bc = BLACK);
private:
};

#endif
