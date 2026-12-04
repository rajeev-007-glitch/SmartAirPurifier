#pragma once
#include <Arduino.h>

class LocalNetwork {
 public:
  void begin();
  bool update(uint32_t now);

 private:
  uint32_t lastAttempt_ = 0;
  bool connected_ = false;
  bool mdnsStarted_ = false;
  IPAddress address_;
};
