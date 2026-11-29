/*
OLED Text Display Library

 11/12/26  rhq
*/

#include "Arduino.h"
#include <oledq.h>

Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


oledq::oledq() {}

void oledq::begin() {
  oled.begin(SSD1306_SWITCHCAPVCC, I2C_ADDRESS);
  oled.setTextColor(SSD1306_WHITE, SSD1306_BLACK);  // white on black
  oled.setTextSize(1);
  oled.setRotation(0);
  oled.invertDisplay(false);
  oled.setFont();
  oled.setTextWrap(false);
  oled.display();  // show the splash screen
  delay(1000);     // Pause for second
  oled.clearDisplay();
  oled.display();

}


  int l;
  char cStr[24]="                      ";  // char string to build line of text
/*
print a string 
start at character cpos, line linenum,
size fsize, and possible clear to end of line
*/
void oledq::printstr(char s[], int cpos,int linenum,int fsize,bool clearLine,uint16_t tc, uint16_t bc){

  oled.setCursor(cpos * fWidth * fsize, linenum * fHeight * fsize);
  oled.setTextSize(fsize);
  oled.print(s);

  if (clearLine) {
    //l = strlen(s);
    //sprintf(cStr, "%*c", (lineLen - l), ' ');
    oled.print(cStr);
  }
  
  oled.display();  //show the screen
}




