# TODO List

## Phase 1: Project Setup
- [x] Create project structure
- [x] Setup `.gitignore` and `private/` strategy
- [x] Initial `platformio.ini`
- [ ] Initialize companion app (Node/React/React Native)

## Phase 2: Firmware Core
- [x] Implement `main.cpp` with State Machine
- [x] Implement `wifi_manager.cpp` (Connection + WebSockets)
- [x] Implement `display_engine.cpp` (SPI DMA, UI States)
- [x] Implement `motor_driver.cpp` (PWM flag control)
- [x] Implement `rotary_encoder.cpp` (Navigation: Forward, Backward, Enter)

## Phase 3: Supabase Backend
- [x] Setup Supabase Project
- [x] Define `messages` SQL table schema
- [x] Configure Storage bucket and policies

## Phase 4: Companion App
- [x] Image picking and cropping (1:1 / 3:4)
- [x] Canvas downscaling (240x240) and compression (<40KB)
- [x] Upload to bucket and push row to DB`messages`
