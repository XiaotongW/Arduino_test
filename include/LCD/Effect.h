#pragma once

// Forward declaration
class LCD;

/**
 * Abstract base class for LCD effects. Implementations should
 * provide begin/update/end. The update method should return true
 * while the effect should continue, or false to stop.
 */
class Effect {
  public:
    virtual ~Effect() = default;

    // Called once when the effect starts. Use this to initialize state.
    virtual void begin(LCD &lcd) {}

    // Called repeatedly. Return true to keep running, false to stop.
    virtual bool update(LCD &lcd, unsigned long now) = 0;

    // Called when the effect ends (either voluntarily or by stop()).
    virtual void end(LCD &lcd) {}
};
