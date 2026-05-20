#include "display_engine.h"
#include <Arduino.h>
#include "pin_config.h"

// LovyanGFX requires defining LGFX configuration
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

// Define custom LGFX class for ESP32-S3 and our specific display (assuming ST7789 240x240)
class LGFX : public lgfx::LGFX_Device {
    lgfx::Panel_ST7789 _panel_instance;
    lgfx::Bus_SPI _bus_instance;

public:
    LGFX(void) {
        {
            auto cfg = _bus_instance.config();
            cfg.spi_host = SPI2_HOST; // Use SPI2 on ESP32-S3
            cfg.spi_mode = 0;
            cfg.freq_write = 40000000;
            cfg.freq_read = 16000000;
            cfg.spi_3wire = true;
            cfg.use_lock = true;
            cfg.dma_channel = SPI_DMA_CH_AUTO;
            cfg.pin_sclk = PIN_DISP_SCK;
            cfg.pin_mosi = PIN_DISP_MOSI;
            cfg.pin_miso = -1; // No MISO
            cfg.pin_dc = PIN_DISP_DC;
            _bus_instance.config(cfg);
            _panel_instance.setBus(&_bus_instance);
        }

        {
            auto cfg = _panel_instance.config();
            cfg.pin_cs = PIN_DISP_CS;
            cfg.pin_rst = PIN_DISP_RST;
            cfg.pin_busy = -1;
            cfg.panel_width = 240;
            cfg.panel_height = 240;
            cfg.offset_x = 0;
            cfg.offset_y = 0;
            cfg.offset_rotation = 0;
            cfg.dummy_read_pixel = 8;
            cfg.dummy_read_bits = 1;
            cfg.readable = true;
            cfg.invert = true;
            cfg.rgb_order = false;
            cfg.dlen_16bit = false;
            cfg.bus_shared = true;
            _panel_instance.config(cfg);
        }
        setPanel(&_panel_instance);
    }
};

LGFX lcd;

namespace DisplayEngine {

    // Colors from UI_UX_GUIDELINES.md
    const uint16_t COLOR_BG = 0x10A2;
    const uint16_t COLOR_TEXT = 0xFFFF;
    const uint16_t COLOR_ALERT = 0xF94D;
    const uint16_t COLOR_SUCCESS = 0x07F3;
    const uint16_t COLOR_MUTED = 0x7BEF; // Custom muted grey/blue

    void init() {
        Serial.println("[DISPLAY] Initializing SPI DMA via LovyanGFX...");
        lcd.init();
        lcd.setRotation(0);
        lcd.setBrightness(255);
        lcd.setColorDepth(16);
        lcd.fillScreen(COLOR_BG);
    }

    void showIdle() {
        Serial.println("[DISPLAY] State: IDLE");
        lcd.fillScreen(COLOR_BG);
        lcd.setTextColor(COLOR_TEXT);
        lcd.setTextDatum(middle_center);
        lcd.setFont(&fonts::FreeSans9pt7b);
        lcd.drawString("HeartSync", 120, 100);
        
        lcd.setFont(&fonts::Font0);
        lcd.setTextColor(COLOR_MUTED);
        lcd.drawString("Waiting for messages...", 120, 130);
    }

    void showLoading() {
        Serial.println("[DISPLAY] State: RX_INCOMING");
        lcd.fillScreen(COLOR_BG);
        lcd.setTextColor(COLOR_SUCCESS);
        lcd.setTextDatum(middle_center);
        lcd.setFont(&fonts::FreeSans9pt7b);
        lcd.drawString("Downloading...", 120, 120);
        
        // Simple loading arc
        lcd.drawArc(120, 150, 15, 10, 0, 90, COLOR_SUCCESS); 
    }

    void showPayload() {
        Serial.println("[DISPLAY] State: DISPLAY_PAYLOAD");
        lcd.fillScreen(COLOR_BG);
        
        // Header
        lcd.setTextColor(COLOR_TEXT);
        lcd.setTextDatum(top_left);
        lcd.setFont(&fonts::FreeSans9pt7b);
        lcd.drawString("New Message!", 16, 32);
        
        // Body Message
        lcd.setFont(&fonts::FreeSans12pt7b);
        lcd.drawString("I love you!", 16, 64);
        
        // Timestamp
        lcd.setFont(&fonts::Font0);
        lcd.setTextColor(COLOR_MUTED);
        lcd.drawString("Just now", 16, 224);
    }

    void showError(const char* errorCode) {
        Serial.printf("[DISPLAY] State: FAULT_SYSTEM (%s)\n", errorCode);
        lcd.fillScreen(COLOR_ALERT);
        
        lcd.setTextColor(COLOR_TEXT);
        lcd.setTextDatum(middle_center);
        lcd.setFont(&fonts::FreeSans12pt7b);
        lcd.drawString("SYSTEM FAULT", 120, 100);
        
        lcd.setFont(&fonts::Font0);
        lcd.drawString(errorCode, 120, 140);
        lcd.drawString("Press Enter to Reboot", 120, 180);
    }

}
