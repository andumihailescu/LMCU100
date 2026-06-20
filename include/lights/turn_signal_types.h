#pragma once
#include <cstdint>

enum class TurnSignalCommand : uint8_t
{
    LEFT = 0x01,
    RIGHT = 0x02,
    WARNING = 0x03
};

enum class TurnSignalState : uint8_t
{
    OFF = 0x00,
    ON = 0x01
};