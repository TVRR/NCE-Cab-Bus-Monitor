/*
basic Monitor for the NCE RS 485 cab bus
rhq 9/5/26

Written for the SB3/5 which only scans cab address 0 to 10 (0x80 to 0x8A)
Will nedd chnaged to work with the Power Pro or the PowerCab

!!! Uno R4 Matrrix interferes with serial stream!
!!! Don't use time stamp on serial monitor
for Uno Pass SERIAL8n2 to cabBus.begin(),  but can't for Nano,
(and maybe other boards, but seems to work with default 8n1)
*/



#include <SoftwareSerial.h>

// SoftwareSerial pins for listening to MAX485 RO pin
#define RS485_RX_PIN 2        // received data
#define RS485_TX_ENABLE_PIN 3 // just ground the te/re pin for listen only
#define RS485_TX_PIN 4        // Unused in listen-only mode

SoftwareSerial CabBus(RS485_RX_PIN, RS485_TX_PIN); // attach to the cab bus
byte inByte;
byte inBytestr[32];     // RS485 byte buffer
byte monitorCab = 0x85; // cab address to monitor - bit 7 always set
byte nextCab = 0x86;    // cab addres 0x81 is reserved

// digital pins for buttons
#define CHANGEPIN 5 // change the monitored cab address
#define MODEPIN 6   // display mode - serial monitor or local display
#define CLEARPIN 7  // clear the data area of the local display

#define ON HIGH // for the heartbeat LED
#define OFF LOW

// define which local display to use. OLED or TFT
#define OLED

#ifdef OLED
// OLED Display IIC
#include <oledq.h>
oledq display;
#endif

#ifdef TFT
// tft display SPI
#include <tftq.h>
tftq display;
#endif

char oStr[max_cPos + 2]; // output string
byte lineNum = min_Line; // line number on the display

void setup()
{

  Serial.begin(115200);
  Serial.println("NCE Cab Bus Monitor Program  11/20/26  rhq/FTT");

  pinMode(CHANGEPIN, INPUT_PULLUP); // button for incrementing the cab address
  pinMode(MODEPIN, INPUT_PULLUP);   // mode button - print everything or print filtered data
  pinMode(CLEARPIN, INPUT_PULLUP);  // button to clear data area of display
  pinMode(LED_BUILTIN, OUTPUT);     // led for heart beat

  pinMode(RS485_TX_ENABLE_PIN, OUTPUT);   // start rs485
  digitalWrite(RS485_TX_ENABLE_PIN, LOW); // set to listen
  CabBus.begin(9600);                     // NCE Cab Bus baud rate, 8Data,No Parity,2stop

  display.begin();                                                    // start the local display
  sprintf(oStr, "%s %02X ", "Monitor", (monitorCab & 0x7f));          // cab number to monitor
  display.printstr(oStr, min_cPos, 0, FSIZE2, NOCLEAR, YELLOW, BLUE); // print the title line
  display.printstr("Push Button", min_cPos + 2, min_Line + 1, FSIZE1, NOCLEAR, ORANGE, BLACK);

  Serial.println("   NCE Cab Bus Passive Monitor Started    ");
}

void loop()
{

  digitalWrite(LED_BUILTIN, OFF);

  if (digitalRead(CHANGEPIN) == LOW)
    changeCab(); // change to the next cab number

  if (digitalRead(CLEARPIN) == LOW)
  { // Clear the data area of the screen
    cleard();
  }

  if (digitalRead(MODEPIN) == LOW)
    stdDisplay(); // monitor everything on bus TO SERIAL MONITOR
  else
    filter(monitorCab); // monitor only a single cab, data to OLED display
}



// "standard out" = display on IDE serial monitor
// For  SB3/5  which only scans 0x80 to 0x8A,
// display 1 full scan per serial monitor line
void stdDisplay()
{
  if (CabBus.available())
  {
    inByte = CabBus.read();

    if (inByte == 0x80)
      Serial.println(); // line break on 0x80
    // format and print the characters
    sprintf(oStr, "%02X ", inByte); // convert to string
    Serial.print(oStr);             // put out to screen
  }
}

