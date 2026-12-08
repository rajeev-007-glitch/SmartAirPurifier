#pragma once
#include <stdint.h>

// Set to 1 at compile time for the wired bench build.
#ifndef AIR_PURIFIER_BENCH
#define AIR_PURIFIER_BENCH 0
#endif

namespace BenchConfig {
constexpr uint8_t FanPwmPin = 25;
constexpr uint8_t SensorRxPin = 26;
constexpr uint8_t FanTachPin = 27;
// Initial setting from the 4-wire PWM fan specification. Check on the bench.
constexpr uint8_t FanPulsesPerRevolution = 2;
constexpr uint8_t FanMinimumRunningPercent = 5;
constexpr uint32_t FanFrequencyHz = 25000;
constexpr uint8_t FanResolutionBits = 8;

// The NPN pulls the fan input low when the ESP32 output is high.
constexpr unsigned fanOutputDuty(unsigned fanPercent) {
  constexpr unsigned MaxDuty = (1u << FanResolutionBits) - 1;
  return ((100 - fanPercent) * MaxDuty + 50) / 100;
}
}
