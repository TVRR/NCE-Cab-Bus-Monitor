/*
TFT Text Display Library
 11/12/26  rhq
 */

#include "Arduino.h"
#include <tftq.h>

// For 1.44" and 1.8" TFT with ST7735 (including HalloWing) use:
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);


tftq::tftq(){}


void tftq::begin(void) {
//  Serial.print("Hello! Adafruit ST77XX ");

  // Use this initializer if you're using a 1.8" TFT
  tft.initR(INITR_BLACKTAB);  // initialize a ST7735S chip, black tab
  tft.setTextWrap(true);  // Allow text to run off right edge
  tft.fillScreen(BLACK);	//black
  tft.setRotation(1);
  tft.setFont();  // default font = 26 char wide
  tft.setTextColor(YELLOW, BLACK);	//yellow black

//  Serial.println("init");
}



  int l;
  char cStr[lineLen+2];  // char string to build line of text
/*
print a string 
start at character cpos, line linenum,
size fsize, and possible clear to end of line
*/
void tftq::printstr(char s[], byte cpos, byte linenum, byte fsize, bool clearLine, uint16_t tc, uint16_t bc)
{
/*
Serial.print(s);
Serial.print(cpos,DEC);
Serial.print(linenum,DEC);
*/
  tft.setCursor(cpos * fWidth * fsize, linenum * fHeight * fsize);
  tft.setTextSize(fsize);
  tft.setTextColor(tc,bc);
  tft.print(s);

  if (clearLine) {	//clear to end of line
    l = strlen(s);
    sprintf(cStr, "%*c", (lineLen - l), ' ');
    tft.print(cStr);
  }

}

