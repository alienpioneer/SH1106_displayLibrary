#ifndef TimeInterface_h
#define TimeInterface_h

#include <stdint.h>

namespace SH1106
{

class TimeInterface 
{
public:

  virtual ~TimeInterface() = default;

  virtual void waitMs(uint32_t ms) = 0;
};

} // namespace SH1106

#endif // TimeInterface_h