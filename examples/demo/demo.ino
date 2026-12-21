#include <SH1106_Arduino.h>

#define DEVICE_ADDRESS 0x3C  //  011110SAO, SAO bit hw =0

SH1106::ArduinoI2c i2cImpl(DEVICE_ADDRESS);
SH1106::ArduinoDelay delayImpl{};
SH1106::SH1106_monoDisplay display(i2cImpl, delayImpl);


void setup() 
{
  display.setupDC();

  display.flipHorizontal(true);
  display.flipVertical(true);

  delay(100);

  display.drawImage(10,5,32,4,SH1106_RESOURCES::wm32);
  
  display.drawText(70,3,"DEMO", SH1106::terminalFont);
  
  delay(2000);
}

void loop() 
{
  display.clearRow(70,3, SH1106::terminalFont.bytesPerGlyph*9);
  delay(500);
  
  display.drawText(70,3,"DEMO TEST", SH1106::terminalFont);
  delay(800);
}
