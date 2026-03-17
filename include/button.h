#pragma once

#include <Arduino.h>
#include "config.h"

class ButtonHandler {
public:
    void begin() {
        pinMode(BUTTON_PIN, INPUT_PULLUP);
        _lastReading     = HIGH;
        _buttonState     = HIGH;
        _pressed         = false;
        _shortPress      = false;
        _longPress       = false;
        _longPressHandled = false;
        _lastDebounceTime = 0;
        _pressStart       = 0;
    }

    void update() {
        bool reading = digitalRead(BUTTON_PIN);

        // If the reading changed, reset the debounce timer
        if (reading != _lastReading) {
            _lastDebounceTime = millis();
        }
        _lastReading = reading;

        // Only accept a new stable state after DEBOUNCE_MS
        if ((millis() - _lastDebounceTime) < DEBOUNCE_MS) {
            return;
        }

        // Reading has been stable for longer than DEBOUNCE_MS
        if (reading != _buttonState) {
            _buttonState = reading;

            if (_buttonState == LOW) {
                // Button just pressed (active LOW)
                _pressed = true;
                _pressStart = millis();
                _longPressHandled = false;
            } else {
                // Button just released (transition to HIGH)
                if (_pressed) {
                    unsigned long duration = millis() - _pressStart;
                    if (!_longPressHandled &&
                        duration > DEBOUNCE_MS &&
                        duration < SHORT_PRESS_MAX_MS) {
                        _shortPress = true;
                    }
                    _pressed = false;
                }
            }
        }

        // While held, check for long press
        if (_pressed && !_longPressHandled) {
            if ((millis() - _pressStart) >= LONG_PRESS_MS) {
                _longPress = true;
                _longPressHandled = true;
            }
        }
    }

    bool shortPressed() {
        if (_shortPress) {
            _shortPress = false;
            return true;
        }
        return false;
    }

    bool longPressed() {
        if (_longPress) {
            _longPress = false;
            return true;
        }
        return false;
    }

private:
    bool          _lastReading;
    bool          _buttonState;
    bool          _pressed;
    bool          _shortPress;
    bool          _longPress;
    bool          _longPressHandled;
    unsigned long _lastDebounceTime;
    unsigned long _pressStart;
};
