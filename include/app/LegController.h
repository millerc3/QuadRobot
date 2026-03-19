// LegController.h

#pragma once

#include <Arduino.h>
#include <array>

#include "app/RobotConfig.h"
#include "drivers/Pca9685Driver.h"
#include "control/ServoController.h"

class LegController {
public:
    LegController() : xOffset(0), yOffset(0), zOffset(0), l0_len(0), l1_len(0), l2_len(0) {}

    LegController(bool isRightLeg, float xOffset, float yOffset, float zOffset, float link0Len, float link1Len, float link2Len)
                    : isRightLeg(isRightLeg), xOffset(xOffset), yOffset(yOffset), l0_len(link0Len), l1_len(link1Len), l2_len(link2Len) {}

    void init(IServoDriver& driver, uint8_t servoChannelStartIndex);
    void update(uint32_t dt);
    void applyServoHoming();
    void seek(float x, float y, float z);
    void seek(Vector3 pos);

    void applyHipAngle();
    void applyKneeAngle();
    void applyFootAngle();

    void applyHipAngle(float angle);
    void applyKneeAngle(float angle);
    void applyFootAngle(float angle);

    float getXOffset() {
        return xOffset;
    }
    float getYOffset() {
        return yOffset;
    }
    float getMaxReach() {
        return (l0_len + l1_len + l2_len) * .95f;
    }
    float getMinReach() {
        return l0_len + sqrt(pow(l1_len, 2) + pow(l2_len, 2));
    }


    void WaveLegManual(uint32_t dt);

private:
    bool isRightLeg = true;

    float xOffset;
    float yOffset;
    float zOffset;
    float l0_len;
    float l1_len;
    float l2_len;
    float hipAngle = 0;
    float kneeAngle = 0;
    float footAngle = 0;

    uint8_t servoChannelStartIndex = 0;
    ServoController _hipServo;
    ServoController _kneeServo;
    ServoController _footServo;

    // static constexpr uint8_t _numServos = 3;
    // std::array<ServoController, _numServos> _servoControllers;
    bool _servosHomed = false;
    bool _initialized = false;

};