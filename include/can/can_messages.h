#pragma once

#include <cstdint>

namespace CANMessages
{

    constexpr uint16_t HEARTBEAT_ID = 0x100;
    constexpr uint16_t LIGHT_COMMAND_ID = 0x101;
    constexpr uint16_t LIGHT_STATUS_ID = 0x102;

    // tipuri lumini
    enum LightId : uint8_t
    {
        FRONT = 0,
        TAIL = 1,
        TURN_LEFT = 2,
        TURN_RIGHT = 3,
        HAZARD = 4
    };

    // comenzi
    enum LightCommandType : uint8_t
    {
        OFF = 0,
        ON = 1,
        SET_BRIGHTNESS = 2,
        TOGGLE = 3
    };

    // stari
    enum LightState : uint8_t
    {
        INACTIVE = 0,
        ACTIVE = 1,
        FAULT = 2
    };

    struct Heartbeat
    {
        uint8_t majorVersion;
        uint8_t minorVersion;
        uint32_t uptimeMs;
    };

    struct LightCommand
    {
        uint8_t lightId;
        uint8_t command;

        uint16_t brightness;

        uint8_t reserved;
    };

    struct LightStatus
    {
        uint8_t lightId;

        uint16_t brightness;

        uint8_t status;
    };
}