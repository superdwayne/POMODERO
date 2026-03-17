#pragma once

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

class Display {
public:
    bool begin() {
        Wire.begin(OLED_SDA, OLED_SCL);

        if (!_display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
            Serial.println(F("SSD1306 init failed"));
            return false;
        }

        Serial.println(F("SSD1306 init OK"));

        pinMode(LED_PIN, OUTPUT);
        digitalWrite(LED_PIN, LOW);

        // Splash screen (delay is acceptable here — called from setup)
        _display.clearDisplay();
        _display.setTextColor(WHITE);
        _centerText("POMODORO", SCREEN_HEIGHT / 2 - 8, 2);
        _display.display();
        delay(SPLASH_DURATION_MS);

        return true;
    }

    void showIdle() {
        _display.clearDisplay();
        _display.setTextColor(WHITE);
        _centerText("READY", 16, 2);
        _centerText("Press to start", 40, 1);
        _display.display();
    }

    void showTimer(const char* modeName, uint16_t remainingSeconds, uint8_t sessions, bool isPaused) {
        _display.clearDisplay();
        _display.setTextColor(WHITE);

        // Top line: mode name (and PAUSED indicator)
        if (isPaused) {
            // Build combined string: "modeName  PAUSED"
            char topLine[32];
            snprintf(topLine, sizeof(topLine), "%s  PAUSED", modeName);
            _centerText(topLine, 0, 1);
        } else {
            _centerText(modeName, 0, 1);
        }

        // Center: MM:SS in large size-3 text
        uint16_t minutes = remainingSeconds / 60;
        uint16_t seconds = remainingSeconds % 60;
        char timeBuf[8];
        sprintf(timeBuf, "%02d:%02d", minutes, seconds);
        _centerText(timeBuf, 20, 3);

        // Bottom: session counter
        char sessionBuf[16];
        snprintf(sessionBuf, sizeof(sessionBuf), "Session %d/%d", sessions, SESSIONS_BEFORE_LONG_BREAK);
        _centerText(sessionBuf, 52, 1);

        _display.display();
    }

    void showTransitionMessage(const char* message) {
        _display.clearDisplay();
        _display.setTextColor(WHITE);
        _centerText(message, SCREEN_HEIGHT / 2 - 8, 2);
        _display.display();
    }

    void setInverted(bool inverted) {
        _display.invertDisplay(inverted);
    }

    void setLED(bool on) {
        digitalWrite(LED_PIN, on ? HIGH : LOW);
    }

private:
    Adafruit_SSD1306 _display{SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1};

    void _centerText(const char* text, int16_t y, uint8_t size) {
        _display.setTextSize(size);
        int16_t x1, y1;
        uint16_t w, h;
        _display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
        int16_t x = (SCREEN_WIDTH - w) / 2;
        _display.setCursor(x, y);
        _display.print(text);
    }
};
