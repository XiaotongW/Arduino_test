#pragma once

#include <Arduino.h>
#include "Module.h"

/**
 * ModuleManager handles registration, lifecycle, and communication
 * between modules in the system.
 */
class ModuleManager {
  public:
    static const int MAX_MODULES = 16;

    ModuleManager() : _moduleCount(0) {}

    // Module registration
    bool registerModule(Module* module) {
      if (_moduleCount >= MAX_MODULES) {
        return false;
      }
      if (module == nullptr) {
        return false;
      }

      _modules[_moduleCount] = module;
      _moduleCount++;

      // Initialize the module
      module->init();

      return true;
    }

    // Module lookup
    Module* getModule(const char* name) {
      if (name == nullptr) {
        return nullptr;
      }

      for (int i = 0; i < _moduleCount; i++) {
        if (strcmp(_modules[i]->getName(), name) == 0) {
          return _modules[i];
        }
      }
      return nullptr;
    }

    Module* getModuleByType(const char* type) {
      if (type == nullptr) {
        return nullptr;
      }

      for (int i = 0; i < _moduleCount; i++) {
        if (strcmp(_modules[i]->getType(), type) == 0) {
          return _modules[i];
        }
      }
      return nullptr;
    }

    // Get all modules of a specific type
    int getModulesByType(const char* type, Module** outModules, int maxCount) {
      if (type == nullptr || outModules == nullptr) {
        return 0;
      }

      int count = 0;
      for (int i = 0; i < _moduleCount && count < maxCount; i++) {
        if (strcmp(_modules[i]->getType(), type) == 0) {
          outModules[count] = _modules[i];
          count++;
        }
      }
      return count;
    }

    // Lifecycle management
    void updateAll() {
      for (int i = 0; i < _moduleCount; i++) {
        if (_modules[i]->isEnabled()) {
          _modules[i]->update();
        }
      }
    }

    void cleanupAll() {
      for (int i = 0; i < _moduleCount; i++) {
        _modules[i]->cleanup();
      }
    }

    // Module communication
    void broadcast(const char* channel, const void* data, size_t size) {
      if (channel == nullptr) {
        return;
      }

      for (int i = 0; i < _moduleCount; i++) {
        if (_modules[i]->isEnabled()) {
          _modules[i]->receiveData(channel, data, size);
        }
      }
    }

    // Statistics
    int getModuleCount() const { return _moduleCount; }

    void listModules() {
      Serial.println("=== Registered Modules ===");
      for (int i = 0; i < _moduleCount; i++) {
        Serial.print(i);
        Serial.print(": ");
        Serial.print(_modules[i]->getName());
        Serial.print(" (");
        Serial.print(_modules[i]->getType());
        Serial.print(") v");
        Serial.print(_modules[i]->getVersion());
        Serial.print(" - ");
        Serial.println(_modules[i]->isEnabled() ? "Enabled" : "Disabled");
      }
    }

  private:
    Module* _modules[MAX_MODULES];
    int _moduleCount;
};
