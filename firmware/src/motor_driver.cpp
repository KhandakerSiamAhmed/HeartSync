#include "motor_driver.h"
#include <Arduino.h>
#include "pin_config.h"

namespace MotorDriver {

    // ESP32 LEDC PWM Configuration
    const int pwmChannel = 0;
    const int pwmFreq = 50;         // 50Hz frequency standard for Servos
    const int pwmResolution = 16;   // 16-bit resolution (0 to 65535)

    // Pulse width bounds in microseconds for hobby servos (500us to 2500us is standard for 0-180 deg)
    const int minUs = 500;          // 0 degrees
    const int maxUs = 2500;         // 180 degrees

    void init() {
        Serial.println("[MOTOR] Initializing LEDC PWM on ESP32-S3...");
        
        // Set up LEDC PWM channel, frequency and resolution
        ledcSetup(pwmChannel, pwmFreq, pwmResolution);
        
        // Attach the PWM pin to the channel
        ledcAttachPin(PIN_MOTOR_PWM, pwmChannel);
        
        // Set initial position to 0 degrees (flag lowered)
        setFlagPosition(0);
    }

    void setFlagPosition(int degrees) {
        // Constrain degrees between 0 and 180 (mechanical safety check)
        degrees = constrain(degrees, 0, 180);
        
        // Map degrees (0-180) to pulse width (500us-2500us)
        long pulseUs = map(degrees, 0, 180, minUs, maxUs);
        
        // Convert microsecond pulse width to 16-bit duty cycle value
        // Period of 50Hz is 20,000 microseconds (20ms)
        // Duty Cycle = (Pulse width in us / 20000us) * 65535
        long duty = (pulseUs * 65535) / 20000;
        
        Serial.printf("[MOTOR] Moving flag to %d deg (Pulse: %ld us, Duty: %ld)\n", degrees, pulseUs, duty);
        ledcWrite(pwmChannel, duty);
    }

}

