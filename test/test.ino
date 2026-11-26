#include <SH1106_monoDisplay.h>

#define DEVICE_ADDRESS 0x3C  //  011110SAO, SAO bit hw =0

SH1106_monoDisplay display(DEVICE_ADDRESS);

void setup() 
{
  display.setDC_DC();

  display.flipHorizontal(true);
  display.flipVertical(true);
  delay(100);
  
  display.drawImage(10,5,32,4,wm32);
  
  display.drawText(70,3,"PROGRAM");
  display.drawText(68,4,"TERMINAT");
  
  delay(2000);
}

void loop() 
{
  display.clearRow(70,3,35);
  display.clearRow(68,4,40);
  delay(500);
  display.drawText(70,3,"PROGRAM");
  display.drawText(68,4,"TERMINAT");
  delay(800);
}
