#ifndef ISERVO_DRIVER_H
#define ISERVO_DRIVER_H

/**
 * @brief Hardware abstraction for any servo backend (Arduino Servo.h,
 *        a mock for unit tests, a different MCU's PWM driver, etc).
 *
 * ServoController depends only on this interface, never on Servo.h.
 * That is what makes the controller logic testable on a host PC
 * without any microcontroller attached.
 */
class IServoDriver {
public:
    virtual ~IServoDriver() = default;

    /// Attach/enable the PWM output to the physical servo.
    virtual void attach() = 0;

    /// Detach/disable the PWM output (servo goes limp, saves power).
    virtual void detach() = 0;

    /// Report whether the driver is currently attached.
    virtual bool isAttached() const = 0;

    /// Write an angle in degrees [0, 180] to the servo.
    virtual void writeAngle(int angleDeg) = 0;
};

#endif // ISERVO_DRIVER_H
