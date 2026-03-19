

#include "app/Robot.h"

Robot::Robot() {

}

void Robot::init() {
    legFR.init(_driver, 4);
    legBR.init(_driver, 0);

    legFL.init(_driver, 12);
    legBL.init(_driver, 8);

    _initialized = true;
}

void Robot::update(uint32_t dt) {

    testRightWalking(dt);
    testLeftWalking(dt);
    
    
    legFR.update(dt);
    legBR.update(dt);
    legFL.update(dt);
    legBL.update(dt);
}

void Robot::ApplyServoHome() {
    if (!_initialized) return;

    legFR.applyServoHoming();
    legBR.applyServoHoming();

    legFL.applyServoHoming();
    legBL.applyServoHoming();
}

float max(float a, float b) {
    if (a >= b) return a;
    return b;
}

Vector3 Robot::calculateLegGait(uint32_t dt, Leg_t legIndex) {
    Vector3 ret;

    float speed = 1.0f;

    static float t = 0;
    t += dt * 0.001f * speed;
    float frontRightOffset = 0.0f;
    float frontLeftOffset = PI;
    float backRightOffset = PI / 2.0f;
    float backLeftOffset = 3.0f *PI / 2.0f;
    float phase = 0.0f;

    float strideDuration = 1.0f;
    float strideLength = 55.0f;
    float strideHeight = 30.0f;
    // yOffset = distance between ground and hip
    float floorHeight;

    switch (legIndex) {
        case Leg_t::FRONT_RIGHT:
            floorHeight = -legFR.getYOffset();
            phase = 0.0f;
            break;
        case Leg_t::BACK_RIGHT:
            floorHeight = -legBR.getYOffset();
            phase = 2.0f * PI / 3.0f;
            break;
        case Leg_t::FRONT_LEFT:
            floorHeight = -legFL.getYOffset();
            phase = PI / 3.0f;
            break;
        case Leg_t::BACK_LEFT:
            floorHeight = -legBL.getYOffset();
            phase = PI;
            break;
    }

    // TODO: multiply x by -1 when supporting left legs
    float x = 75.0;
    // if (legIndex == Leg_t::FRONT_LEFT || legIndex == Leg_t::BACK_LEFT) {
    //     x *= -1;
    // }
    float y = strideHeight * sin(strideDuration * t - phase) + floorHeight;
    y = max(y, floorHeight);
    float z = strideLength / 2.0f * -sin(strideDuration * t - phase + PI/2.0f);

    ret.x = x;
    ret.y = y;
    ret.z = z;

    return ret;
}

void Robot::testRightWalking(uint32_t dt) {
    
    Vector3 FR_pos = calculateLegGait(dt, Leg_t::FRONT_RIGHT);
    Vector3 BR_pos = calculateLegGait(dt, Leg_t::BACK_RIGHT);

    legFR.seek(FR_pos);
    legBR.seek(BR_pos);
}

void Robot::testLeftWalking(uint32_t dt) {
    Vector3 FL_pos = calculateLegGait(dt, Leg_t::FRONT_LEFT);
    Vector3 BL_pos = calculateLegGait(dt, Leg_t::BACK_LEFT);

    legFL.seek(FL_pos);
    legBL.seek(BL_pos);
}

void Robot::testRightFrontLeg(uint32_t dt) {

    // legR1.applyHipAngle(45.0f);
    // legR1.applyKneeAngle(45.0f);
    // legR1.applyFootAngle(45.0f);


    float speed = 2.0f;

    static float t = 0;
    t += dt * 0.001f * speed;

    float x = 86.0f + 46.0f * sin(t);
    float y = -40.5f + 39.5f * sin(t);
    float z = 20.0f * sin(t);

    legFR.seek(x, y, z);

    // float Rmax = legR1.getMaxReach();
    // float Rmin = legR1.getMinReach();

    // float circleMidRadius = (Rmax + Rmin) * 0.5f;
    // float circleRadius = (Rmax - Rmin) * 0.5f;

    // // float localX = 70.0f; //circleMidRadius + cos(t) * circleRadius;
    // // float localY = sin(t) * 10.0f; // sin(t) * circleRadius;

    // float localX = 50.0f + sin(t) * 30.0f;
    // float localY = 40.0f + cos(t) * 30.0f;

    // legR1.seek(
    //     legR1.getXOffset() + localX,
    //     legR1.getYOffset() + localY,
    //     0
    // );
}

// void Robot::testRightFrontLeg(uint32_t dt) {
//     static float t = 0;
//     t += dt * 0.001f;

//     float circleMidX = (legR1.getMaxReach() + legR1.getMinReach())/2.0f;
//     float circleMidY = legR1.getYOffset();
//     float circleRadius = (legR1.getMaxReach() - legR1.getMinReach()) / 2.0f;
    
//     float x = legR1.getXOffset() + circleMidX + cos(t) * circleRadius;
//     float y = legR1.getYOffset() + circleMidY + sin(t) * circleRadius;
//     float z = 0;
//     legR1.seek(x, y, z);
// }