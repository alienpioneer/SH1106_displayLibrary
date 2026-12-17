#ifndef ArduinoDelay_h
#define ArduinoDelay_h

#include <Arduino.h>
#include "TimeInterface.h"

class ArduinoDelay : public TimeInterface 
{
public:
  void waitMs(uint32_t ms) override { ::delay(ms); }
};

#endif // ArduinoDelay_h