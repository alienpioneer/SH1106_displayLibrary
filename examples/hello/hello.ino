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

  // Serial.begin(115200);

  // uint8_t heightPages = 1;
  // uint8_t widthColumns = 10;

  // for (uint8_t k = 0; k < heightPages; k++)
  // {
  //   Serial.println(" ");
  //   Serial.print("Page ");
  //   Serial.println(k);

  //   uint8_t j = k;
  //   while (j < widthColumns)
  //   {
  //     Serial.print("Column ");Serial.println(j);
  //     j = j+heightPages;
  //   }

  //   Serial.println("Write Page");
  // }

  int result = display.drawBar(0, 0, 50, 132, 8);

  delay(1);

  display.clearRow(40, 6, 132);
  display.clearPage(7);

  // Serial.println(result);

  // display.drawText(10, 2, "Hello", SH1106::terminalFont16);

  // display.drawText(10, 6, "Hello", SH1106::terminalFont);

  // display.drawNumber(10, 5, -1983, 5, SH1106::terminalFont);
  
  // display.drawFloatNumber(10, 7, -19.839, 3, 3, SH1106::terminalFont);
}


void loop() 
{
}
