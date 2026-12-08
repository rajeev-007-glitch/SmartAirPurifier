#include "FanTachometer.h"

#if AIR_PURIFIER_BENCH
void FanTachometer::begin(uint32_t now) {
  lastSample_ = now;
  pinMode(BenchConfig::FanTachPin, INPUT_PULLUP);
  attachInterruptArg(BenchConfig::FanTachPin, onPulse, this, FALLING);
}

void FanTachometer::update(uint32_t now) {
  const uint32_t elapsed = now - lastSample_;
  if (!elapsed) return;

  portENTER_CRITICAL(&lock_);
  const uint32_t pulses = pulses_;
  pulses_ = 0;
  portEXIT_CRITICAL(&lock_);

  const uint64_t divisor = static_cast<uint64_t>(elapsed) * BenchConfig::FanPulsesPerRevolution;
  rpm_ = (static_cast<uint64_t>(pulses) * 60000 + divisor / 2) / divisor;
  lastSample_ = now;
  sampled_ = true;
}

void ARDUINO_ISR_ATTR FanTachometer::onPulse(void* context) {
  auto* tach = static_cast<FanTachometer*>(context);
  portENTER_CRITICAL_ISR(&tach->lock_);
  tach->pulses_ += 1;
  portEXIT_CRITICAL_ISR(&tach->lock_);
}
#endif
