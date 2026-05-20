#include <Arduino.h>
#include "pin_config.h"
#include "rotary_encoder.h"
#include "wifi_manager.h"
#include "display_engine.h"
#include "motor_driver.h"

// System States (As defined in UI_UX_GUIDELINES.md)
enum SystemState {
    STATE_IDLE,
    STATE_RX_INCOMING,
    STATE_DISPLAY_PAYLOAD,
    STATE_FAULT_SYSTEM
};

SystemState currentState = STATE_IDLE;
RotaryController* encoder;

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("IoT Mailbox S3 Booting...");

    // Initialize Subsystems
    encoder = new RotaryController(PIN_ROTARY_CLK, PIN_ROTARY_DT, PIN_ROTARY_SW);
    DisplayEngine::init();
    MotorDriver::init();
    
    // Attempt Network Connection
    if (!WifiManager::connect()) {
        currentState = STATE_FAULT_SYSTEM;
        DisplayEngine::showError("ERR_WIFI_DISCONNECT");
    } else {
        DisplayEngine::showIdle();
    }
}

void loop() {
    // 1. Hardware Polling
    encoder->tick();
    
    // 2. Main State Machine
    switch(currentState) {
        case STATE_IDLE:
            if (WifiManager::hasNewPayload()) {
                currentState = STATE_RX_INCOMING;
                DisplayEngine::showLoading();
            }
            break;
            
        case STATE_RX_INCOMING:
            if (WifiManager::downloadPayload()) {
                currentState = STATE_DISPLAY_PAYLOAD;
                MotorDriver::setFlagPosition(90); // Raise flag
                DisplayEngine::showPayload();
            } else {
                currentState = STATE_FAULT_SYSTEM;
                DisplayEngine::showError("ERR_STORAGE_404");
            }
            break;
            
        case STATE_DISPLAY_PAYLOAD:
            // Wait for user interaction to clear the notification
            if (encoder->isEnterPressed()) {
                MotorDriver::setFlagPosition(0); // Lower flag
                currentState = STATE_IDLE;
                DisplayEngine::showIdle();
            }
            // Navigate between multiple payloads if needed
            if (encoder->isForward()) {
                // Next message
            } else if (encoder->isBackward()) {
                // Previous message
            }
            break;
            
        case STATE_FAULT_SYSTEM:
            // Wait for user intervention to attempt recovery
            if (encoder->isEnterPressed()) {
                Serial.println("Rebooting system...");
                ESP.restart();
            }
            break;
    }
}
