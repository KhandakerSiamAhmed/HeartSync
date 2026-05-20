#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

// ==============================================================================
// ESP32-S3 N16R8 (16MB Octal Flash, 8MB Octal PSRAM) PIN RULES
// ==============================================================================
// DO NOT USE GPIOs 26-37. They are internally wired for Octal SPI Flash & PSRAM.
// Using them will crash the ESP32 or corrupt memory.
// ==============================================================================

// ---------------------------------------------------------
// 1. PIN ASSIGNMENTS (Using Safe Pins)
// ---------------------------------------------------------

// Rotary Encoder
#define PIN_ROTARY_CLK  4
#define PIN_ROTARY_DT   5
#define PIN_ROTARY_SW   6

// Motor/Servo Control
#define PIN_MOTOR_PWM   7

// SPI Display (e.g., ST7789 or GC9A01)
#define PIN_DISP_RST    8
#define PIN_DISP_DC     9
#define PIN_DISP_CS     10
#define PIN_DISP_MOSI   11
#define PIN_DISP_SCK    12

// ---------------------------------------------------------
// 2. COMPILER SAFETY ENFORCEMENT (Rule Engine)
// ---------------------------------------------------------
// This macro checks if a pin falls into the forbidden Octal SPI zone (26 to 37)
#define IS_FORBIDDEN_PIN(p) ((p) >= 26 && (p) <= 37)

#if IS_FORBIDDEN_PIN(PIN_ROTARY_CLK) || IS_FORBIDDEN_PIN(PIN_ROTARY_DT) || IS_FORBIDDEN_PIN(PIN_ROTARY_SW)
    #error "Rotary Encoder is mapped to a reserved Octal SPI pin (GPIO 26-37)!"
#endif

#if IS_FORBIDDEN_PIN(PIN_MOTOR_PWM)
    #error "Motor PWM is mapped to a reserved Octal SPI pin (GPIO 26-37)!"
#endif

#if IS_FORBIDDEN_PIN(PIN_DISP_RST) || IS_FORBIDDEN_PIN(PIN_DISP_DC) || IS_FORBIDDEN_PIN(PIN_DISP_CS) || IS_FORBIDDEN_PIN(PIN_DISP_MOSI) || IS_FORBIDDEN_PIN(PIN_DISP_SCK)
    #error "SPI Display is mapped to a reserved Octal SPI pin (GPIO 26-37)!"
#endif

#endif // PIN_CONFIG_H
