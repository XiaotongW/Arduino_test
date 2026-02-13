#pragma once

#include <Arduino.h>

/**
 * Base class for all modules in the system.
 * Each module has a lifecycle: init, update, cleanup
 */
class Module {
  protected:
    bool _enabled = true;

  public:
    virtual ~Module() = default;

    // Module lifecycle methods
    virtual void init() {}
    virtual void update() {}
    virtual void cleanup() {}

    // Module identification
    virtual const char* getName() const = 0;
    virtual const char* getType() const = 0;
    virtual const char* getVersion() const { return "1.0.0"; }

    // Module state
    virtual bool isEnabled() const { return _enabled; }
    virtual void enable() { _enabled = true; }
    virtual void disable() { _enabled = false; }

    // Configuration and data access
    virtual void setConfig(const char* key, const char* value) {}
    virtual const char* getConfig(const char* key) const { return nullptr; }

    // Module communication - send data to other modules
    virtual void sendData(const char* channel, const void* data, size_t size) {}
    virtual void receiveData(const char* channel, const void* data, size_t size) {}
};
