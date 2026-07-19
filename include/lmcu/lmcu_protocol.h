#pragma once

#include <cstdint>

namespace LMCUProtocol
{
    constexpr uint16_t ResponseCanId = 0x100;
    constexpr uint16_t CommandCanId = 0x101;

    namespace CommandId
    {
        constexpr uint8_t NotImplemented = 0x00;
        constexpr uint8_t SoftwareVersion = 0x01;
        constexpr uint8_t Reserved = 0x02;
        constexpr uint8_t SetIndicatorState = 0x03;
        constexpr uint8_t SetExteriorLightsState = 0x04;
        constexpr uint8_t SetBrakeState = 0x05;
        constexpr uint8_t SetReverseLightState = 0x06;
    }
}
