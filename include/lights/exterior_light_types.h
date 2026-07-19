#pragma once

#include <cstddef>
#include <cstdint>

enum class ExteriorLightMode : uint8_t
{
    Off = 0,
    Drl = 1,
    Positions = 2,
    LowBeam = 3
};

enum class ExteriorLightStateField : std::size_t
{
    Mode = 0,
    FrontProjectors = 1,
    FrontFog = 2,
    RearFog = 3,
    HighBeam = 4
};

// Command 0x04 payload snapshot:
// [mode, frontProjectors, frontFog, rearFog, highBeam].
constexpr std::size_t EXTERIOR_LIGHT_STATE_PAYLOAD_LENGTH = 5;

struct ExteriorLightState
{
    ExteriorLightMode mode = ExteriorLightMode::Off;
    bool frontProjectors = false;
    bool frontFog = false;
    bool rearFog = false;
    bool highBeam = false;
};

constexpr bool isExteriorLightModeValid(ExteriorLightMode mode)
{
    return mode == ExteriorLightMode::Off ||
           mode == ExteriorLightMode::Drl ||
           mode == ExteriorLightMode::Positions ||
           mode == ExteriorLightMode::LowBeam;
}

constexpr bool decodeExteriorLightState(
    const uint8_t *payload,
    std::size_t payloadLength,
    ExteriorLightState &state)
{
    if (payload == nullptr ||
        payloadLength != EXTERIOR_LIGHT_STATE_PAYLOAD_LENGTH)
    {
        return false;
    }

    const uint8_t mode =
        payload[static_cast<std::size_t>(ExteriorLightStateField::Mode)];
    const uint8_t frontProjectors = payload[static_cast<std::size_t>(
        ExteriorLightStateField::FrontProjectors)];
    const uint8_t frontFog = payload[static_cast<std::size_t>(
        ExteriorLightStateField::FrontFog)];
    const uint8_t rearFog = payload[static_cast<std::size_t>(
        ExteriorLightStateField::RearFog)];
    const uint8_t highBeam = payload[static_cast<std::size_t>(
        ExteriorLightStateField::HighBeam)];

    if (mode > static_cast<uint8_t>(ExteriorLightMode::LowBeam) ||
        frontProjectors > 1U || frontFog > 1U ||
        rearFog > 1U || highBeam > 1U)
    {
        return false;
    }

    state = {
        static_cast<ExteriorLightMode>(mode),
        frontProjectors == 1U,
        frontFog == 1U,
        rearFog == 1U,
        highBeam == 1U,
    };
    return true;
}
