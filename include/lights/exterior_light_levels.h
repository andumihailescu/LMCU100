#pragma once

#include <cstdint>

#include "config/lights_config.h"
#include "lights/exterior_light_types.h"

struct ExteriorLightOutputLevels
{
    // One level per physical GPIO; left/right lamps are wired together.
    uint16_t drlPositions = 0;
    uint16_t lowHighBeam = 0;
    uint16_t frontProjectorsFog = 0;
    uint16_t rearFog = 0;
};

constexpr LightsConfig::BaseModeLevels exteriorBaseModeLevels(
    ExteriorLightMode mode)
{
    switch (mode)
    {
    case ExteriorLightMode::Drl:
        return LightsConfig::ModeLevels::Drl;
    case ExteriorLightMode::Positions:
        return LightsConfig::ModeLevels::Positions;
    case ExteriorLightMode::LowBeam:
        return LightsConfig::ModeLevels::LowBeam;
    case ExteriorLightMode::Off:
    default:
        return LightsConfig::ModeLevels::Off;
    }
}

constexpr ExteriorLightOutputLevels resolveExteriorLightOutputLevels(
    const ExteriorLightState &state)
{
    const auto baseLevels = exteriorBaseModeLevels(state.mode);
    const uint16_t projectorLevel = state.frontProjectors
                                        ? LightsConfig::Intensities::FrontProjectors
                                        : uint16_t{0};
    const uint16_t frontFogLevel = state.fogLights
                                       ? LightsConfig::Intensities::FrontFog
                                       : uint16_t{0};

    // High beam selects the high intensity on the shared low/high output.
    // If both front functions are requested, the shared lamp uses the higher
    // of their two configured intensities.
    return {
        baseLevels.drlPositions,
        state.highBeam
            ? LightsConfig::Intensities::HighBeam
            : baseLevels.lowHighBeam,
        projectorLevel > frontFogLevel
            ? projectorLevel
            : frontFogLevel,
        state.fogLights
            ? LightsConfig::Intensities::RearFog
            : uint16_t{0},
    };
}
