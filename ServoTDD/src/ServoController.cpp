#include "ServoController.h"

ServoController::ServoController(IServoDriver& driver, int minAngleDeg, int maxAngleDeg)
    : driver_(driver)
    , minAngleDeg_(minAngleDeg)
    , maxAngleDeg_(maxAngleDeg)
    , currentAngleDeg_(minAngleDeg)
    , hasMoved_(false)
{
}

void ServoController::begin()
{
    driver_.attach();
}

void ServoController::end()
{
    driver_.detach();
}

int ServoController::clamp(int value) const
{
    if (value < minAngleDeg_) {
        return minAngleDeg_;
    }
    if (value > maxAngleDeg_) {
        return maxAngleDeg_;
    }
    return value;
}

void ServoController::setAngle(int angleDeg)
{
    if (!driver_.isAttached()) {
        return;
    }

    const int target = clamp(angleDeg);

    if (hasMoved_ && target == currentAngleDeg_) {
        return; // avoid redundant PWM writes / servo buzz
    }

    driver_.writeAngle(target);
    currentAngleDeg_ = target;
    hasMoved_ = true;
}

int ServoController::currentAngle() const
{
    return currentAngleDeg_;
}

bool ServoController::isAttached() const
{
    return driver_.isAttached();
}
