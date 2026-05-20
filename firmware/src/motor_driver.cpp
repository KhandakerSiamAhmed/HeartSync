#include "motor_driver.h"
#include <Arduino.h>
#include "pin_config.h"

namespace MotorDriver {

    void init() {
        Serial.println("[MOTOR] Initializing PWM...");
        // TODO: Set up ledc or Servo library on PIN_MOTOR_PWM
    }

    void setFlagPosition(int degrees) {
        Serial.printf("[MOTOR] Moving flag to %d degrees\n", degrees);
        // TODO: Send PWM pulse width corresponding to degrees
    }

}
