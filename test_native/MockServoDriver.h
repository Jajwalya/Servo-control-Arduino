#ifndef MOCK_SERVO_DRIVER_H
#define MOCK_SERVO_DRIVER_H

#include "IServoDriver.h"

class MockServoDriver : public IServoDriver {
public:
    void attach() override
    {
        attached_ = true;
        attachCallCount++;
    }

    void detach() override
    {
        attached_ = false;
        detachCallCount++;
    }

    bool isAttached() const override
    {
        return attached_;
    }

    void writeAngle(int angleDeg) override
    {
        lastWrittenAngle = angleDeg;
        writeAngleCallCount++;
    }

    bool attached_ = false;
    int attachCallCount = 0;
    int detachCallCount = 0;
    int writeAngleCallCount = 0;
    int lastWrittenAngle = -1;
};

#endif // MOCK_SERVO_DRIVER_H
