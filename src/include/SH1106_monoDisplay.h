#ifndef SH1106_monoDisplay_h
#define SH1106_monoDisplay_h

#include <stddef.h>
#include <stdint.h>
#include "TimeInterface.h"
#include "I2cInterface.h"

#if defined(__AVR__)
  #include <avr/pgmspace.h>
  #include "ArduinoI2c.h"
  #include "ArduinoDelay.h"
#endif

namespace SH1106
{

constexpr uint8_t MAX_DISPLAY_PAGES{8}; // Page indexes go from 0 to 7
constexpr uint8_t MAX_DISPLAY_COLUMNS{132};
constexpr uint8_t PIXELS_PER_COLUMN{8};

class SH1106_monoDisplay
{
public:

  struct AsciiFontView
  {
    const uint8_t* data; // first byte address
    size_t glyphCount; // number of characters stored in the table
    size_t bytesPerGlyph; // number of bytes occupied by one character’s bitmap
    uint8_t widthColumns; // number of columns occupied by one character’s bitmap
    uint8_t heightPages; // number of pages in height occupied by the glyph
    uint8_t firstCharacterCode; // character code at table index 0 (32 for space ascii)

    uint8_t readByte(size_t offset) const
    {
  #if defined(__AVR__)
      return pgm_read_byte(data + offset);
  #else
      return data[offset];
  #endif
    }

    /*
    Read a byte from a glyph
    glyphIndex - the actual index of the glyph (character) array
    byteIndex - the index of the byte inside the glyph array
    */
    uint8_t readGlyphByte(size_t glyphIndex, size_t byteIndex) const
    {
      return readByte(glyphIndex * bytesPerGlyph + byteIndex);
    }
  };

  SH1106_monoDisplay(I2cInterface& i2cImpl, TimeInterface& timeImpl)
    : m_i2c{i2cImpl}, m_time{timeImpl} {};
  
  void setupDC();
  void setDisplayOff(bool onOff);
  void setReverseDisplay(bool reverse);
  void flipHorizontal(bool remap);
  void flipVertical(bool flip);
  void blinkDisplay(uint32_t timeOn_ms, uint32_t timeOff_ms);

  void clearScreen(uint8_t startPage=0, uint8_t endPage=MAX_DISPLAY_PAGES-1);
  void clearPage(uint8_t page);
  void clearRow(int8_t startColumn, uint8_t page, uint8_t lengthColumns=MAX_DISPLAY_COLUMNS);

  int drawBar(uint8_t column, uint8_t page, uint32_t delay_ms, uint8_t length=MAX_DISPLAY_COLUMNS, uint8_t sizePages=1);

  int drawText(uint8_t column, uint8_t page, const char* text, const AsciiFontView& font, bool outline = false);

  int drawNumber(uint8_t column, uint8_t page, int number, const uint8_t max_digits, const AsciiFontView& font, bool outline=false);
  int drawFloatNumber(uint8_t column, uint8_t page, float number, const uint8_t int_nr_of_digits, uint8_t nr_of_decimals, const AsciiFontView& font, bool outline = false);

  void drawImage(uint8_t column, uint8_t page, uint8_t width, uint8_t height,const uint8_t* img);
  void drawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1);

private:
  void drawPixel(uint8_t x, uint8_t y);
  int drawCharacter(uint8_t column, uint8_t page, const char character, const AsciiFontView& font, bool reverse = false);

  void setPageColumn(const uint8_t page, const uint8_t column);
  void setPage(uint8_t page);
  void setColumn(uint8_t column);

  bool writeRamDataByte(uint8_t data);
  void sendCommand(uint8_t command);

  size_t readRamData(uint8_t page, uint8_t column, size_t length);
  void startReadCommand();
  void endReadCommand();

  uint8_t flipBits(uint8_t number);
  bool isFontValid(const AsciiFontView& font);

private:
  uint8_t m_readBuffer[MAX_DISPLAY_COLUMNS * MAX_DISPLAY_PAGES] = {};
  I2cInterface& m_i2c;
  TimeInterface& m_time;
};

} // namespace SH1106


#endif
