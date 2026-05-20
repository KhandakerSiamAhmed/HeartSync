#ifndef ROTARY_ENCODER_H
#define ROTARY_ENCODER_H

#include <Arduino.h>

// Forward declaration of the RotaryEncoder library class
class RotaryEncoder;

class RotaryController {
public:
    // Initialize encoder with pins
    RotaryController(int pinCLK, int pinDT, int pinSW);
    ~RotaryController();

    // Call this in the main loop or timer interrupt
    void tick();

    // Polling methods
    bool isForward();
    bool isBackward();
    bool isEnterPressed();

private:
    int _pinSW;
    int _lastPos;
    RotaryEncoder* _encoder;
    bool _enterPressed;
};

#endif // ROTARY_ENCODER_H
