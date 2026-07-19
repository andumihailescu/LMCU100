#pragma once

#include <cstddef>
#include <cstdint>

// Command 0x06 payload: [reverseActive].
constexpr std::size_t REVERSE_LIGHT_STATE_PAYLOAD_LENGTH = 1;

struct ReverseLightState
{
    bool active = false;
};

constexpr bool decodeReverseLightState(
    const uint8_t *payload,
    std::size_t payloadLength,
    ReverseLightState &state)
{
    if (payload == nullptr ||
        payloadLength != REVERSE_LIGHT_STATE_PAYLOAD_LENGTH ||
        payload[0] > 1U)
    {
        return false;
    }

    state = {payload[0] == 1U};
    return true;
}
