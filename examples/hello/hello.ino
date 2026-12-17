#include <SH1106_Arduino.h>

ArduinoI2c i2c(0x3C);  // OLED I2C address
ArduinoDelay timer;
SH1106_monoDisplay display(i2c, timer);

void setup() 
{
  display.setupDC();
  display.drawText(10, 3, "Hello", terminalFont);
}

void loop() 
{
}