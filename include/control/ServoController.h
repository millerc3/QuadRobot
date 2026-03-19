// ServoController.h

#pragma once

#include <Arduino.h>

#include "drivers/IServoDriver.h"


class ServoController {
public:
    ServoController();

    ServoController(uint8_t channel, IServoDriver& driver);

    void enable();
    void disable();
    void attachDriver(IServoDriver& driver, uint8_t channel) {
        Serial.print("Attached driver on channel ");
        Serial.println(channel);
        _channel = channel;
        _driver = &driver;
    }
    
    void writeAngle(int angle);
    void sweepTo(int targetAngle, uint32_t durationMs);
    bool isSweepComplete() const;
    void update(uint32_t deltaTimeMs);
    
    int getAngle() {
        return _currAngle;
    }

private:
    IServoDriver* _driver;
    uint8_t _enabled;
    uint8_t _channel;
    float _currAngle;
    float _targetAngle;
    float _stepPerUpdate;
    uint32_t _remainingTime;
};
