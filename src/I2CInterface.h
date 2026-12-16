#ifndef I2cInterface_h
#define I2cInterface_h

#include <stddef.h>
#include <stdint.h>

class I2cInterface 
{
public:
    I2cInterface(uint8_t address) : m_address{address}{};
    virtual ~I2cInterface() = default;
    
    virtual bool write(const uint8_t* buffer, size_t length) = 0;
    virtual size_t read(uint8_t* buffer, size_t length) = 0;
    
protected:
    uint8_t m_address{};
};

#endif //I2cInterface