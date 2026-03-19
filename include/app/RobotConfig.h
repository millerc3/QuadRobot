// RobotConfig.h

#pragma once

enum Leg_t {
    FRONT_LEFT,
    FRONT_RIGHT,
    BACK_LEFT,
    BACK_RIGHT,
};

struct Vector3 {
    Vector3(float _x, float _y, float _z) {
        x = _x;
        y = _y;
        z = _z;
    }
    Vector3() {
        x = 0;
        y = 0;
        z = 0;
    }

    float x = 0;
    float y = 0;
    float z = 0;
};