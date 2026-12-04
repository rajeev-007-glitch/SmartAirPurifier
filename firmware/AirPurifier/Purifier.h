#pragma once
#include <stddef.h>
#include <stdint.h>

struct Sample {
  uint32_t tick;
  float pm1, pm25, pm10;
  float temperature, humidity;
};

struct FanSettings {
  bool power = true;
  bool automatic = true;
  uint8_t manualPercent = 50;
};

class Purifier {
 public:
  static constexpr uint32_t SampleIntervalMs = 2000;
  static constexpr size_t HistoryCapacity = 150;

  void begin(uint32_t now);
  void update(uint32_t now);
  size_t historySize() const { return count_; }
  const Sample& historyAt(size_t index) const;
  const Sample& latest() const { return historyAt(count_ - 1); }
  FanSettings settings() const { return settings_; }
  void setSettings(FanSettings settings);
  unsigned duty() const;
  unsigned rpm() const { return static_cast<unsigned>(rpm_ + 0.5f); }

 private:
  void sample();
  FanSettings settings_;
  Sample samples_[HistoryCapacity]{};
  size_t next_ = 0;
  size_t count_ = 0;
  uint32_t lastSample_ = 0;
  uint32_t tick_ = 0;
  float rpm_ = 0;
};
