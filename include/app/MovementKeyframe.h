
#pragma once

#include "cstdint"

#include "app/RobotConfig.h"

struct MovementKeyframe {
    float x;
    float y;
    float z;
    uint32_t durationMs;
};