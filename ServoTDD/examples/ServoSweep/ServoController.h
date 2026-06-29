#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include "IServoDriver.h"

/**
 * @brief Business logic for driving a hobby servo safely.
 *
 * Responsibilities (each backed by a unit test):
 *  - Clamp commanded angle to [minAngle, maxAngle]
 *  - Refuse to move while detached
 *  - Suppress redundant writes when angle has not changed (reduces jitter)
 *
 * Contains zero hardware calls; depends only on IServoDriver.
 */
class ServoController {
public:
    explicit ServoController(IServoDriver& driver, int minAngleDeg = 0, int maxAngleDeg = 180);

    /// Attach the underlying driver and mark controller ready to move.
    void begin();

    /// Detach the underlying driver.
    void end();

    /// Request a new angle. Clamped to [minAngleDeg, maxAngleDeg]. No-op if not attached.
    void setAngle(int angleDeg);

    /// Last angle successfully applied (or initial position if never moved).
    int currentAngle() const;

    bool isAttached() const;

private:
    int clamp(int value) const;

    IServoDriver& driver_;
    int minAngleDeg_;
    int maxAngleDeg_;
    int currentAngleDeg_;
    bool hasMoved_;
};

#endif // SERVO_CONTROLLER_H
