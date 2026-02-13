#pragma once

#include "WiFiInterface.h"

namespace WIFI {

// Helper that manages a WiFiInterface instance: begin/connect/disconnect and
// exposes a simple non-blocking update API. The manager itself does not own
// the interface pointer.
class WiFiManager {
public:
  explicit WiFiManager(WiFiInterface *iface = nullptr) : _iface(iface) {}

  void setInterface(WiFiInterface *iface) { _iface = iface; }

  // Start a connection attempt with provided config. Returns true if started.
  bool connect(const Config &cfg) {
    if (!_iface) {
      return false;
    }
    _cfg = cfg;
    _connecting = _iface->begin(_cfg);
    return _connecting;
  }

  void disconnect() {
    if (_iface) {
      _iface->end();
    }
    _connecting = false;
  }

  Status status() const {
    return _iface ? _iface->status() : Status::DISCONNECTED;
  }

  bool isConnected() const {
    return _iface && _iface->isConnected();
  }

  // Non-blocking tick: if the underlying interface provides a tick method
  // (like MockWiFi), caller should call it separately. This method can be
  // used to implement manager-level timeouts or retries in the future.
  void tick() {
    // currently no-op; kept for future extension
  }

  // Convenience: return IP if available
  String localIP() const {
    return _iface ? _iface->localIP() : String();
  }

private:
  WiFiInterface *_iface = nullptr;
  Config _cfg;
  bool _connecting = false;
};

} // namespace WIFI
