#include "LocalNetwork.h"
#include <ESPmDNS.h>
#include <WiFi.h>

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Copy secrets.example.h to secrets.h and set your Wi-Fi credentials."
#endif

namespace {
constexpr char Hostname[] = "airpurifier";
constexpr uint32_t RetryMs = 15000;
}

void LocalNetwork::begin() {
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(Hostname);
  WiFi.setAutoReconnect(false);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  lastAttempt_ = millis();
  Serial.println("Simulation started. Connecting to Wi-Fi.");
}

bool LocalNetwork::update(uint32_t now) {
  if (WiFi.status() == WL_CONNECTED) {
    const IPAddress currentAddress = WiFi.localIP();
    if (!connected_ || currentAddress != address_) {
      connected_ = true;
      address_ = currentAddress;
      if (mdnsStarted_) {
        MDNS.end();
        mdnsStarted_ = false;
      }
      Serial.print("Dashboard IP: ");
      Serial.println(address_);
      lastAttempt_ = now - RetryMs;
    }
    if (!mdnsStarted_ && now - lastAttempt_ >= RetryMs) {
      lastAttempt_ = now;
      mdnsStarted_ = MDNS.begin(Hostname);
      if (mdnsStarted_) {
        MDNS.addService("http", "tcp", 80);
        Serial.println("http://airpurifier.local");
      }
    }
    return true;
  }

  if (connected_) {
    connected_ = false;
    if (mdnsStarted_) {
      MDNS.end();
      mdnsStarted_ = false;
    }
    Serial.println("Wi-Fi disconnected.");
    lastAttempt_ = now - RetryMs;
  }
  if (now - lastAttempt_ >= RetryMs) {
    lastAttempt_ = now;
    WiFi.reconnect();
  }
  return false;
}
