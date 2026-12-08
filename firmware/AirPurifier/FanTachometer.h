#pragma once
#include "BenchConfig.h"

#if AIR_PURIFIER_BENCH
#include <Arduino.h>

class FanTachometer {
 public:
  void begin(uint32_t now);
  void update(uint32_t now);
  bool sampled() const { return sampled_; }
  unsigned rpm() const { return rpm_; }

 private:
  static void ARDUINO_ISR_ATTR onPulse(void* context);

  portMUX_TYPE lock_ = portMUX_INITIALIZER_UNLOCKED;
  volatile uint32_t pulses_ = 0;
  uint32_t lastSample_ = 0;
  unsigned rpm_ = 0;
  bool sampled_ = false;
};
#endif
