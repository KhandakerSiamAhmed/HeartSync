#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

namespace MotorDriver {
    /**
     * @brief Initialize PWM generator for Servo/Motor
     */
    void init();

    /**
     * @brief Move the physical flag (0 = Hidden, 90 = Up)
     */
    void setFlagPosition(int degrees);
}

#endif // MOTOR_DRIVER_H
