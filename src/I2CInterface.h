#ifndef I2cInterface_h
#define I2cInterface_h

#include <stddef.h>
#include <stdint.h>

class I2cInterface 
{
public:
    I2cInterface(uint8_t address, uint8_t max_buffer_size = 32) : m_address{address}, MAX_BUFFER_SIZE{max_buffer_size}{};
    virtual ~I2cInterface() = default;
    
    virtual bool write(const uint8_t* buffer, uint8_t length) = 0;
    virtual size_t read(uint8_t* buffer, uint8_t length) = 0;

    const uint8_t getBufferSize(){return MAX_BUFFER_SIZE;};
    
protected:
    uint8_t m_address{};
    const uint8_t MAX_BUFFER_SIZE;
};

#endif //I2cInterface