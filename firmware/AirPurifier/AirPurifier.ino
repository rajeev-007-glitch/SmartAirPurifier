#include "LocalNetwork.h"
#include "Purifier.h"
#include "WebInterface.h"

Purifier purifier;
LocalNetwork network;
WebInterface web(purifier);

void setup() {
  Serial.begin(115200);
  purifier.begin(millis());
  network.begin();
  web.begin();
}

void loop() {
  const uint32_t now = millis();
  purifier.update(now);
  if (network.update(now)) {
    web.handleClient();
  }
  delay(2);
}
