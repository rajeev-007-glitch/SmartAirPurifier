#include "Purifier.h"
#include <cmath>

void Purifier::begin(uint32_t now) {
  lastSample_ = now;
  sample();
}

void Purifier::update(uint32_t now) {
  const uint32_t elapsed = now - lastSample_;
  if (elapsed < SampleIntervalMs) return;

  const uint32_t intervals = elapsed / SampleIntervalMs;
  lastSample_ += intervals * SampleIntervalMs;
  tick_ += intervals;
  sample();
  const float target = 26.5f * duty();
  rpm_ += (target - rpm_) * (1.0f - std::pow(0.25f, intervals));
  if (target == 0 && rpm_ < 1) rpm_ = 0;
}

void Purifier::sample() {
  const float phase = static_cast<float>(tick_ % 1200) * 0.06283185f;
  const float pm25 = 26.0f + 17.0f * std::sin(phase) + 4.0f * std::sin(4 * phase);
  samples_[next_] = {tick_, pm25 * 0.62f, pm25, pm25 * 1.38f + 2.0f,
                     23.5f + 1.1f * std::sin(phase / 3),
                     49.0f + 5.0f * std::cos(phase / 4)};
  next_ = (next_ + 1) % HistoryCapacity;
  if (count_ < HistoryCapacity) ++count_;
}

const Sample& Purifier::historyAt(size_t index) const {
  return samples_[(next_ + HistoryCapacity - count_ + index) % HistoryCapacity];
}

void Purifier::setSettings(FanSettings settings) {
  settings_ = settings;
}

unsigned Purifier::duty() const {
  if (!settings_.power) return 0;
  if (!settings_.automatic) return settings_.manualPercent;

  const float pm25 = latest().pm25;
  if (pm25 < 12) return 25;
  if (pm25 < 25) return 45;
  if (pm25 < 40) return 70;
  return 100;
}
