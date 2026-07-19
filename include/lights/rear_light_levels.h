#pragma once

#include <cstdint>

#include "config/lights_config.h"
#include "lights/brake_light_types.h"
#include "lights/exterior_light_types.h"

struct RearLightOutputLevels
{
    uint16_t rearLight = 0;
    uint16_t brakeLight = 0;
};

constexpr RearLightOutputLevels resolveRearLightOutputLevels(
    ExteriorLightMode mode,
    const BrakeState &brakeState)
{
    const uint16_t modeLevel =
        mode == ExteriorLightMode::Positions
            ? LightsConfig::Intensities::RearLightPositions
            : (mode == ExteriorLightMode::LowBeam
                   ? LightsConfig::Intensities::RearLightLowBeam
                   : uint16_t{0});

    return {
        brakeState.active
            ? LightsConfig::Intensities::RearLightBrake
            : modeLevel,
        brakeState.active
            ? LightsConfig::Intensities::BrakeLight
            : uint16_t{0},
    };
}
