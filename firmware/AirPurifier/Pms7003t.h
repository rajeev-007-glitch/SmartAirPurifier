#pragma once
#include <stddef.h>
#include <stdint.h>

struct Sample {
  uint32_t tick;
  float pm1, pm25, pm10;
  float temperature, humidity;
};

class Pms7003t {
 public:
  bool push(uint8_t byte, Sample& sample);

 private:
  void resync();
  uint16_t word(size_t offset) const;

  static constexpr size_t FrameSize = 32;
  uint8_t frame_[FrameSize]{};
  size_t used_ = 0;
};
