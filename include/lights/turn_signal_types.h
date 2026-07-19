#pragma once

#include <cstddef>
#include <cstdint>

enum class IndicatorStateField : std::size_t
{
    Warning = 0,
    Left = 1,
    Right = 2
};

constexpr std::size_t INDICATOR_STATE_PAYLOAD_LENGTH = 3;

struct IndicatorState
{
    bool warning = false;
    bool left = false;
    bool right = false;
};

constexpr bool decodeIndicatorState(
    const uint8_t *payload,
    std::size_t payloadLength,
    IndicatorState &state)
{
    if (payload == nullptr ||
        payloadLength != INDICATOR_STATE_PAYLOAD_LENGTH)
    {
        return false;
    }

    const uint8_t warning =
        payload[static_cast<std::size_t>(IndicatorStateField::Warning)];
    const uint8_t left =
        payload[static_cast<std::size_t>(IndicatorStateField::Left)];
    const uint8_t right =
        payload[static_cast<std::size_t>(IndicatorStateField::Right)];

    if (warning > 1U || left > 1U || right > 1U ||
        (left == 1U && right == 1U))
    {
        return false;
    }

    state = {
        warning == 1U,
        left == 1U,
        right == 1U,
    };
    return true;
}
