#include "control/ServoController.h"

ServoController::ServoController()
    : _driver(nullptr),
      _enabled(false),
      _channel(255),
      _currAngle(0),
      _targetAngle(0),
      _stepPerUpdate(0),
      _remainingTime(0)
{
    Serial.println("Default ServoController created");
}

ServoController::ServoController(uint8_t channel, IServoDriver& driver)
{
    _driver = &driver;
    _enabled = false;
    _channel = channel;
    _currAngle = 0;
    _targetAngle = 0;
    _stepPerUpdate = 0;
    _remainingTime = 0;

    Serial.print("ServoController created on channel ");
    Serial.println(_channel);
}

void ServoController::enable() {
    _driver->enable(_channel);
    _enabled = true;

    Serial.print("ServoController ");
    Serial.print(_channel);
    Serial.println(" enabled");
}

void ServoController::disable() {
    _driver->disable(_channel);
    _enabled = false;

    Serial.print("ServoController ");
    Serial.print(_channel);
    Serial.println(" disabled");
}

void ServoController::writeAngle(int angle) {
    if (!_enabled)
    {
        // Serial.print("Servo ");
        // Serial.print(_channel);
        // Serial.println(" writeAngle skipped because disabled");
    }

    _driver->writeAngle(_channel, angle);

    // Serial.print("Servo ");
    // Serial.print(_channel);
    // Serial.print(" writeAngle: ");
    // Serial.println(angle);
}

void ServoController::sweepTo(int targetAngle, uint32_t durationMs) {
    if (!_enabled)
    {
        // Serial.print("Servo ");
        // Serial.print(_channel);
        // Serial.println(" writeAngle skipped because disabled");
    }

    _targetAngle = targetAngle;
    _remainingTime = durationMs;

    if (durationMs == 0) {
        _currAngle = targetAngle;
        writeAngle(_currAngle);
        _stepPerUpdate = 0;
    }
    else {
        _stepPerUpdate = (_targetAngle - _currAngle) / static_cast<float>(durationMs);
    }

    // Serial.print("Servo ");
    // Serial.print(_channel);
    // Serial.print(" sweepTo ");
    // Serial.print(_targetAngle);
    // Serial.print(" over ");
    // Serial.print(durationMs);
    // Serial.println(" ms");
}

bool ServoController::isSweepComplete() const {
    return _remainingTime == 0;
}

void ServoController::update(uint32_t deltaTimeMs) {
    if (!_enabled) return;
    if (_remainingTime == 0) return;

    uint32_t dt = std::min(deltaTimeMs, _remainingTime);
    _currAngle += _stepPerUpdate * dt;
    _remainingTime -= dt;

    if ((_stepPerUpdate > 0 && _currAngle > _targetAngle) ||    // I have more time, but I've already arrived
        (_stepPerUpdate < 0 && _currAngle < _targetAngle))      // I have no time left, and I'm not even there yet
    {
        _currAngle = _targetAngle;
        _remainingTime = 0;
    }

    writeAngle(_currAngle);

    // Optional debug every update
    // Serial.print("Servo ");
    // Serial.print(_channel);
    // Serial.print(" current angle: ");
    // Serial.print(_currAngle);
    // Serial.print(" remainingTime: ");
    // Serial.println(_remainingTime);
}


