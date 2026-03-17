#pragma once

#include <Arduino.h>
#include "config.h"

enum TimerState : uint8_t {
    IDLE,
    WORK,
    SHORT_BREAK,
    LONG_BREAK,
    PAUSED
};

enum NotifyState : uint8_t {
    NONE,
    FLASHING,
    SHOWING_MESSAGE
};

class PomodoroTimer {
public:
    void begin() {
        _state             = IDLE;
        _pausedFrom        = IDLE;
        _notifyState       = NONE;
        _lastTick          = 0;
        _notifyStart       = 0;
        _remainingSeconds  = 0;
        _completedSessions = 0;
        _transitionMsg     = "";
        Serial.println("[Timer] Initialized -> IDLE");
    }

    void update() {
        unsigned long now = millis();

        // Handle notification sequence timing
        if (_notifyState == FLASHING) {
            if (now - _notifyStart >= FLASH_DURATION_MS) {
                _notifyState = SHOWING_MESSAGE;
                _notifyStart = now;
                Serial.println("[Timer] Flash done -> SHOWING_MESSAGE");
            }
            return;
        }

        if (_notifyState == SHOWING_MESSAGE) {
            if (now - _notifyStart >= TRANSITION_MSG_MS) {
                _notifyState = NONE;
                Serial.println("[Timer] Message done -> advancing");
                _advanceToNext();
            }
            return;
        }

        // Countdown logic for active timer states
        if (_state == WORK || _state == SHORT_BREAK || _state == LONG_BREAK) {
            if (now - _lastTick >= 1000) {
                _lastTick += 1000;
                if (_remainingSeconds > 0) {
                    _remainingSeconds--;
                }
                if (_remainingSeconds == 0) {
                    _endSession();
                }
            }
        }
    }

    void startPause() {
        // Do nothing while notification is active
        if (isNotifying()) return;

        if (_state == IDLE) {
            Serial.println("[Timer] IDLE -> starting WORK");
            _startSession(WORK);
        } else if (_state == PAUSED) {
            Serial.print("[Timer] PAUSED -> resuming ");
            Serial.println(getModeName());
            _state    = _pausedFrom;
            _lastTick = millis();
        } else if (_state == WORK || _state == SHORT_BREAK || _state == LONG_BREAK) {
            Serial.print("[Timer] ");
            Serial.print(getModeName());
            Serial.println(" -> PAUSED");
            _pausedFrom = _state;
            _state      = PAUSED;
        }
    }

    void reset() {
        _state             = IDLE;
        _pausedFrom        = IDLE;
        _notifyState       = NONE;
        _remainingSeconds  = 0;
        _completedSessions = 0;
        _transitionMsg     = "";
        Serial.println("[Timer] Reset -> IDLE");
    }

    // --- Getters ---

    TimerState getState() const {
        return _state;
    }

    TimerState getPausedFrom() const {
        return _pausedFrom;
    }

    uint16_t getRemainingSeconds() const {
        return _remainingSeconds;
    }

    uint8_t getCompletedSessions() const {
        return _completedSessions;
    }

    NotifyState getNotifyState() const {
        return _notifyState;
    }

    const char* getModeName() const {
        TimerState effective = (_state == PAUSED) ? _pausedFrom : _state;
        switch (effective) {
            case WORK:        return "WORK";
            case SHORT_BREAK: return "BREAK";
            case LONG_BREAK:  return "LONG BREAK";
            case IDLE:        return "READY";
            case PAUSED:      return "PAUSED";
            default:          return "READY";
        }
    }

    const char* getTransitionMessage() const {
        return _transitionMsg.c_str();
    }

    bool shouldFlash() const {
        if (_notifyState != FLASHING) return false;
        unsigned long elapsed = millis() - _notifyStart;
        // Divide elapsed into 250ms intervals; odd intervals = inverted (flash on)
        return ((elapsed / 250) % 2) == 1;
    }

    bool isNotifying() const {
        return _notifyState != NONE;
    }

private:
    TimerState    _state;
    TimerState    _pausedFrom;
    NotifyState   _notifyState;
    unsigned long _lastTick;
    unsigned long _notifyStart;
    uint16_t      _remainingSeconds;
    uint8_t       _completedSessions;
    String        _transitionMsg;

    void _startSession(TimerState state) {
        _state            = state;
        _remainingSeconds = _getDuration(state);
        _lastTick         = millis();
        Serial.print("[Timer] Session started: ");
        Serial.print(getModeName());
        Serial.print(" (");
        Serial.print(_remainingSeconds);
        Serial.println("s)");
    }

    void _endSession() {
        Serial.print("[Timer] Session ended: ");
        Serial.println(getModeName());

        if (_state == WORK) {
            _completedSessions++;
            _transitionMsg = "WORK DONE";
            Serial.print("[Timer] Completed sessions: ");
            Serial.println(_completedSessions);
        } else {
            _transitionMsg = "BREAK OVER";
        }

        _notifyState = FLASHING;
        _notifyStart = millis();
        Serial.println("[Timer] Notification -> FLASHING");
    }

    void _advanceToNext() {
        TimerState nextState;

        if (_state == WORK) {
            if (_completedSessions % SESSIONS_BEFORE_LONG_BREAK == 0) {
                nextState = LONG_BREAK;
            } else {
                nextState = SHORT_BREAK;
            }
        } else {
            // After any break, go to WORK
            nextState = WORK;
        }

        // Set up as paused so user must press to start the next session
        _pausedFrom       = nextState;
        _state            = PAUSED;
        _remainingSeconds = _getDuration(nextState);

        Serial.print("[Timer] Advance -> PAUSED (next: ");
        Serial.print(getModeName());
        Serial.println(")");
    }

    uint16_t _getDuration(TimerState state) const {
        switch (state) {
            case WORK:        return WORK_DURATION;
            case SHORT_BREAK: return SHORT_BREAK_DURATION;
            case LONG_BREAK:  return LONG_BREAK_DURATION;
            default:          return 0;
        }
    }
};