//**********************************************************************
// filter display for traffic on only 1 cab address
// and only non std response
void filter(byte cab)
{
  int i, j, k;

  if (CabBus.available())
  {                         // check for first byte, else return to loop()
    inByte = CabBus.read(); // get the byte

    // ********* is it the cab we are using;
    if (inByte == cab)
    {                                // otherwise return to loop()
      digitalWrite(LED_BUILTIN, ON); // heartbeat

      inBytestr[0] = inByte; // stick it in the buffer

      while (!CabBus.available())
        ;                           // wait for next byte to be available
      inBytestr[1] = CabBus.read(); // get the second byte

      // ******** case: cab followed by nextCab
      if (inBytestr[1] == nextCab)
        return;

      // Read 2 more
      while (!CabBus.available())
        ;                           // wait for byte to be available
      inBytestr[2] = CabBus.read(); // get the third byte
      while (!CabBus.available())
        ;                           // wait for byte to be available
      inBytestr[3] = CabBus.read(); // get the forth byte

      // ******** Case: no key press, no new speed, next cab
      if ((inBytestr[1] == 0x7d) && (inBytestr[2] == 0x7f) && (inBytestr[3] == nextCab))
        return;

      // ******** case: two new bytes sent back to Command Station
      // display bracketed by cab and nextCab
      if (inBytestr[3] == nextCab)
      {
        for (i = 0; i < 4; i++)
        {
          sprintf(oStr + (i * 3), "%02X ", inBytestr[i]);
        }
        display.printstr(oStr, min_cPos, lineNum, FSIZE1, NOCLEAR, BLACK, ORANGE); // put it in the display
        newln();
        return;
      }

      // ********case: long command to cab, usually chars for diaplay
      // read until nextCab, while filling buffer
      i = 3;
      inBytestr[4] = 0; // init the byte

      while (inBytestr[i] != nextCab && i <= 30)
      {
        while (!CabBus.available())
          ;                             // wait for byte to be available
        inBytestr[++i] = CabBus.read(); // get the next byte
      }
      for (j = 0, k = min_cPos; j <= i; j++)
      { // display string
        sprintf(oStr + k, "%02X ", inBytestr[j]);
        k += 3;
        if (k >= max_cPos)
        {
          k = min_cPos;
          display.printstr(oStr, min_cPos, lineNum, FSIZE1, NOCLEAR, GREEN, BLACK);
          newln();
        }
      }
      if (k > 0)
      {
        display.printstr(oStr, min_cPos, lineNum, FSIZE1, NOCLEAR, GREEN, BLACK); // print second line
      }
      newln();
      return;
    }
  }
}

// Move to the next line  cr/lf
void newln()
{
  lineNum++; // lf
  if (lineNum > max_Line)
  {
    lineNum = min_Line; // back to the top
  }
  display.printstr(" ", min_cPos, lineNum, FSIZE1, CLEAR, WHITE, BLACK); // clear the new line
}

// ***** button pressed *****

// change the cab address to monitor
void changeCab()
{
  monitorCab++;
  if (monitorCab > 0x8A) // 8a is last for sb3/5
    monitorCab = 0x80;   // roll around loop
  if (monitorCab == 0x81)
    monitorCab = 0x82; // 81 not used

  nextCab = monitorCab + 1;
  if (nextCab > 0x8A)
    nextCab = 0x80;
  if (nextCab == 0x81)
    nextCab = 0x82;

  sprintf(oStr, "%02X ", (monitorCab & 0x7f));                 // display the cab#
  display.printstr(oStr, 8, 0, FSIZE2, NOCLEAR, YELLOW, BLUE); // print the title line

  while (digitalRead(CHANGEPIN) == LOW)
    ;         // wait for button release
  delay(500); // debounce
}

// clear the data area of the display
// leave the title line
void cleard()
{
  for (lineNum = min_Line; lineNum <= max_Line; lineNum++)
  {
    display.printstr(" ", min_cPos, lineNum, FSIZE1, CLEAR, WHITE, BLACK); // clear the new line
  }
  lineNum = min_Line; // start at the top

  while (digitalRead(CLEARPIN) == LOW)
    ;         // wait for button release
  delay(500); // debounce
}
