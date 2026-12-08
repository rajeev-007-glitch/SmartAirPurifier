#include "Purifier.h"

#if AIR_PURIFIER_BENCH
#include <Arduino.h>
#else
#include <cmath>
#endif

void Purifier::begin(uint32_t now) {
  lastSample_ = now;
#if AIR_PURIFIER_BENCH
  const uint8_t pin = BenchConfig::FanPwmPin;
  if (ledcAttach(pin, BenchConfig::FanFrequencyHz, BenchConfig::FanResolutionBits)) {
    fanAvailable_ = ledcWrite(pin, BenchConfig::fanOutputDuty(0));
    if (!fanAvailable_) ledcDetach(pin);
  }
  if (!fanAvailable_) Serial.println("Fan PWM initialization failed.");
  Serial1.begin(9600, SERIAL_8N1, BenchConfig::SensorRxPin, -1);
  tach_.begin(millis());
#else
  sampleSimulation();
#endif
}

void Purifier::update(uint32_t now) {
#if AIR_PURIFIER_BENCH
  while (Serial1.available()) {
    const int byte = Serial1.read();
    if (byte < 0) break;
    if (sensor_.push(static_cast<uint8_t>(byte), pending_)) {
      lastFrame_ = now;
      newFrame_ = true;
    }
  }
  if (sensorAvailable_ && now - lastFrame_ >= 10000) sensorAvailable_ = false;
#endif
  const uint32_t elapsed = now - lastSample_;
  if (elapsed < SampleIntervalMs) return;

  const uint32_t intervals = elapsed / SampleIntervalMs;
  lastSample_ += intervals * SampleIntervalMs;
  tick_ += intervals;
#if AIR_PURIFIER_BENCH
  tach_.update(now);
  if (newFrame_ && now - lastFrame_ < 10000) {
    record(pending_);
    sensorAvailable_ = true;
    newFrame_ = false;
  }
  if (fanAvailable_ && settings_.automatic) applyDuty(requestedDuty(settings_));
#else
  sampleSimulation();
  const float target = 26.5f * duty();
  rpm_ += (target - rpm_) * (1.0f - std::pow(0.25f, intervals));
  if (target == 0 && rpm_ < 1) rpm_ = 0;
#endif
}

#if !AIR_PURIFIER_BENCH
void Purifier::sampleSimulation() {
  const float phase = static_cast<float>(tick_ % 1200) * 0.06283185f;
  const float pm25 = 26.0f + 17.0f * std::sin(phase) + 4.0f * std::sin(4 * phase);
  record({0, pm25 * 0.62f, pm25, pm25 * 1.38f + 2.0f,
          23.5f + 1.1f * std::sin(phase / 3), 49.0f + 5.0f * std::cos(phase / 4)});
}
#endif

void Purifier::record(Sample sample) {
  sample.tick = tick_;
  samples_[next_] = sample;
  next_ = (next_ + 1) % HistoryCapacity;
  if (count_ < HistoryCapacity) ++count_;
}

const Sample& Purifier::historyAt(size_t index) const {
  return samples_[(next_ + HistoryCapacity - count_ + index) % HistoryCapacity];
}

bool Purifier::setSettings(FanSettings settings) {
#if AIR_PURIFIER_BENCH
  if (!fanAvailable_ || !applyDuty(requestedDuty(settings))) return false;
#endif
  settings_ = settings;
  return true;
}

#if AIR_PURIFIER_BENCH
bool Purifier::applyDuty(unsigned percent) {
  if (percent == appliedDuty_) return true;
  if (!ledcWrite(BenchConfig::FanPwmPin, BenchConfig::fanOutputDuty(percent))) return false;
  appliedDuty_ = percent;
  return true;
}
#endif

unsigned Purifier::duty() const {
#if AIR_PURIFIER_BENCH
  return appliedDuty_;
#else
  return requestedDuty(settings_);
#endif
}

unsigned Purifier::requestedDuty(const FanSettings& settings) const {
  if (!settings.power) return 0;
  if (!settings.automatic) return settings.manualPercent;
  if (!sensorAvailable_ || !count_) return 0;

  const float pm25 = latest().pm25;
  if (pm25 < 12) return 25;
  if (pm25 < 25) return 45;
  if (pm25 < 40) return 70;
  return 100;
}

unsigned Purifier::rpm() const {
#if AIR_PURIFIER_BENCH
  return tach_.rpm();
#else
  return static_cast<unsigned>(rpm_ + 0.5f);
#endif
}

bool Purifier::rpmAvailable() const {
#if AIR_PURIFIER_BENCH
  // No pulses at a running duty could mean the fan is stopped or the lead is open.
  return tach_.sampled() && (tach_.rpm() > 0 ||
         (fanAvailable_ && duty() < BenchConfig::FanMinimumRunningPercent));
#else
  return true;
#endif
}
