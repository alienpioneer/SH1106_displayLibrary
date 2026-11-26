#include "SH1106_monoDisplay.h"

SH1106_monoDisplay::SH1106_monoDisplay(byte DEV_ADDR)
  : m_address{DEV_ADDR}
{
  Wire.begin();
#ifdef MSP430
  Wire.setModule(0);
#endif
  // Set i2c cloack from the default 100KHz to 400 kHz
  Wire.setClock(400000); 
  Wire.begin();
}


#ifdef WEMOS
SH1106_monoDisplay::SH1106_monoDisplay(byte DEV_ADDR, uint8_t sda, uint8_t scl)
  : m_address{DEV_ADDR}
{
  Wire.begin(sda,scl);
}
#endif


void SH1106_monoDisplay::setDC_DC()
{
  // 1. Turn display off and enable the charge pump
  Wire.beginTransmission(m_address);  
  Wire.write(0x00);      // Co=0: All following bytes in this transmission are commands
  Wire.write(0xAE);      // Display OFF
  Wire.write(0xAD);      // DC-DC Control Mode
  Wire.write(0x8B);      // Pump ON 
  Wire.endTransmission(); // Flushes the buffer and executes the I2C transaction

  // Allow the hardware charge pump voltage to stabilize
  delay(20);

  clearScreen();

  // 2. Turn the display on
  Wire.beginTransmission(m_address);
  Wire.write(0x00);      // Co=0: Command stream
  Wire.write(0xAF);      // Display ON
  Wire.endTransmission(); // Execute the I2C transaction

  delay(100); // necessary according to the docs
}

void SH1106_monoDisplay::setReverseDisplay(bool reverse)
{
  if (reverse == true)
    sendCommand(0xA5);
  else
    sendCommand(0xA4);
}

void SH1106_monoDisplay::setDisplayOff(bool off)
{
  if (off == true)
    sendCommand(0xAE);     // display off
  else
    sendCommand(0xAF);     // display on
}

void SH1106_monoDisplay::flipHorizontal(bool remap)
{
  if (remap == true)
  {
    sendCommand(0xA1);  //setSegmentRemap
  }
  else
  {
    sendCommand(0xA0);
  }
}

void SH1106_monoDisplay::flipVertical(bool flip)
{ 
  if (flip == true)
  {
    sendCommand(0xC8);   //setSegmentRemap reverse
  }
  else
  {
    sendCommand(0xC0);
  }
}

void SH1106_monoDisplay::blinkDisplay(uint8_t del1ms, uint8_t del2ms)
{
  setDisplayOff(true);
  delay(del1ms);
  setDisplayOff(false);
  delay(del2ms);
}

void SH1106_monoDisplay::setPageAddress(uint8_t page)
{
  if (page >= MAX_PAGES)
  {
    return;
  }

  Wire.beginTransmission(m_address);
  Wire.write(0x00);
  Wire.write(0xB0+page);
  Wire.endTransmission();

}

void SH1106_monoDisplay::setColumnAddress(uint8_t col)
{
  uint8_t col_LOW = static_cast<uint8_t>(col&0x0F);
  uint8_t col_HIGH = static_cast<uint8_t>(((col>>4)&0x0F) + 0x10);

  Wire.beginTransmission(m_address);        // send column
  Wire.write(0x00);
  Wire.write(col_LOW);
  Wire.write(col_HIGH);
  Wire.endTransmission();
}

void SH1106_monoDisplay::setPageColumn(uint8_t page, uint8_t column)
{
  if (page >= MAX_PAGES)
  {
    return;
  }

  uint8_t col_LOW = static_cast<uint8_t>(column & 0x0F);
  uint8_t col_HIGH = static_cast<uint8_t>(((column>>4) & 0x0F) + 0x10);

  Wire.beginTransmission(m_address); 

  Wire.write(0x00);       
  Wire.write(0xB0+page); // send page
  Wire.write(col_LOW);  // send column low
  Wire.write(col_HIGH);

  Wire.endTransmission();
}

void SH1106_monoDisplay::writeRamByte(byte data){
  Wire.beginTransmission(m_address);  
  Wire.write(0x40);
  Wire.write(data);
  Wire.endTransmission();
}

/*
Sends a single command byte
*/
void SH1106_monoDisplay::sendCommand(byte command)
{  
  //sends single command                
  Wire.beginTransmission(m_address);      
  Wire.write(0x00);
  Wire.write(command);
  Wire.endTransmission();
}

/*
TODO take into account the 32 bytes buffer for Wire library
*/
size_t SH1106_monoDisplay::readRamData(uint8_t page, uint8_t column, uint8_t* buffer, size_t length)
{
  if (length >= MAX_LINES*MAX_PAGES)
  {
    return 0;
  }

  size_t bytesRead = 0;
  setPageColumn(page, column);

  Wire.beginTransmission(m_address);  
  Wire.write(0x40);                   //01000000 - ram opperation command
  Wire.endTransmission();
  Wire.requestFrom(m_address, length);

  while (Wire.available())
  {
    buffer[bytesRead] = Wire.read(); // read one byte
    bytesRead++;
  }

  Wire.endTransmission();
  return bytesRead;
}

/* - enter read modify mode - only write commands are incremental
    - must be followed by end read modify command
    - usual operation:
            - set address;
            - startReadModify();
        ->   - dummy read;
      |     - read;
        ---  - write;
            - endReadModify();
*/
void SH1106_monoDisplay::startReadModify(){

  sendCommand(0xE0);
}

void SH1106_monoDisplay::endReadModify(){
  sendCommand(0xEE);
}

