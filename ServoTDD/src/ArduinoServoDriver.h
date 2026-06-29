#ifndef ARDUINO_SERVO_DRIVER_H
#define ARDUINO_SERVO_DRIVER_H

#include <Servo.h>
#include "IServoDriver.h"

/**
 * @brief Thin wrapper around Arduino's Servo.h.
 *
 * Intentionally minimal: every line here is hardware-coupled and therefore
 * NOT unit tested. All branching/validation logic lives in ServoController,
 * which IS unit tested. This class is exercised only by the hardware
 * integration test / manual bench test.
 */
class ArduinoServoDriver : public IServoDriver {
public:
    explicit ArduinoServoDriver(uint8_t pwmPin) : pin_(pwmPin), attached_(false) {}

    void attach() override
    {
        servo_.attach(pin_);
        attached_ = true;
    }

    void detach() override
    {
        servo_.detach();
        attached_ = false;
    }

    bool isAttached() const override
    {
        return attached_;
    }

    void writeAngle(int angleDeg) override
    {
        servo_.write(angleDeg);
    }

private:
    Servo servo_;
    uint8_t pin_;
    bool attached_;
};

#endif // ARDUINO_SERVO_DRIVER_H
