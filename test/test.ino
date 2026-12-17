#include <SH1106_monoDisplay.h>
#include "SH1106_Resources.h"
#include "ArduinoDelay.h"
#include "ArduinoI2c.h"

#define DEVICE_ADDRESS 0x3C  //  011110SAO, SAO bit hw =0

ArduinoI2c i2cImpl(DEVICE_ADDRESS);
ArduinoDelay delayImpl{};
SH1106_monoDisplay display(i2cImpl, delayImpl);

const SH1106_monoDisplay::AsciiFontView fontView
{
  &SH1106_RESOURCES::Terminal6x8[0][0],
  96,
  5,
  32
};

void setup() 
{
  display.setupDC();

  display.flipHorizontal(true);
  display.flipVertical(true);

  delay(100);

  display.drawImage(10,5,32,4,SH1106_RESOURCES::wm32);
  
  display.drawText(70,3,"PROGRAM", fontView);
  display.drawText(68,4,"TERMINAT", fontView);
  
  delay(2000);
}

void loop() 
{
  display.clearRow(70,3,35);
  display.clearRow(68,4,40);
  delay(500);
  
  display.drawText(70,3,"PROGRAM", fontView);
  display.drawText(68,4,"TERMINAT", fontView);
  delay(800);
}