/*
Write a pixel at the exact (x,y) position,
(0,0) position is at the top left
*/
void SH1106_monoDisplay::writePixel(uint8_t x, uint8_t y)
{
  byte ram_data;
  uint8_t page = y/8;
  uint8_t pixel_page_pos = y%8;
  setPageAddress(page);
  setColumnAddress(x);
  startReadModify();
  uint8_t data;
  readRamData(page, x, &data, 1);              // dummy read
  ram_data = readRamData(page, x, &data, 1);
  writeRamByte((0x01<<pixel_page_pos)|ram_data);
  endReadModify();
}

void SH1106_monoDisplay::clearScreen()
{
  for(uint8_t i = 0; i < MAX_PAGES; i++)
  {
    clearPage(0, i);
  }
}


void SH1106_monoDisplay::clearPage(uint8_t column, uint8_t page)
{
  setPageColumn(page, column);

  uint8_t bytesToWrite = MAX_LINES-column;
  uint8_t WIRE_PAYLOAD_SIZE = 30;
  uint8_t chunkSize;

  while (bytesToWrite)
  {
    chunkSize = bytesToWrite > WIRE_PAYLOAD_SIZE ? WIRE_PAYLOAD_SIZE : bytesToWrite;

    Wire.beginTransmission(m_address);  
    Wire.write(0x40);

    for(uint8_t i=0; i < chunkSize; i++)
    { 
      Wire.write(0x00);
    }

    Wire.endTransmission();
    bytesToWrite -= chunkSize;
  }

  // for(uint8_t j=column; j<LINES; j++)
  // {
  //   writeRamByte(0x00);
  // }
}

void SH1106_monoDisplay::clearRow(int8_t column, uint8_t page, uint8_t len)
{
  //clears one page row from the coordinated for the specified length
  setPageColumn(page, column);

  for(uint8_t j=column;j<column+len;j++)
  {
    writeRamByte(0x00);
  }
}

void SH1106_monoDisplay::drawBar(uint8_t page, uint8_t col, uint8_t offset, uint8_t len, int del )
{
  // draw a progress bar with the specified delay
  
  setPageColumn(page, col+offset);

  for(uint8_t j=0;j<len;j++)
  {
    writeRamByte(0xFF);
    delay(del);
  }
}

void SH1106_monoDisplay::drawBar16(uint8_t page, uint8_t col, uint8_t len, int del )
{
  // draw a progress bar on two pages (rows) with the specified delay
  
  setPageAddress(page);
  setColumnAddress(col);

  for(uint8_t j=0;j<len;j++)
  {
    setPageAddress(page);
    setColumnAddress(col);
    writeRamByte(0xFF);
    setPageAddress(page+1);
    setColumnAddress(col);
    writeRamByte(0xFF);
    col++;
    delay(del);
  }
}

void SH1106_monoDisplay::drawText(uint8_t col, uint8_t page, String text)
{
  uint8_t maxLen = text.length();       //drop end line character - \0
  //clearPage(page,col);
  setPageAddress(page);
  setColumnAddress(col);

  for(uint8_t i=0;i<maxLen;i++ )
  {
    for(uint8_t j =0;j<5;j++)
    {
      uint8_t info = pgm_read_word_near(&(Terminal6x8[int(text[i])-32][j]));
      writeRamByte(info);    
    }
  }
}

void SH1106_monoDisplay::drawTextWithOutline(uint8_t col, uint8_t page, String text, bool reverse)
{
  uint8_t maxLen = text.length();       //drop end line character - \0
  //clearPage(page,col);
  setPageAddress(page);

  if (reverse)
  {
    setColumnAddress(col-1);
    writeRamByte(0xFF);
  }
  else
  {
    setColumnAddress(col-1);
    writeRamByte(0x00);
    setColumnAddress(col);
  }

  for(uint8_t i=0;i<maxLen;i++ )
  {
    for(uint8_t j =0;j<5;j++)
    {
      uint8_t data = pgm_read_word_near(&(Terminal6x8[int(text[i])-32][j]));
      if (reverse)
      {
        data = flipBits(data);
      }
        
      writeRamByte(data);    
    }
  }

  if (reverse)
  {
    writeRamByte(0xFF);
  }
  else
  {
    writeRamByte(0x00);
  }
    
}

void SH1106_monoDisplay::drawText16(uint8_t col, uint8_t page, String text)
{
  uint8_t maxLen = text.length();   //drop end line character - \0
  uint8_t i=0;
  uint8_t j=0;
  uint8_t l=0;

  //clearPage(page,col);
  //clearPage(page+1,col);

  setPageAddress(page);
  setColumnAddress(col);

  for(l=0;l<maxLen;l++)
  {
    i = uint8_t(text[l])-32;
    for(j =0;j<22;j=j+2)
    {
      setPageAddress(page);
      setColumnAddress(col);
      writeRamByte(pgm_read_word_near(&Terminal11x16[i][j]));
      setPageAddress(page+1);
      setColumnAddress(col);
      writeRamByte(pgm_read_word_near(&Terminal11x16[i][j+1]));
      col++;
    } 
  }
}

void SH1106_monoDisplay::drawImage(uint8_t col, uint8_t page, uint8_t width, uint8_t height,const byte* img )
{
  // height is in bytes 
  // width is in bits
  uint8_t i=0;

  for(uint8_t w=0; w<width ; w++)
  {
    for(uint8_t h =0; h<height ; h++)
    {
      setColumnAddress(col+w);
      setPageAddress(page-h);
      writeRamByte(0x00); 
      setColumnAddress(col+w);
      setPageAddress(page-h);
      writeRamByte(img[i]);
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
    writePixel(x0,y0);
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

void SH1106_monoDisplay::drawNumber(uint8_t column, uint8_t page, int number)
{
  // TODO
}