#pragma once

#include "Module.h"

/**
 * Base class for display modules
 */
class DisplayModule : public Module {
  public:
    virtual ~DisplayModule() = default;

    const char* getType() const override { return "display"; }

    // Display-specific interface
    virtual void clear() = 0;
    virtual void print(const char* text) = 0;
    virtual void printAt(int x, int y, const char* text) = 0;
    virtual int getWidth() const = 0;
    virtual int getHeight() const = 0;
};
