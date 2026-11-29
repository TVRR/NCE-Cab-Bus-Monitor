Working on it
11/29/2026



This is a monitor for the NCE Cab Bus.

Developed with an Arduino Uno R4. 
  I designed this on an Uno R4. Using Arduino built in SoftwareSerial Library
  Also tested with a Nano.

I used an RS485 board that contains a MAX 485 chip. You could easily use the IC and build your own interface
  the MAX 485 Converts Cab Bus RS485 to RS232 that is input to Arduino.
  
There are 2 libraries one for an .96" OLED display, and one for a 1.8" color TFT display
  
3 control buttons
  Mode
  Change Cab Address
  Clear data area of the Display Screen
  
IDE Serial Monitor

NCE SB3/5
  Cab Adress 0 to 10 -  0x00 - 0x0A
  Cab addresses are carried on the cab bus with the high bit set - 0x80 - 0x8A
  
2 modes
  Stream
  Filtered for 1 Cab Bus Address
