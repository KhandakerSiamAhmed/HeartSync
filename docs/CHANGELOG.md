# Changelog

All notable changes to this project will be documented in this file.

## [Unreleased]
- Initial repository setup.
- Defined project architecture, hardware constraints, and Supabase integration logic.
- Added Rotary Encoder hardware requirement for UI navigation (Forward, Backward, Enter).
- Added `HARDWARE_RULES.md` and `pin_config.h` rule engine to enforce safe GPIO routing for ESP32-S3 N16R8 (protecting Octal PSRAM/Flash pins 26-37).
- Implemented operational motor driver (`motor_driver.cpp`) using hardware-based ESP32 LEDC PWM to control hobby servos.
- Added `lovyan03/LovyanGFX` dependency to `platformio.ini` to allow self-contained screen and DMA configuration in software.
- Implemented `display_engine.cpp` using LovyanGFX, establishing the SPI bus config and rendering the four primary UI states (Idle, Loading, Payload, Fault) according to the UX guidelines.
- Created `wifi_manager.cpp` with dual HTTP/WebSockets capabilities to parse Realtime INSERTs from Supabase.
- Configured Cloud Backend using Supabase SQL Schema for the `messages` table and `heartsync_assets` bucket.
- **PHASE 4 COMPLETE**: Built the Companion Web App using Vite + React. Implemented client-side image cropping, downscaling (240x240), and compression (<40KB) logic to protect the ESP32 hardware memory.
