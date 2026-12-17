#ifndef ArduionI2c_h
#define ArduionI2c_h

#include <I2cInterface.h>


class ArduinoI2c : public I2cInterface
{
public:
    ArduinoI2c(uint8_t device_address, int sda = -1, int scl = -1);

    bool write(const uint8_t* buffer, uint8_t length) override;

    size_t read(uint8_t* buffer, uint8_t length) override;
};

#endif // ArduionI2c_h