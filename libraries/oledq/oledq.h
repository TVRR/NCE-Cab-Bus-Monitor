/*
OLED Text Display Library

 11/12/26  rhq
*/

#ifndef oledq_h
#define oledq_h

#include "Arduino.h"
#include <Adafruit_SSD1306.h>

// 0X3C+SA0 - 0x3C or 0x3D
#define I2C_ADDRESS 0x3c
// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// The pins for I2C are defined by the Wire-library.
// On an arduino UNO and Nano:       A4(SDA), A5(SCL)
// On an arduino MEGA 2560: 20(SDA), 21(SCL)
// Define proper RST_PIN if required.
#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels
#define OLED_RESET -1     // Reset pin # (or -1 if sharing Arduino reset pin)

//Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


// OLED data display area
// keeps title in place
#define min_cPos 0
#define max_cPos 21
#define min_Line 2
#define max_Line 7

#define fHeight 8  // height of text in pixels
#define fWidth 6   // width of text in pixels
#define lineLen 22

#define FSIZE1 1
#define FSIZE2 2

#define NOCLEAR false
#define CLEAR true

//colors are ignored for OLED, but are used for TFT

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


class oledq {
public:
  oledq(void);
  void begin(void);
  void printstr(char s[], int cpos, int linenum, int fsize, bool clearline, uint16_t tc = WHITE, uint16_t bc = BLACK);
private:
};


#endif
