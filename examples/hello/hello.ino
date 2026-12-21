#include <SH1106_Arduino.h>

SH1106::ArduinoI2c i2c(0x3C);  // OLED I2C address
SH1106::ArduinoDelay timer;
SH1106::SH1106_monoDisplay display(i2c, timer);


void setup() 
{
  display.setupDC();
  display.drawText(10, 3, "Hello", SH1106::terminalFont);
}

void loop() 
{
}