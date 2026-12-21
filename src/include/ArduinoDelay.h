#ifndef ArduinoDelay_h
#define ArduinoDelay_h

#include <Arduino.h>
#include "TimeInterface.h"

namespace SH1106
{

class ArduinoDelay : public TimeInterface 
{
public:
  void waitMs(uint32_t ms) override { ::delay(ms); }
};

} // namespace SH1106

#endif // ArduinoDelay_h