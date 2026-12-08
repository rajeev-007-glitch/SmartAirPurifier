#pragma once
#include "BenchConfig.h"
#include "FanTachometer.h"
#include "Pms7003t.h"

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
  static constexpr bool Simulated = !AIR_PURIFIER_BENCH;
  bool setSettings(FanSettings settings);
  bool fanAvailable() const { return fanAvailable_; }
  bool sensorAvailable() const { return sensorAvailable_; }
  unsigned duty() const;
  unsigned rpm() const;
  bool rpmAvailable() const;

 private:
  void record(Sample sample);
  unsigned requestedDuty(const FanSettings& settings) const;
#if AIR_PURIFIER_BENCH
  bool applyDuty(unsigned percent);
  unsigned appliedDuty_ = 0;
  FanTachometer tach_;
  Pms7003t sensor_;
  Sample pending_{};
  uint32_t lastFrame_ = 0;
  bool newFrame_ = false;
#else
  void sampleSimulation();
  float rpm_ = 0;
#endif
  bool fanAvailable_ = Simulated;
  bool sensorAvailable_ = Simulated;
  FanSettings settings_;
  Sample samples_[HistoryCapacity]{};
  size_t next_ = 0;
  size_t count_ = 0;
  uint32_t lastSample_ = 0;
  uint32_t tick_ = 0;
};
