#include "display_engine.h"
#include <Arduino.h>
#include "pin_config.h"

namespace DisplayEngine {

    void init() {
        Serial.println("[DISPLAY] Initializing SPI DMA...");
        // TODO: Setup TFT_eSPI or LovyanGFX
    }

    void showIdle() {
        Serial.println("[DISPLAY] State: IDLE");
        // TODO: Render ambient graphics or clock
    }

    void showLoading() {
        Serial.println("[DISPLAY] State: RX_INCOMING");
        // TODO: Render loading wheel
    }

    void showPayload() {
        Serial.println("[DISPLAY] State: DISPLAY_PAYLOAD");
        // TODO: Render text and image from PSRAM
    }

    void showError(const char* errorCode) {
        Serial.printf("[DISPLAY] State: FAULT_SYSTEM (%s)\n", errorCode);
        // TODO: Render red fault banner
    }

}
