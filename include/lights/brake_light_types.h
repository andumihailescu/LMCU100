#pragma once

#include <cstddef>
#include <cstdint>

// Command 0x05 payload: [brakeActive].
constexpr std::size_t BRAKE_STATE_PAYLOAD_LENGTH = 1;

struct BrakeState
{
    bool active = false;
};

constexpr bool decodeBrakeState(
    const uint8_t *payload,
    std::size_t payloadLength,
    BrakeState &state)
{
    if (payload == nullptr || payloadLength != BRAKE_STATE_PAYLOAD_LENGTH ||
        payload[0] > 1U)
    {
        return false;
    }

    state = {payload[0] == 1U};
    return true;
}
