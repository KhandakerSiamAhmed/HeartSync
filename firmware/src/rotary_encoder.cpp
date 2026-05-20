#include "rotary_encoder.h"
#include <RotaryEncoder.h>

/**
 * @brief Purpose: Handles physical rotary encoder inputs for UI navigation.
 * Dependency: mathertel/RotaryEncoder library.
 * Usage: Instantiate and call tick() in loop. Use isForward/Backward/Enter methods to trigger UI changes.
 */

RotaryController::RotaryController(int pinCLK, int pinDT, int pinSW) {
    _pinSW = pinSW;
    pinMode(_pinSW, INPUT_PULLUP);
    
    // Initialize the underlying RotaryEncoder instance
    _encoder = new RotaryEncoder(pinCLK, pinDT, RotaryEncoder::LatchMode::TWO03);
    _lastPos = 0;
    _enterPressed = false;
}

RotaryController::~RotaryController() {
    delete _encoder;
}

void RotaryController::tick() {
    _encoder->tick();
    
    // Simple debounced read for the switch button could be placed here
    if (digitalRead(_pinSW) == LOW) {
        _enterPressed = true;
    }
}

bool RotaryController::isForward() {
    int newPos = _encoder->getPosition();
    if (newPos > _lastPos) {
        _lastPos = newPos;
        return true;
    }
    return false;
}

bool RotaryController::isBackward() {
    int newPos = _encoder->getPosition();
    if (newPos < _lastPos) {
        _lastPos = newPos;
        return true;
    }
    return false;
}

bool RotaryController::isEnterPressed() {
    if (_enterPressed) {
        _enterPressed = false; // Reset after reading
        return true;
    }
    return false;
}
