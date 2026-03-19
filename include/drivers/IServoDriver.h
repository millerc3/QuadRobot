// IServoDriver.h

#pragma once

#include <cstdint>
#include <Array>

class IServoDriver {
    public:
        static constexpr uint8_t MaxChannels = 16;

        virtual ~IServoDriver() = default;

        virtual void init() = 0;
        virtual void writeAngle(uint8_t channel, float angle) = 0;
        virtual void enable(uint8_t channel) = 0;
        virtual void disable(uint8_t channel) = 0;

    protected:
        std::array<bool, MaxChannels> _enabled;
};
