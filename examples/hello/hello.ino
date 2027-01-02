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

  Serial.begin(115200);

  // Draw progress bar
  int result = display.drawBar(0, 0, 10, 132, 1);

  delay(1000);

  Serial.println(result);

  // Draw test on 2 pages
  result = display.drawText(10, 2, "Hello", SH1106::terminalFont16);

  Serial.println(result);

  // Draw text with outline
  result = display.drawText(80, 4, "test", SH1106::terminalFont, true);

  Serial.println(result);

  result = display.drawCharacter(120, 4, 'U', SH1106::terminalFont16, false);

  // Draw integer number with outline
  result = display.drawNumber(10, 6, -1983, 6, SH1106::terminalFont, true);

  Serial.println(result);

  // Draw float number
  result = display.drawFloatNumber(10, 7, -19.839, 3, 3, SH1106::terminalFont);

  Serial.println(result);

  // int result = display.drawBar(0, 0, 10, 132, 10);
  // display.clearScreen();

}

void loop() 
{
  // turn on/ off display to make it blink
  display.blinkDisplay(2000, 1000);
}
