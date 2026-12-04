#pragma once
#include <WebServer.h>
#include "Purifier.h"

class WebInterface {
 public:
  explicit WebInterface(Purifier& purifier) : purifier_(purifier) {}
  void begin();
  void handleClient() { server_.handleClient(); }

 private:
  void sendState();
  void sendHistory();
  void updateFan();
  void sendJson(int status, const String& body);

  Purifier& purifier_;
  WebServer server_{80};
};
