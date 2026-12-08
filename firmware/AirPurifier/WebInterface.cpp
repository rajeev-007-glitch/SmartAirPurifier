#include "WebInterface.h"
#include "Dashboard.h"
#include <WiFi.h>

namespace {
void appendSample(String& json, const Sample& sample) {
  char buffer[144];
  snprintf(buffer, sizeof(buffer),
           "{\"tick\":%lu,\"pm1\":%.1f,\"pm25\":%.1f,\"pm10\":%.1f,"
           "\"temperature\":%.1f,\"humidity\":%.1f}",
           static_cast<unsigned long>(sample.tick), sample.pm1, sample.pm25,
           sample.pm10, sample.temperature, sample.humidity);
  json += buffer;
}

bool parsePercent(const String& input, uint8_t& result) {
  if (input.isEmpty() || input.length() > 3) return false;
  for (size_t i = 0; i < input.length(); ++i) {
    if (input[i] < '0' || input[i] > '9') return false;
  }
  const long value = input.toInt();
  if (value > 100) return false;
  result = static_cast<uint8_t>(value);
  return true;
}
}

void WebInterface::begin() {
  server_.on("/", HTTP_GET, [this] {
    server_.send_P(200, "text/html; charset=utf-8", Dashboard);
  });
  server_.on("/api/state", HTTP_GET, [this] { sendState(); });
  server_.on("/api/history", HTTP_GET, [this] { sendHistory(); });
  server_.on("/api/fan", HTTP_PUT, [this] { updateFan(); });
  server_.onNotFound([this] { sendJson(404, "{\"error\":\"Route not found\"}"); });
  server_.begin();
}

void WebInterface::sendJson(int status, const String& body) {
  server_.sendHeader("Cache-Control", "no-store");
  server_.send(status, "application/json", body);
}

void WebInterface::sendState() {
  String json = "{\"simulated\":";
  json += Purifier::Simulated ? "true" : "false";
  json += ",\"sampleIntervalMs\":2000,\"wifiConnected\":";
  json += WiFi.status() == WL_CONNECTED ? "true" : "false";
  json += ",\"sample\":";
  if (purifier_.sensorAvailable() && purifier_.historySize()) {
    appendSample(json, purifier_.latest());
  } else {
    json += "null";
  }

  const FanSettings settings = purifier_.settings();
  char fan[144];
  snprintf(fan, sizeof(fan),
           ",\"fan\":{\"power\":%s,\"mode\":\"%s\",\"manualPercent\":%u,"
           "\"duty\":%u,\"available\":%s,\"rpm\":", settings.power ? "true" : "false",
           settings.automatic ? "auto" : "manual",
           static_cast<unsigned>(settings.manualPercent), purifier_.duty(),
           purifier_.fanAvailable() ? "true" : "false");
  json += fan;
  if (purifier_.rpmAvailable()) json += purifier_.rpm();
  else json += "null";
  json += "}}";
  sendJson(200, json);
}

void WebInterface::sendHistory() {
  String json;
  if (!json.reserve(35 + 144 * purifier_.historySize())) {
    sendJson(503, "{\"error\":\"History temporarily unavailable\"}");
    return;
  }
  json = "{\"simulated\":";
  json += Purifier::Simulated ? "true" : "false";
  json += ",\"samples\":[";
  for (size_t i = 0; i < purifier_.historySize(); ++i) {
    if (i) json += ',';
    appendSample(json, purifier_.historyAt(i));
  }
  json += "]}";
  sendJson(200, json);
}

void WebInterface::updateFan() {
  const String power = server_.arg("power");
  const String mode = server_.arg("mode");
  FanSettings settings;
  if (server_.args() != 3 || (power != "on" && power != "off") ||
      (mode != "auto" && mode != "manual") ||
      !parsePercent(server_.arg("manualPercent"), settings.manualPercent)) {
    sendJson(400, "{\"error\":\"Expected power=on|off, mode=auto|manual and manualPercent=0..100\"}");
    return;
  }

  settings.power = power == "on";
  settings.automatic = mode == "auto";
  if (!purifier_.setSettings(settings)) {
    sendJson(503, "{\"error\":\"Fan PWM unavailable\"}");
    return;
  }
  sendState();
}
