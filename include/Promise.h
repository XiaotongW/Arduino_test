#pragma once

#include <Arduino.h>
#include <functional>

/**
 * Promise-like class for Arduino
 * Simplified implementation similar to JavaScript Promises
 */
template<typename T>
class Promise {
private:
  State _state;
  T _value;
  String _error;
  ResolveCallback _onFulfilled;
  RejectCallback _onRejected;
  FinallyCallback _onFinally;
  unsigned long _startTime;
  unsigned long _timeout;

public:
  enum State {
    PENDING,
    FULFILLED,
    REJECTED
  };

  using ResolveCallback = std::function<void(T)>;
  using RejectCallback = std::function<void(String)>;
  using FinallyCallback = std::function<void()>;

public:
  Promise(unsigned long timeout = 10000)
    : _state(PENDING), _timeout(timeout), _startTime(millis()) {}

  // Chain success handler
  Promise& then(ResolveCallback callback) {
    _onFulfilled = callback;
    if (_state == FULFILLED) {
      callback(_value);
    }
    return *this;
  }

  // Chain error handler
  Promise& catchError(RejectCallback callback) {
    _onRejected = callback;
    if (_state == REJECTED) {
      callback(_error);
    }
    return *this;
  }

  // Chain finally handler
  Promise& finally(FinallyCallback callback) {
    _onFinally = callback;
    if (_state != PENDING) {
      callback();
    }
    return *this;
  }

  // Resolve the promise
  void resolve(T value) {
    if (_state != PENDING) {
      return;
    }

    _state = FULFILLED;
    _value = value;

    if (_onFulfilled) {
      _onFulfilled(value);
    }

    if (_onFinally) {
      _onFinally();
    }
  }

  // Reject the promise
  void reject(const String& error) {
    if (_state != PENDING) {
      return;
    }

    _state = REJECTED;
    _error = error;

    if (_onRejected) {
      _onRejected(error);
    }

    if (_onFinally) {
      _onFinally();
    }
  }

  // Check if promise is still pending
  bool isPending() const {
    return _state == PENDING;
  }

  // Check if promise is fulfilled
  bool isFulfilled() const {
    return _state == FULFILLED;
  }

  // Check if promise is rejected
  bool isRejected() const {
    return _state == REJECTED;
  }

  // Get current state
  State getState() const {
    return _state;
  }

  // Check for timeout
  bool checkTimeout() {
    if (_state == PENDING && (millis() - _startTime) > _timeout) {
      reject("Timeout");
      return true;
    }
    return false;
  }

  // Get the value (only valid if fulfilled)
  T getValue() const {
    return _value;
  }

  // Get the error (only valid if rejected)
  String getError() const {
    return _error;
  }
};

/**
 * Specialization for void promises (no return value)
 */
template<>
class Promise<void> {
public:
  enum State {
    PENDING,
    FULFILLED,
    REJECTED
  };

  using ResolveCallback = std::function<void()>;
  using RejectCallback = std::function<void(String)>;
  using FinallyCallback = std::function<void()>;

private:
  State _state;
  String _error;
  ResolveCallback _onFulfilled;
  RejectCallback _onRejected;
  FinallyCallback _onFinally;
  unsigned long _startTime;
  unsigned long _timeout;

public:
  Promise(unsigned long timeout = 10000)
    : _state(PENDING), _timeout(timeout), _startTime(millis()) {}

  Promise& then(ResolveCallback callback) {
    _onFulfilled = callback;
    if (_state == FULFILLED) {
      callback();
    }
    return *this;
  }

  Promise& catchError(RejectCallback callback) {
    _onRejected = callback;
    if (_state == REJECTED) {
      callback(_error);
    }
    return *this;
  }

  Promise& finally(FinallyCallback callback) {
    _onFinally = callback;
    if (_state != PENDING) {
      callback();
    }
    return *this;
  }

  void resolve() {
    if (_state != PENDING) {
      return;
    }

    _state = FULFILLED;

    if (_onFulfilled) {
      _onFulfilled();
    }

    if (_onFinally) {
      _onFinally();
    }
  }

  void reject(const String& error) {
    if (_state != PENDING) {
      return;
    }

    _state = REJECTED;
    _error = error;

    if (_onRejected) {
      _onRejected(error);
    }

    if (_onFinally) {
      _onFinally();
    }
  }

  bool isPending() const {
    return _state == PENDING;
  }

  bool isFulfilled() const {
    return _state == FULFILLED;
  }

  bool isRejected() const {
    return _state == REJECTED;
  }

  State getState() const {
    return _state;
  }

  bool checkTimeout() {
    if (_state == PENDING && (millis() - _startTime) > _timeout) {
      reject("Timeout");
      return true;
    }
    return false;
  }

  String getError() const {
    return _error;
  }
};
