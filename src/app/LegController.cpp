
#include "app/LegController.h"


void LegController::applyServoHoming() {
    if (!_initialized || _servosHomed) return;

    _hipServo.writeAngle(90);
    Serial.println("Writing 90-degrees to Hip");

    _kneeServo.writeAngle(90);
    Serial.println("Writing 90-degrees to Knee");

    _footServo.writeAngle(90);
    Serial.println("Writing 90-degrees to Foot");

    _servosHomed = true;
}

void LegController::init(IServoDriver& driver, uint8_t servoChannelStartIndex) {
    driver.init();

    _hipServo.attachDriver(driver, servoChannelStartIndex + 0);
    _hipServo.enable();
    _kneeServo.attachDriver(driver, servoChannelStartIndex + 1);
    _kneeServo.enable();
    _footServo.attachDriver(driver, servoChannelStartIndex + 2);
    _footServo.enable();

    _initialized = true;
}

void LegController::update(uint32_t dt) {
    applyHipAngle();
    applyKneeAngle();
    applyFootAngle();

    // _hipServo.update(dt);
    // _kneeServo.update(dt);
    // _footServo.update(dt);

    
}

float clamp(float v) {
    return max(-1.0f, min(1.0f, v));
}

void LegController::seek(Vector3 pos) {
    seek(pos.x, pos.y, pos.z);
}

/// @brief Tell the leg to place it's foot on the supplied X,Y,Z coordinates
/// such that XZ plane is the floor (Z is forward, X is right)
/// [LOCAL TO HIP JOINT]
void LegController::seek(float x, float y, float z) {
    
    float expr = 0.0f;

    float Hx = 0;
    float Hy = 0;
    float Hz = 0;
    float Hdx = x - Hx;
    float Hdy = y - Hy;
    float Hdz = z - Hz;
    

    // Get Hip angle
    float gamma = atan2(Hdz, Hdx);
    hipAngle = RAD_TO_DEG * gamma;


    // Get Knee angle
    float Kx = Hx + l0_len;
    float Ky = Hy;
    float Kdx = x - Kx;
    float Kdy = y - Ky;
    float Rxy = sqrt(pow(Kdx, 2) + pow(Kdy, 2));

    float Rmax = l1_len + l2_len;
    if (Rxy > Rmax) {
        Rxy = Rmax;
    }

    bool wantKneeUp = (y - Hy) < 0;

    expr = (l1_len * l1_len + Rxy * Rxy - l2_len * l2_len) / (2.0f * l1_len * Rxy);
    float a = acos( clamp(expr) );
    float theta = atan2(Kdy, Kdx);
    float kneeUp = theta + a;
    float kneeDown = theta - a;
    float alpha = wantKneeUp ? kneeUp : kneeDown;
    kneeAngle = RAD_TO_DEG * alpha;
    
    
    // Get Foot Angle
    expr = (l1_len * l1_len + l2_len * l2_len - Rxy * Rxy) / (2.0f * l1_len * l2_len);
    float b = acos( clamp(expr) );
    float beta = wantKneeUp ? b - PI : PI - b;
    footAngle = RAD_TO_DEG * beta;
}

void LegController::applyHipAngle() {
    float angle = hipAngle;
    if (!isRightLeg) angle *= -1;

    if (angle > 30.0f) angle = 30.0f;
    if (angle < -30.0f) angle = -30.0f;

    _hipServo.writeAngle(angle + 90.0f);
}

void LegController::applyHipAngle(float angle) {
    hipAngle = angle;
    applyHipAngle();
}

void LegController::applyKneeAngle() {
    float angle = kneeAngle;
    if (!isRightLeg) angle *= -1;
    if (angle > 90.0f) angle = 90.0f;
    if (angle < -90.0f) angle = -90.0f;

    _kneeServo.writeAngle(angle + 90.0f);
}

void LegController::applyKneeAngle(float angle) {
    kneeAngle = angle;
    applyKneeAngle();
}

void LegController::applyFootAngle() {
    float angle = footAngle;
    if (!isRightLeg) angle *= -1;
    if (angle > 90.0f) angle = 90.0f;
    if (angle < -90.0f) angle = -90.0f;

    _footServo.writeAngle(90.0f - angle);
}

void LegController::applyFootAngle(float angle) {
    footAngle = angle;
    applyFootAngle();
}

void LegController::WaveLegManual(uint32_t dt) {
    static uint32_t waveDuration = 0;

    waveDuration += dt;

    // for the first .5s set both to 45
    if (waveDuration < 500) {
        kneeAngle = 45.0f;
        footAngle = 45.0f;

        return;
    }

    // for 1 more second, go to -45 each
    if (waveDuration < 1500) {
        kneeAngle = -45.0f;
        footAngle = -45.0f;

        return;
    }
    

    // after .5s, reset
    if (waveDuration >= 2000) {
        waveDuration = 0;

        return;
    }
}

