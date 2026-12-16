#ifndef TimeInterface_h
#define TimeInterface_h

#include <stdint.h>

class TimeInterface 
{
public:

  virtual ~TimeInterface() = default;

  virtual void waitMs(uint32_t ms) = 0;
};

#endif // TimeInterface_h