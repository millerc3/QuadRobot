#include "Arduino.h"
#include "Adafruit_PWMServoDriver.h"
#include "drivers/Pca9685Driver.h"

Pca9685Driver::Pca9685Driver() {
    _enabled.fill(false);
    _angles.fill(0.0f);
}

void Pca9685Driver::init() {
    _pwm.begin();
    _pwm.setPWMFreq(50);
    Wire.setClock(400000);
}

bool Pca9685Driver::isValidAngle(float angle) {
    return (angle >= 0.f && angle <= 180.f);
}

inline uint16_t angleToPcaTicks(float angle,
                                float minPulseUs = 500.0f,
                                float maxPulseUs = 2500.0f,
                                float periodUs = 20000.0f,
                                uint16_t resolution = 4096) {
    
    if (angle < 0.0f) angle = 0.0f;
    if (angle > 180.0f) angle = 180.0f;

    float pulseWidthUs = minPulseUs + (angle / 180.0f) * (maxPulseUs - minPulseUs);
    uint16_t ticks = static_cast<uint16_t>((pulseWidthUs / periodUs) * resolution);
    return ticks;
}

void Pca9685Driver::writeAngle(uint8_t channel, float angle) {

    if (channel >= MaxChannels) {
        Serial.print("Requesting a bad channel for servo on pin ");
        Serial.println(channel);
        return;
    }
    if (!_enabled[channel]) {
        // Serial.print("Channel ");
        // Serial.print(channel);
        // Serial.println(" is disabled, skipping writeAngle");
        return;
    }
    if (!isValidAngle(angle)) {
        Serial.print("Channel ");
        Serial.print(channel);
        Serial.println(" requested invalid angle, skipping writeAngle");
        return;
    }

    _pwm.setPWM(channel, 0, angleToPcaTicks(angle));
    _angles[channel] = angle;
}

void Pca9685Driver::enable(uint8_t channel) {
    if (channel >= MaxChannels) return;

    _enabled[channel] = true;
    _pwm.setPWM(channel, 0, _angles[channel]);
}

void Pca9685Driver::disable(uint8_t channel) {
    if (channel >= MaxChannels) return;

    _enabled[channel] = false;
}