#pragma once

#include "Module.h"

/**
 * Base class for actuator modules (motors, servos, relays, etc.)
 */
class ActuatorModule : public Module {
  public:
    virtual ~ActuatorModule() = default;

    const char* getType() const override { return "actuator"; }

    // Actuator-specific interface
    virtual void setValue(float value) = 0;
    virtual float getValue() const = 0;
    virtual float getMinValue() const { return 0.0f; }
    virtual float getMaxValue() const { return 100.0f; }
};
