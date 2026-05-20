# HeartSync

An open-source, IoT-enabled smart mailbox notifier powered by ESP32-S3 and Supabase. Designed as a connected gift to send real-time love notes, images, and notifications to a loved one. Features a physical flag notification (motorized) and an LCD/TFT display for messages.

## Features
- **Real-Time Notifications:** Utilizes Supabase Realtime via WebSockets.
- **Physical Flag:** Servo/motor driven flag indicating new mail (0 to 90 degrees).
- **Display Module:** 240x240 RGB565 LCD to show sender name, timestamp, and downloaded image.
- **Companion App:** Frontend to select, crop, downscale, and upload images to Supabase Storage.
- **Firmware State Machine:** Clean transitions across Idle, Incoming, Display Payload, and System Fault states.

## Setup Instructions

### Hardware Connections
*Refer to `hardware/schematics/` and `docs/HARDWARE_RULES.md` for detailed wiring and pinout rules.*
- ESP32-S3 to SPI Display
- ESP32-S3 to Motor Driver/Servo (PWM)
- ESP32-S3 to Rotary Encoder (CLK, DT, SW pins for Forward, Backward, Enter)

> **WARNING:** This project targets the ESP32-S3 N16R8 variant. Do not use GPIOs 26-37 as they are strictly reserved for Octal Flash and PSRAM.

### Firmware Setup
1. Install PlatformIO.
2. Copy `.env.example` to `private/credentials.env` and populate your Wi-Fi & Supabase credentials.
3. Build and upload using PlatformIO.

## Project Architecture
Refer to `docs/` for UI/UX guidelines, decisions, and changelog.
