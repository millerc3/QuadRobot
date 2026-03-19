// Pca9685Driver

#pragma once

#include "Adafruit_PWMServoDriver.h"

#include <Array>
#include "drivers/IServoDriver.h"

class Pca9685Driver : public IServoDriver {
public:
    Pca9685Driver();

    static constexpr uint8_t MaxChannels = 16;

    void init() override;

    void writeAngle(uint8_t channel, float angle) override;
    void enable(uint8_t channel) override;
    void disable(uint8_t channel) override;

    bool isValidAngle(float angle);

    protected:
        Adafruit_PWMServoDriver _pwm = Adafruit_PWMServoDriver(0x40);
        std::array<float, MaxChannels> _angles{};
};