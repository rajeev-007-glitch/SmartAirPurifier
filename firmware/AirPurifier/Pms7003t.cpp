#include "Pms7003t.h"
#include <string.h>

namespace {
constexpr uint8_t SyncFirst = 0x42;
constexpr uint8_t SyncSecond = 0x4D;
}

bool Pms7003t::push(uint8_t byte, Sample& sample) {
  if (used_ == 0 && byte != SyncFirst) return false;
  if (used_ == 1 && byte != SyncSecond) {
    used_ = byte == SyncFirst ? 1 : 0;
    return false;
  }
  frame_[used_++] = byte;
  if (used_ == 4 && word(2) != FrameSize - 4) {
    resync();
    return false;
  }
  if (used_ != FrameSize) return false;

  uint16_t checksum = 0;
  for (size_t i = 0; i < FrameSize - 2; ++i) checksum += frame_[i];
  if (checksum != word(FrameSize - 2)) {
    resync();
    return false;
  }
  used_ = 0;
  if (frame_[29] != 0) return false;

  // Atmospheric concentrations and the T model's two climate fields.
  sample = {0, float(word(10)), float(word(12)), float(word(14)),
            static_cast<int16_t>(word(24)) / 10.0f, static_cast<int16_t>(word(26)) / 10.0f};
  return true;
}

void Pms7003t::resync() {
  for (size_t start = 1; start + 1 < used_; ++start) {
    const size_t remaining = used_ - start;
    if (frame_[start] == SyncFirst && frame_[start + 1] == SyncSecond &&
        (remaining < 4 || word(start + 2) == FrameSize - 4)) {
      memmove(frame_, frame_ + start, remaining);
      used_ = remaining;
      return;
    }
  }
  used_ = frame_[used_ - 1] == SyncFirst ? 1 : 0;
  if (used_) frame_[0] = SyncFirst;
}

uint16_t Pms7003t::word(size_t offset) const {
  return (static_cast<uint16_t>(frame_[offset]) << 8) | frame_[offset + 1];
}
