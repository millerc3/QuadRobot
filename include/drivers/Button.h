// Button.h

#include "Arduino.h"

class Button {
public:
    enum class Mode_t {
        INTERNAL_PULLUP,
        INTERNAL_PULLDOWN,
        EXTERNAL_PULLDOWN,
        EXTERNAL_PULLUP,
    };


    Button(uint8_t pin, Mode_t pinMode, unsigned long debounceMs = 50) 
        : _pin(pin), _pinMode(pinMode), _debounceDelay(debounceMs) {}

    void init() {
        switch (_pinMode) {
            case Mode_t::INTERNAL_PULLUP:
                pinMode(_pin, INPUT_PULLUP);
                _pressedState = LOW;
                break;
            case Mode_t::INTERNAL_PULLDOWN:
                pinMode(_pin, INPUT_PULLDOWN);
                _pressedState = HIGH;
                break;
            case Mode_t::EXTERNAL_PULLUP:
                pinMode(_pin, INPUT);
                _pressedState = LOW;
                break;
            case Mode_t::EXTERNAL_PULLDOWN:
                pinMode(_pin, INPUT);
                _pressedState = HIGH;
                break;
        }

        _lastStableState = digitalRead(_pin);
        _lastReading = _lastStableState;
    }

    void update() {
        int reading = digitalRead(_pin);

        if (reading != _lastReading) {
            _lastBounceTime = millis();
        }

        if ((millis() - _lastBounceTime) > _debounceDelay) {

            // Only update stable state if it changed
            if (reading != _lastStableState) {
                _lastStableState = reading;

                // Detect rising edge (button pressed)
                if (_lastStableState == _pressedState) {
                    _wasPressed = true;
                }
            }
        }

        _lastReading = reading;
    }

    bool wasPressed() {
        if (_wasPressed) {
            _wasPressed = false;
            return true;
        }
        return false;
    }

private:
    uint8_t _pin;
    Mode_t _pinMode;

    int _pressedState = LOW;

    unsigned long _debounceDelay;
    unsigned long _lastBounceTime = 0;

    int _lastStableState = HIGH;
    int _lastReading = HIGH;


    bool _wasPressed = false;

};