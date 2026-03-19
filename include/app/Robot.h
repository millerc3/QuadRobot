// Robot.h

#pragma once
#include <Arduino.h>
#include <array>

#include "drivers/Pca9685Driver.h"

#include "app/RobotConfig.h"
#include "app/LegController.h"

class Robot {
public:
    Robot();

    /// @brief Tell all the motors to go to the 90-degree position
    // This function should be ran only when the servos are not connected
    //  to the horns. The horns will not be accurately placed if the
    //  servos aren't set to 90 at first
    void ApplyServoHome();

    void testRightWalking(uint32_t dt);
    void testLeftWalking(uint32_t dt);
    void testRightFrontLeg(uint32_t dt);
    /// @brief In local terms w.r.t the leg
    void setRightFrontLegPos(float x, float y, float z) {
        legFR.seek(x + legFR.getXOffset() , y + legFR.getYOffset(), z);
    }
    

    void init();
    void update(uint32_t dt);
    Vector3 calculateLegGait(uint32_t dt, Leg_t legIndex);

private:
    LegController legFR = LegController(true, 28.0f, 90.0f, 53.0f, 40.0f, 44.0f, 47.0f);
    LegController legBR = LegController(true, 28.0f, 90.0f, -53.0f, 40.0f, 44.0f, 47.0f);
    LegController legFL = LegController(false, -28.0f, 90.0f, 53.0f, 40.0f, 44.0f, 47.0f);
    LegController legBL = LegController(false, -28.0f, 90.0f, -53.0f, 40.0f, 44.0f, 47.0f);

    Pca9685Driver _driver;
    bool _initialized = false;
    
};