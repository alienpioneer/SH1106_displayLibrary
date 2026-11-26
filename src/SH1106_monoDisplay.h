#ifndef SH1106_monoDisplay_h
#define SH1106_monoDisplay_h

#pragma once
#include <Wire.h>
#include "lcdResources.h"

#ifdef MSP430
#include <Energia.h>
#else
#include <Arduino.h>
#endif

class SH1106_monoDisplay
{
public:
  SH1106_monoDisplay(byte DEV_ADDR);
#ifdef WEMOS
  SH1106_monoDisplay(byte DEV_ADDR,uint8_t scl, uint8_t sda );
#endif
    
  void setPageColumn(const uint8_t page, const uint8_t column);
  void setPageAddress(uint8_t page);
  void setColumnAddress(uint8_t column);
  
  void setDC_DC();
  void setDisplayOff(bool onOff);
  void setReverseDisplay(bool reverse);
  void flipHorizontal(bool remap);
  void flipVertical(bool flip);
  void blinkDisplay(uint8_t timeOn_ms, uint8_t timeOff_ms);

  void clearScreen();
  void clearPage(uint8_t column, uint8_t page);
  void clearRow(int8_t column, uint8_t page, uint8_t len);

  void drawBar(uint8_t page, uint8_t column, uint8_t offset, uint8_t len, int del );
  void drawBar16(uint8_t page, uint8_t column, uint8_t len, int del );

  void drawText(uint8_t column, uint8_t page, String text);
  void drawText16(uint8_t column, uint8_t page, String text);
  void drawTextWithOutline(uint8_t col, uint8_t page, String text, bool reverse);

  void drawImage(uint8_t column, uint8_t page, uint8_t width, uint8_t height,const byte* img);

  void drawNumber(uint8_t column, uint8_t page, int number);

  void drawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1);

private:
  void writePixel(uint8_t x, uint8_t y);
  void writeRamByte(byte data);
  void sendCommand(byte command);
  void startReadModify();
  void endReadModify();
  size_t readRamData(uint8_t page, uint8_t column, uint8_t* buffer, size_t length);
  uint8_t flipBits(uint8_t number);

private:
  byte m_address;
  uint8_t MAX_PAGES{8};
  uint8_t MAX_LINES{132};
  uint8_t readBuffer[132 * 8] = {};
};

#endif
