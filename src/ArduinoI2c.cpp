#include "include/ArduinoI2c.h"
#include <Wire.h>

namespace SH1106
{

ArduinoI2c::ArduinoI2c(uint8_t device_address, uint32_t clockSpeed, int sda, int scl)
  : I2cInterface(device_address)
{
#ifdef MSP430
  Wire.setModule(0);
#endif

  // Set i2c cloack from the default 100KHz to 400 kHz
  Wire.setClock(clockSpeed);
  
#ifdef WEMOS
  Wire.begin(sda,scl);
#else
  Wire.begin();
#endif
}

bool ArduinoI2c::write(const uint8_t* buffer, uint8_t length)
{
  uint8_t bytesToWrite = length;
  uint8_t chunkSize = 0;

  // Count one byte for the address
  const uint8_t WIRE_PAYLOAD_SIZE = MAX_BUFFER_SIZE-1;
  uint8_t chunkStart = 0;

  while (bytesToWrite)
  {
    chunkSize = (bytesToWrite > WIRE_PAYLOAD_SIZE) ? WIRE_PAYLOAD_SIZE : bytesToWrite;

    // Open buffer and write address as the first byte
    Wire.beginTransmission(m_address);  

    for(uint8_t i = 0; i < chunkSize; i++)
    { 
      Wire.write(buffer[chunkStart+i]);
    }

    Wire.endTransmission();

    bytesToWrite -= chunkSize;
    chunkStart += chunkSize;
  }

  return true;
}

size_t ArduinoI2c::read(uint8_t* buffer, uint8_t length)
{
  // TODO
  // If length depasses max buffer , split the payload in chunks
  return 0;
}



// /*
// TODO take into account the 32 bytes buffer for Wire library
// */
// size_t SH1106_monoDisplay::readRamData(uint8_t page, uint8_t column, uint8_t* buffer, size_t length)
// {
//   if (length >= MAX_LINES*MAX_PAGES)
//   {
//     return 0;
//   }

//   size_t bytesRead = 0;
//   setPageColumn(page, column);

//   Wire.beginTransmission(m_address);  
//   Wire.write(0x40);                   //01000000 - ram opperation command
//   Wire.endTransmission();
//   Wire.requestFrom(m_address, length);

//   while (Wire.available())
//   {
//     buffer[bytesRead] = Wire.read(); // read one byte
//     bytesRead++;
//   }

//   Wire.endTransmission();
//   return bytesRead;
// }

} // namespace SH1106
