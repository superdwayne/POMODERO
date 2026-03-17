#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "display.h"
#include "timer.h"
#include "button.h"

Display        display;
PomodoroTimer  timer;
ButtonHandler  button;

TimerState lastState       = IDLE;
NotifyState lastNotify     = NONE;
uint16_t lastRemaining     = 0;
bool lastFlash             = false;

void scanI2C() {
    Serial.println("[I2C] Scanning...");
    Wire.begin(OLED_SDA, OLED_SCL);
    int found = 0;
    for (uint8_t addr = 1; addr < 127; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            Serial.printf("[I2C] Device found at 0x%02X\n", addr);
            found++;
        }
    }
    if (found == 0) Serial.println("[I2C] No devices found!");
    else Serial.printf("[I2C] %d device(s) found\n", found);
}

void setup() {
    Serial.begin(115200);
    delay(2000);  // Give serial monitor time to connect
    Serial.println("\n=== POMODERO ===");

    scanI2C();

    if (!display.begin()) {
        Serial.println("Display init failed! Halting.");
        while (true) { delay(1000); }
    }

    timer.begin();
    button.begin();

    display.showIdle();
    Serial.println("Setup complete. Ready.");
}

void loop() {
    button.update();
    timer.update();

    // Handle button input
    if (button.shortPressed()) {
        timer.startPause();
    }
    if (button.longPressed()) {
        timer.reset();
    }

    // Get current state
    TimerState  state     = timer.getState();
    NotifyState notify    = timer.getNotifyState();
    uint16_t    remaining = timer.getRemainingSeconds();
    bool        flash     = timer.shouldFlash();

    // Only update display when something changed
    bool changed = (state != lastState) ||
                   (notify != lastNotify) ||
                   (remaining != lastRemaining) ||
                   (flash != lastFlash);

    if (!changed) return;

    lastState     = state;
    lastNotify    = notify;
    lastRemaining = remaining;
    lastFlash     = flash;

    // Handle notification states
    if (notify == FLASHING) {
        display.setInverted(flash);
        display.setLED(flash);
        return;
    }

    if (notify == SHOWING_MESSAGE) {
        display.setInverted(false);
        display.setLED(false);
        display.showTransitionMessage(timer.getTransitionMessage());
        return;
    }

    // Normal display states
    display.setInverted(false);
    display.setLED(false);

    if (state == IDLE) {
        display.showIdle();
    } else {
        bool isPaused = (state == PAUSED);
        display.showTimer(
            timer.getModeName(),
            remaining,
            timer.getCompletedSessions(),
            isPaused
        );
    }
}
