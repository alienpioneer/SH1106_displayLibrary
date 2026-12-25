#include <SH1106_Arduino.h>

SH1106::ArduinoI2c i2c(0x3C);  // OLED I2C address
SH1106::ArduinoDelay timer;
SH1106::SH1106_monoDisplay display(i2c, timer);


void setup() 
{
  display.setupDC();

  display.flipHorizontal(true);
  display.flipVertical(true);
  delay(100);

  display.drawText(10, 1, "Hello", SH1106::terminalFont);

  display.drawNumber(10, 4, -1983, 5, SH1106::terminalFont);
  
  display.drawFloatNumber(10, 6, -19.839, 3, 3, SH1106::terminalFont);
}

void loop() 
{
}