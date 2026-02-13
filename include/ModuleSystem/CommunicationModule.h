#pragma once

#include "Module.h"

/**
 * Base class for communication modules (WiFi, Bluetooth, Serial, etc.)
 */
class CommunicationModule : public Module {
  public:
    virtual ~CommunicationModule() = default;

    const char* getType() const override { return "communication"; }

    // Communication-specific interface
    virtual bool connect() = 0;
    virtual void disconnect() = 0;
    virtual bool isConnected() const = 0;

    virtual size_t send(const uint8_t* data, size_t length) = 0;
    virtual size_t receive(uint8_t* buffer, size_t maxLength) = 0;
    virtual size_t available() const = 0;
};
