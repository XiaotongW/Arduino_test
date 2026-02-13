WIFI helper headers
====================

This folder contains a small, platform-agnostic WiFi interface and a mock
implementation for testing on platforms without WiFi hardware.

Files:
- `WiFiInterface.h` — abstract `WIFI::WiFiInterface` and types
- `MockWiFi.h` — simple mock adapter that simulates a connect after timeout
- `WiFiManager.h` — helper that wraps an interface to start/stop and query status

Usage example (mock):
```cpp
#include "WIFI/WiFiManager.h"
#include "WIFI/MockWiFi.h"

WIFI::MockWiFi mock;
WIFI::WiFiManager manager(&mock);

void setup() {
  WIFI::Config cfg{ "MySSID", "MyPass", 1000 };
  manager.connect(cfg);
}

void loop() {
  mock.tick(); // advance mock state
  manager.tick();
}
```

For real platforms implement `WIFI::WiFiInterface` using the native WiFi stack
(ESP32, ESP8266, etc.) and pass an instance to `WiFiManager`.
