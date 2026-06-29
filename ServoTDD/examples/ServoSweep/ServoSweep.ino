#include "ArduinoServoDriver.h"
#include "ServoController.h"

// SG90 9g servo signal -> D9 (must be a PWM-capable pin on the Mega 2560).
// Power the servo from a separate 5V supply (not the board's 5V rail) and
// tie its ground to the Mega's GND. The board's 5V/USB rail is not rated
// for servo stall current and is the most common cause of "buzzing but
// not turning."
static constexpr uint8_t SERVO_PIN = 9;

ArduinoServoDriver servoDriver(SERVO_PIN);
ServoController servoController(servoDriver, 0, 180);

void setup()
{
    Serial.begin(115200);
    servoController.begin();
    Serial.println(F("Servo ready. Send an angle 0-180 over Serial."));
}

void loop()
{
    if (Serial.available() > 0) {
        int angle = Serial.parseInt();
        if (Serial.read() == '\n') { // consume trailing newline from parseInt
            servoController.setAngle(angle);
            Serial.print(F("Angle set to: "));
            Serial.println(servoController.currentAngle());
        }
    }
}
