#pragma once

#ifndef CONFIG_H
#define CONFIG_H

#include <cstdint>

// --- Pin Definitions (LilyGo T3S3-V1) ---
constexpr uint8_t  OLED_SDA      = 18;
constexpr uint8_t  OLED_SCL      = 17;
constexpr uint8_t  OLED_ADDR     = 0x3C;
constexpr uint16_t SCREEN_WIDTH  = 128;
constexpr uint16_t SCREEN_HEIGHT = 64;
constexpr uint8_t  BUTTON_PIN    = 0;   // BOOT button, active LOW
constexpr uint8_t  LED_PIN       = 37;  // Onboard LED, active HIGH

// --- Timer Durations (seconds) ---
constexpr uint16_t WORK_DURATION               = 25 * 60;
constexpr uint16_t SHORT_BREAK_DURATION         = 5 * 60;
constexpr uint16_t LONG_BREAK_DURATION          = 15 * 60;
constexpr uint8_t  SESSIONS_BEFORE_LONG_BREAK   = 4;

// --- Button Timing (milliseconds) ---
constexpr uint16_t DEBOUNCE_MS        = 50;
constexpr uint16_t LONG_PRESS_MS      = 1500;
constexpr uint16_t SHORT_PRESS_MAX_MS = 500;

// --- Notification Timing ---
constexpr uint8_t  FLASH_COUNT        = 5;
constexpr uint16_t FLASH_DURATION_MS  = 2500;
constexpr uint16_t TRANSITION_MSG_MS  = 2000;
constexpr uint16_t SPLASH_DURATION_MS = 2000;

#endif // CONFIG_H
