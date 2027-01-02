#ifndef ArduionI2c_h
#define ArduionI2c_h

#include "I2cInterface.h"

namespace SH1106
{

class ArduinoI2c : public I2cInterface
{
public:
    ArduinoI2c(uint8_t device_address, uint32_t clockSpeed = 400000, int sda = -1, int scl = -1);

    bool write(const uint8_t* buffer, uint8_t length) override;

    size_t read(uint8_t* buffer, uint8_t length) override;
};

} // namespace SH1106


#endif // ArduionI2c_h