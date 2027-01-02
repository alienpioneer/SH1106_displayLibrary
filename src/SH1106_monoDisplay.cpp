#include "include/SH1106_monoDisplay.h"
#include "stdlib.h"

// --------------------------------------- Essentials -------------------------------------------------------

namespace SH1106
{

/*
A page is a row of 132 columns, each column having 8 pixels - one byte.
1 byte is the smallest write unit.
*/
void SH1106_monoDisplay::setPage(const uint8_t page)
{
  if (page >= MAX_DISPLAY_PAGES)
  {
    return;
  }

  uint8_t buffer[2];
  buffer[0] = 0x00;
  buffer[1] = 0xB0+page;
  m_i2c.write(buffer, 2);
}

void SH1106_monoDisplay::setColumn(const uint8_t column)
{
  uint8_t col_LOW = static_cast<uint8_t>(column&0x0F);
  uint8_t col_HIGH = static_cast<uint8_t>(((column>>4)&0x0F) + 0x10);

  uint8_t buffer[3];

  buffer[0] = 0x00;
  buffer[1] = col_LOW;
  buffer[2] = col_HIGH;

  m_i2c.write(buffer, 3);
}

void SH1106_monoDisplay::setPageColumn(uint8_t page, uint8_t column)
{
  if (page > MAX_DISPLAY_PAGES)
  {
    page = MAX_DISPLAY_PAGES;
  }

  if (column > MAX_DISPLAY_COLUMNS)
  {
    column = MAX_DISPLAY_COLUMNS-1;
  }

  uint8_t col_LOW = static_cast<uint8_t>(column & 0x0F);
  uint8_t col_HIGH = static_cast<uint8_t>(((column>>4) & 0x0F) + 0x10);

  uint8_t buffer[4];

  buffer[0] = 0x00;
  buffer[1] = 0xB0+page;
  buffer[2] = col_LOW;
  buffer[3] = col_HIGH;

  m_i2c.write(buffer, 4);
}

bool SH1106_monoDisplay::writeRamDataByte(uint8_t data)
{
  uint8_t buffer[2];

  buffer[0] = 0x40;
  buffer[1] = data;

  return m_i2c.write(buffer, 2);
}

/*
Sends a single command byte
*/
void SH1106_monoDisplay::sendCommand(const uint8_t command)
{  
  uint8_t buffer[2];

  buffer[0] = 0x00;
  buffer[1] = command;

  m_i2c.write(buffer, 2);
}

/*
TODO
*/
size_t SH1106_monoDisplay::readRamData(uint8_t page, uint8_t column, size_t length)
{
  if (length >= MAX_DISPLAY_COLUMNS*MAX_DISPLAY_PAGES)
  {
    return 0;
  }

  // size_t bytesRead = 0;
  setPageColumn(page, column);

  uint8_t buffer[1];
  buffer[0] = 0x40; //01000000 - ram opperation command
  m_i2c.write(buffer, 1);                

  return m_i2c.read(m_readBuffer, length);
}

/* - enter read modify mode - only write commands are incremental
    - must be followed by end read modify command
    - usual operation:
            - set address;
            - startReadCommand();
        ->   - dummy read;
      |     - read;
        ---  - write;
            - endReadCommand();
*/
void SH1106_monoDisplay::startReadCommand()
{
  sendCommand(0xE0);
  readRamData(0, 0, 1);  // dummy read
}

void SH1106_monoDisplay::endReadCommand()
{
  sendCommand(0xEE);
}

// --------------------------------------- Clearing -------------------------------------------------------

/*
Clear a page of 1 byte x 132 (MAX_DISPLAY_COLUMNS)
*/
void SH1106_monoDisplay::clearPage(uint8_t page)
{
  if (page > MAX_DISPLAY_PAGES)
  {
    page = MAX_DISPLAY_PAGES;
  }

  const uint8_t I2C_MAX_BUFFER_SIZE = m_i2c.getBufferSize();
  // One byte from the max buffer is reserved for the address
  uint8_t buffer[I2C_MAX_BUFFER_SIZE-1];

  // Total data to be sent, without commands bytes
  uint8_t bytesToWrite = MAX_DISPLAY_COLUMNS;

  // One byte is used by the address and one for the command
  const uint8_t WIRE_PAYLOAD_SIZE = I2C_MAX_BUFFER_SIZE-2;

  setPageColumn(page, 0);

  uint8_t chunkSize = 0;

  while (bytesToWrite)
  {
    chunkSize = (bytesToWrite > WIRE_PAYLOAD_SIZE) ? WIRE_PAYLOAD_SIZE : bytesToWrite;

    // The command
    buffer[0] = 0x40;

    for(uint8_t i = 1; i <= chunkSize; i++)
    { 
      buffer[i] = 0x00;
    }

    // Send the chunk and the command
    m_i2c.write(buffer, chunkSize+1);

    bytesToWrite -= chunkSize;
  }
}

void SH1106_monoDisplay::clearRow(int8_t startColumn, uint8_t page, uint8_t lengthColumns)
{
  if ((startColumn + lengthColumns) > MAX_DISPLAY_COLUMNS)
  {
    lengthColumns = MAX_DISPLAY_COLUMNS - startColumn;
  }

  //clears one page row from the coordinated for the specified length
  setPageColumn(page, startColumn);

  for(uint8_t j = startColumn; j < (startColumn + lengthColumns); j++)
  {
    writeRamDataByte(0x00);
  }
}

void SH1106_monoDisplay::clearScreen(uint8_t startPage, uint8_t endPage)
{
  if (endPage > MAX_DISPLAY_PAGES)
  {
    endPage = MAX_DISPLAY_PAGES;
  }

  if (startPage < 0)
  {
    startPage = 0;
  }

  for(uint8_t i = startPage; i <= endPage; i++)
  {
    clearPage(i);
  }
}

// --------------------------------------- Operations -------------------------------------------------------

void SH1106_monoDisplay::setupDC()
{
  // 1. Turn display off and enable the charge pump
  uint8_t buffer[4];
  buffer[0] = 0x00;     // Co=0: All following bytes in this transmission are commands
  buffer[1] = 0xAE;     // Display OFF     
  buffer[2] = 0xAD;     // DC-DC Control Mode
  buffer[3] = 0x8B;     // Pump ON 

  m_i2c.write(buffer, 4);
  
  // Allow the hardware charge pump voltage to stabilize
  m_time.waitMs(20);

  clearScreen();

  // 2. Turn the display on
  buffer[0] = 0x00;      // Co=0: Command stream
  buffer[1] = 0xAF;      // Display ON
  m_i2c.write(buffer, 2);

  m_time.waitMs(100); // necessary according to the docs
}

void SH1106_monoDisplay::setReverseDisplay(bool reverse)
{
  if (reverse == true)
  {
    sendCommand(0xA5);
  }
  else
  {
    sendCommand(0xA4);
  }
}

void SH1106_monoDisplay::setDisplayOff(bool off)
{
  if (off == true)
  {
    sendCommand(0xAE);     // display off
  }
  else
  {
    sendCommand(0xAF);     // display on
  }
}

void SH1106_monoDisplay::flipHorizontal(bool remap)
{
  //revert screen left->right
       
  if (remap == true)
    sendCommand(0xA1);  //setSegmentRemap
  else
    sendCommand(0xA0);
}

void SH1106_monoDisplay::flipVertical(bool flip)
{ 
  //revert screen left->right
      
  if (flip == true)
  {
    sendCommand(0xC8);   //setSegmentRemap reverse
  }
  else
  {
    sendCommand(0xC0);
  }
    
}

void SH1106_monoDisplay::blinkDisplay(uint32_t timeOn_ms, uint32_t timeOff_ms)
{
  setDisplayOff(true);
  m_time.waitMs(timeOff_ms);
  setDisplayOff(false);
  m_time.waitMs(timeOn_ms);
}

// --------------------------------------- TEXT -------------------------------------------------------

/*

*/
int SH1106_monoDisplay::drawCharacter(uint8_t column, uint8_t page, const char character, const AsciiFontView& font, bool reverse)
{
  if (!isFontValid(font))
  {
    return -10;
  }

  const uint8_t code = static_cast<uint8_t>(character);
  if (code < font.firstCharacterCode)
  {
    return -11;
  } 

  const size_t glyphIndex = code - font.firstCharacterCode;
  if (glyphIndex >= font.glyphCount)
  {
    return -12;
  } 

  uint8_t data = 0;

  // k increments the page
  for (uint8_t k = 0; k < font.heightPages; k++)
  {
    // Build a buffer per page
    uint8_t buffer[font.widthColumns+1];
    buffer[0] = 0x40;
    uint8_t index = 1;

    uint8_t j = k;
    // Fill glyph buffer
    while (j < font.bytesPerGlyph)
    {
      data = font.readGlyphByte(glyphIndex, j);

      if (reverse)
      {
        data = flipBits(data);
      }

      buffer[index] = data;
      j = j+font.heightPages;
      index++;
    }

    setPageColumn(page+k, column);

    // The current content length is the index
    if( !m_i2c.write(buffer, index) )
    {
      return -14;
    }
  }

  return 0;
}

/*
  Draws a null terminated string
*/
int SH1106_monoDisplay::drawText(uint8_t column, uint8_t page, const char* text, const AsciiFontView& font, bool outline)
{ 
  if (text == nullptr)
  {
    return -1;
  }

  int result = 0;

  uint8_t outlineBorder = 0x00;

  if (outline)
  {
    outlineBorder = 0xFF;
  }

  if (column > 0)
  {
    // Draw start vertical line
    for (uint8_t k = 0; k < font.heightPages; k++)
    { 
      setPageColumn(page+k, column-1);
      writeRamDataByte(outlineBorder);
    }
  }

  for(size_t i = 0; text[i] != '\0'; i++ )     // Draw every character from text
  {
    result = drawCharacter(column, page, text[i], font, outline);

    if(result < 0)
    {
      break;
    }

    // widthColumns is the total glyph byte count across all pages.
    column += font.widthColumns;
  }

  return result;
}

/*
max_digits is the max number of digits to be displayed, including leading zeros
Negative values use one position for the minus sign. 
Higher-order digits are dropped if the magnitude does not fit.
ex: nr = 23, nr_of_digits = 4 -> 0023
ex: nr = 1234, nr_of_digits = 2 -> 34
*/
int SH1106_monoDisplay::drawNumber(uint8_t column, uint8_t page, int number, const uint8_t max_digits, const AsciiFontView& font, bool outline)
{
  char digitsBuffer[max_digits];
  uint8_t length = max_digits;
  int8_t index = 0;

  int result = 0;

  if (number < 0)
  {
    number *=-1;
    digitsBuffer[max_digits-1] = '-';
    length = max_digits-1;
  }

  // Fill buffer from LSD to MSD with the corresponding ascii character
  // If length is greater, leading zeros are automatically added since 0 % 10 = 0
  while(index < length)
  {
    digitsBuffer[index] = static_cast<char>(number % 10) + '0'; 
    number = number / 10;
    index++;
  }

  uint8_t outlineBorder = 0x00;

  if (outline)
  {
    outlineBorder = 0xFF;
  }

  if (column > 0)
  {
    // Draw start vertical line
    for (uint8_t k = 0; k < font.heightPages; k++)
    { 
      setPageColumn(page+k, column-1);
      writeRamDataByte(outlineBorder);
    }
  }

  setPageColumn(page, column);

  index = max_digits-1;

  // Draw every digit from the buffer in reverse order
  while(index >= 0)
  {
    result = drawCharacter( column, page, digitsBuffer[index], font, outline);
    if(result < 0)
    {
      break;
    }

    // widthColumns is the total glyph byte count across all pages.
    column += font.widthColumns;
    index--;
  }

  if (column < MAX_DISPLAY_COLUMNS)
  {
    // Draw end vertical line
    for (uint8_t k = 0; k < font.heightPages; k++)
    { 
      setPageColumn(page+k, column);
      writeRamDataByte(outlineBorder);
    }
  }

  return result;
}

/*
MAX 4 decimals
nr_of_digits is the max number of digits for the integer part, including leading zeros
ex: nr = 23.245, number_of_decimals = 2, nr_of_digits = 4 -> 0023.24
*/
int SH1106_monoDisplay::drawFloatNumber(uint8_t column, uint8_t page, float number, const uint8_t int_nr_of_digits, uint8_t nr_of_decimals, const AsciiFontView& font, bool outline)
{
  if (nr_of_decimals > 4)
  {
    nr_of_decimals = 4;
  }

  int result = 0;

  if (column + (int_nr_of_digits + nr_of_decimals)*font.widthColumns)
  {

  }

  const uint16_t decimal_multiplier[4] = {10, 100, 1000, 10000};

  int16_t integer_part = static_cast<int16_t>(number);
  number = (number-integer_part)*decimal_multiplier[nr_of_decimals-1];

  if(number < 0.0)
  {
    number = -number;
  }

  uint16_t decimal_part = static_cast<uint16_t>(number+0.5f);

  if (outline)
  {
    // Draw start vertical line
    for (uint8_t k = 0; k < font.heightPages; k++)
    { 
      setPageColumn(page+k, column-1);
      writeRamDataByte(0xFF);
    }
  }

  result = drawNumber(column, page, integer_part, int_nr_of_digits, font, outline);

  if (result < 0)
  {
    return result;
  }

  uint8_t columnOffset = column+int_nr_of_digits*font.widthColumns;

  // Draw '.'
  result = drawCharacter(columnOffset, page, '.', font, outline);

  if (result < 0)
  {
    return result;
  }

  columnOffset += font.widthColumns; 

  result = drawNumber(columnOffset, page, decimal_part, nr_of_decimals, font, outline);

  if (outline)
  {
    // Draw end vertical line
    for (uint8_t k = 0; k < font.heightPages; k++)
    { 
      setPageColumn(page+k, column);
      writeRamDataByte(0xFF);
    }
  }

  return result;
}

// --------------------------------------- DRAWING -------------------------------------------------------

/*
Draw a pixel at the exact (x,y) position
(0,0) position is at the top left
*/
void SH1106_monoDisplay::drawPixel(uint8_t x, uint8_t y)
{
  uint8_t page = y/8;
  uint8_t pixel_page_pos = y%8;

  setPageColumn(page, x);
  startReadCommand();

  size_t nb_bytes_read = readRamData(page, x, 1);

  endReadCommand();

  if (nb_bytes_read >=1)
  {
    writeRamDataByte((0x01<<pixel_page_pos)|m_readBuffer[0]);
  }
  // TODO Update errno code in case of failure?
}

/*
Draw a progress bar with the specified delay
*/
int SH1106_monoDisplay::drawBar(uint8_t column, uint8_t page, uint32_t delay_ms, uint8_t length, uint8_t sizePages)
{
  int error = 0;

  if((column + length) > MAX_DISPLAY_COLUMNS)
  {
    length = MAX_DISPLAY_COLUMNS;
    error = -2;
  }

  if((page+sizePages) > MAX_DISPLAY_PAGES)
  {
    sizePages = MAX_DISPLAY_PAGES;
    error = -3;
  }

  for(uint8_t i=0; i<length; i++)
  {
    for(uint8_t j=0; j<sizePages; j++)
    {
      setPageColumn(page+j, column+i);
      writeRamDataByte(0xFF);
    }
    m_time.waitMs(delay_ms);
  }

  return error;
}

/*
TODO Optimize with a single buffer
*/
void SH1106_monoDisplay::drawImage(uint8_t col, uint8_t page, uint8_t width, uint8_t height, const uint8_t* img )
{
  // height is in bytes 
  // width is in bits
  uint8_t i=0;

  for(uint8_t w=0; w<width ; w++)
  {
    for(uint8_t h =0; h<height ; h++)
    {
      setPageColumn(page-h, col+w);
      writeRamDataByte(0x00); 

      setPageColumn(page-h, col+w);
      writeRamDataByte(img[i]);
      i++;
     }
  }
}


void SH1106_monoDisplay::drawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1)
{
  // bresenham algorithm
  // works for vertical and horizontal and less than 45 -> m < 1
  // to be improved
  uint8_t delta_x, delta_y, slope_x, slope_y, e2, err;
  delta_x = abs(x1 - x0);
  delta_y = abs(y1 - y0);

  if (x0 < x1) slope_x = 1; else slope_x = -1;
  if (y0 < y1) slope_y = 1; else slope_y = -1;
  err = delta_x - delta_y;

  while(1)
  {
    drawPixel(x0,y0);
    if (x0==x1 && y0==y1) return;
    e2 = err<<1;
    if (e2 > -delta_y){ err = err - delta_y; x0 = x0 + slope_x;}
    if (e2 < delta_x) { err = err + delta_x; y0 = y0 + slope_y;}
  }
}

/*
Flip the bits of a decimal number. Ex 00110011 -> 11001100
*/
uint8_t SH1106_monoDisplay::flipBits(uint8_t number)
{
  size_t number_bytes = sizeof(uint8_t)*8;
	uint8_t flipped_number = 0, pos = 0;
  
	while (number_bytes > 0)
  {
		flipped_number += ((number ^ 1) & 0x01) << pos;
    pos++;
		number >>= 1;
		number_bytes--;
 	}
	return flipped_number;
}

bool SH1106_monoDisplay::isFontValid(const AsciiFontView& font)
{
  if (font.data == nullptr ||
      font.glyphCount == 0 ||
      font.bytesPerGlyph == 0 ||
      font.widthColumns == 0 ||
      font.heightPages == 0)
  {
    return false;
  }

  if (font.widthColumns > MAX_DISPLAY_COLUMNS || font.heightPages > MAX_DISPLAY_PAGES)
  {
    return false;
  }

  return font.bytesPerGlyph == static_cast<size_t>(font.widthColumns * font.heightPages);
}

} // namespace SH1106
