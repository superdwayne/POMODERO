# PRD: Pomodoro Timer for LilyGo T-LoRa T3S3-V1

## Introduction

A standalone Pomodoro timer running on the LilyGo T-LoRa T3S3-V1 (ESP32-S3) board. The timer displays a countdown on the onboard 0.96" SSD1306 OLED (128x64), cycles through work and break sessions automatically, and uses display flash animation to signal session transitions. Controlled via the single BOOT button (GPIO 0) with short/long press gestures.

## Goals

- Display a clear countdown timer (MM:SS) on the 128x64 OLED
- Cycle through full Pomodoro sequence: work (25 min) → short break (5 min) → repeat, long break (15 min) after every 4 work sessions
- Track and display completed session count
- Show current mode (WORK / BREAK / LONG BREAK) prominently
- Notify user of session transitions via display flash animation
- Control entirely with one button: short press = start/pause, long press = reset

## Hardware Reference

| Component | Detail |
|-----------|--------|
| Board | LilyGo T-LoRa T3S3-V1 (ESP32-S3) |
| Display | SSD1306 OLED, 128x64, I2C |
| Display SDA | GPIO 18 |
| Display SCL | GPIO 17 |
| Display RST | Not connected |
| User Button | BOOT button, GPIO 0 (active LOW) |
| Onboard LED | GPIO 37 (active HIGH) |
| USB | USB-C (for flashing and power) |
| Framework | PlatformIO + Arduino |

## User Stories

### US-001: PlatformIO project scaffolding
**Description:** As a developer, I need a properly configured PlatformIO project so I can compile and upload firmware to the T3S3.

**Acceptance Criteria:**
- [ ] `platformio.ini` configured for `lilygo-t3-s3` board with `espressif32` platform and `arduino` framework
- [ ] Required libraries declared: `Adafruit SSD1306`, `Adafruit GFX`
- [ ] `src/main.cpp` contains a minimal `setup()` and `loop()` that compiles
- [ ] Monitor speed set to 115200
- [ ] Project compiles successfully with `pio run`

### US-002: OLED display initialization and test screen
**Description:** As a developer, I need to initialize the SSD1306 OLED so I can render text and graphics on screen.

**Acceptance Criteria:**
- [ ] Display initialized via I2C on SDA=GPIO18, SCL=GPIO17
- [ ] I2C address 0x3C used for SSD1306
- [ ] A test screen renders on boot showing "POMODORO" centered text
- [ ] Display cleared and ready for timer UI after 2-second splash
- [ ] Serial output confirms display initialization success/failure
- [ ] Compiles successfully with `pio run`

### US-003: Timer state machine and countdown logic
**Description:** As a developer, I need a timer engine that manages Pomodoro states (work, short break, long break) and counts down each session.

**Acceptance Criteria:**
- [ ] Timer states defined: `IDLE`, `WORK`, `SHORT_BREAK`, `LONG_BREAK`, `PAUSED`
- [ ] Work session = 25 minutes, short break = 5 minutes, long break = 15 minutes
- [ ] Countdown decrements every second using `millis()` (no `delay()` blocking)
- [ ] Session counter increments after each completed work session
- [ ] After 4 work sessions, next break is long break (15 min), then counter resets
- [ ] Timer can be paused and resumed, preserving remaining time
- [ ] Timer can be reset to IDLE state, clearing session count
- [ ] Serial output logs state transitions for debugging
- [ ] Compiles successfully with `pio run`

### US-004: Timer display UI
**Description:** As a user, I want to see the countdown, current mode, and session count on the OLED so I know my progress at a glance.

**Acceptance Criteria:**
- [ ] Top of screen shows current mode label: "WORK", "BREAK", or "LONG BREAK"
- [ ] Center of screen shows countdown in large MM:SS format
- [ ] Bottom of screen shows session progress (e.g., "Session 2/4")
- [ ] IDLE state shows "READY" with instructions ("Press to start")
- [ ] PAUSED state shows "PAUSED" indicator alongside the frozen countdown
- [ ] Display updates every second during countdown (no flicker)
- [ ] Compiles successfully with `pio run`

### US-005: Single-button control (BOOT button)
**Description:** As a user, I want to control the timer with the BOOT button so I can start, pause, and reset without a computer.

**Acceptance Criteria:**
- [ ] BOOT button (GPIO 0) configured with internal pull-up, active LOW
- [ ] Short press (<500ms): toggles between start and pause
- [ ] Long press (>1500ms): resets timer to IDLE state
- [ ] Button is debounced (50ms minimum) to prevent false triggers
- [ ] In IDLE state, short press starts a WORK session
- [ ] In WORK/BREAK state, short press pauses; another short press resumes
- [ ] Button input handled in `loop()` without blocking (no `delay()`)
- [ ] Compiles successfully with `pio run`

### US-006: Session end notification and auto-transition
**Description:** As a user, I want a clear visual notification when a session ends so I know it's time to switch, and the timer should auto-advance to the next session.

**Acceptance Criteria:**
- [ ] When a session countdown reaches 0:00, display flashes (inverts) 5 times over 2.5 seconds
- [ ] Onboard LED (GPIO 37) blinks during the flash notification
- [ ] After flash animation, display shows "WORK DONE" or "BREAK OVER" for 2 seconds
- [ ] Timer auto-transitions to the next state (work→break or break→work)
- [ ] After auto-transition, timer is in PAUSED state waiting for user to press start
- [ ] Compiles successfully with `pio run`

## Non-Goals

- No LoRa communication or wireless sync
- No Wi-Fi connectivity or web interface
- No persistent storage of settings or stats across reboots
- No configurable timer durations (hardcoded for now)
- No sound/buzzer output (board has none)
- No battery management or deep sleep optimization
- No multi-button navigation or menu system

## Technical Considerations

- Use `millis()` for all timing — never `delay()` in the main loop to keep button input responsive
- SSD1306 I2C address is typically `0x3C` for this board
- The BOOT button on GPIO 0 is also used for entering download mode — the firmware should only act on button release, not hold-during-reset
- PlatformIO board ID: `lilygo-t3-s3` — may need custom board definition if not in registry; fallback to `esp32-s3-devkitc-1` with manual pin defines
- Adafruit SSD1306 library handles I2C OLED well on ESP32-S3
- Total firmware should stay well under ESP32-S3 flash limits
