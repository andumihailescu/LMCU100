#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace LightsConfig
{
    struct OutputConfig
    {
        uint8_t pin;
        // true: a high GPIO level turns the transistor/light ON.
        bool activeHigh;
    };

    namespace Pwm
    {
        // TOP 999 gives a convenient command range of 0..1000.
        constexpr uint16_t Top = 999;
        constexpr uint16_t MaxLevel = Top + 1;
        constexpr float ClockDivider = 150.0f;

        constexpr uint16_t clampLevel(uint32_t level)
        {
            return level > MaxLevel
                       ? MaxLevel
                       : static_cast<uint16_t>(level);
        }

        constexpr uint16_t hardwareLevel(
            const OutputConfig &output,
            uint32_t logicalLevel)
        {
            const uint16_t boundedLevel = clampLevel(logicalLevel);
            return output.activeHigh
                       ? boundedLevel
                       : static_cast<uint16_t>(MaxLevel - boundedLevel);
        }
    }

    namespace Outputs
    {
        // GP22 and GP26 are the existing LMCU100 indicator assignments.
        constexpr OutputConfig LeftIndicator{22, true};
        constexpr OutputConfig RightIndicator{26, true};

        // Each left/right lamp pair below is wired to one shared GPIO.
        // Assignments remain provisional until matched to the PCB pinout.
        constexpr OutputConfig DrlPositions{2, true};
        constexpr OutputConfig LowHighBeam{4, true};
        constexpr OutputConfig FrontProjectorsFog{5, true};

        // RearLight and BrakeLight are individual LED strips. RearFog is a
        // third, fully independent output and never aliases RearLight. The
        // left/right reverse lamps share one output.
        constexpr OutputConfig RearLight{3, true};
        constexpr OutputConfig BrakeLight{7, true};
        constexpr OutputConfig RearFog{8, true};
        constexpr OutputConfig ReverseLight{9, true};
    }

    struct BaseModeLevels
    {
        uint16_t drlPositions;
        uint16_t lowHighBeam;
    };

    namespace Intensities
    {
        // Initial calibration in the 0..Pwm::MaxLevel range. Adjust these
        // values after measuring the lamps and transistor stages on the PCB.
        constexpr uint16_t Indicator = 500;
        constexpr uint16_t Drl = 1000;
        constexpr uint16_t Positions = 500;
        constexpr uint16_t LowBeam = 500;
        constexpr uint16_t HighBeam = 1000;
        constexpr uint16_t FrontProjectors = 1000;
        constexpr uint16_t FrontFog = 500;
        constexpr uint16_t RearLightPositions = 250;
        constexpr uint16_t RearLightLowBeam = 500;
        constexpr uint16_t RearLightBrake = 1000;
        constexpr uint16_t BrakeLight = 1000;
        constexpr uint16_t RearFog = 1000;
        constexpr uint16_t ReverseLight = 1000;
    }

    namespace ModeLevels
    {
        // Low-beam mode keeps the shared DRL/positions LEDs at their
        // positions intensity while enabling the main lamps at low intensity.
        constexpr BaseModeLevels Off{0, 0};
        constexpr BaseModeLevels Drl{Intensities::Drl, 0};
        constexpr BaseModeLevels Positions{Intensities::Positions, 0};
        constexpr BaseModeLevels LowBeam{
            Intensities::Positions,
            Intensities::LowBeam,
        };
    }

    namespace Detail
    {
        constexpr std::array<OutputConfig, 9> AllOutputs = {
            Outputs::LeftIndicator,
            Outputs::RightIndicator,
            Outputs::DrlPositions,
            Outputs::RearLight,
            Outputs::LowHighBeam,
            Outputs::FrontProjectorsFog,
            Outputs::BrakeLight,
            Outputs::RearFog,
            Outputs::ReverseLight,
        };

        constexpr bool isUsablePico2WPin(uint8_t pin)
        {
            // GP16..19 are used by the MCP2515 SPI connection. GP23..25 and
            // GP29 are not exposed as general-purpose pins on Pico 2 W.
            return pin <= 15U ||
                   (pin >= 20U && pin <= 22U) ||
                   (pin >= 26U && pin <= 28U);
        }

        constexpr uint8_t pwmResource(uint8_t pin)
        {
            // On RP2350A GPIOs below 32 repeat the same PWM slice/channel
            // after 16 pins (for example GP6 aliases GP22).
            return pin & 0x0FU;
        }

        constexpr bool hasValidUniqueOutputs()
        {
            for (std::size_t i = 0; i < AllOutputs.size(); ++i)
            {
                if (!isUsablePico2WPin(AllOutputs[i].pin))
                {
                    return false;
                }

                for (std::size_t j = i + 1; j < AllOutputs.size(); ++j)
                {
                    if (AllOutputs[i].pin == AllOutputs[j].pin ||
                        pwmResource(AllOutputs[i].pin) ==
                            pwmResource(AllOutputs[j].pin))
                    {
                        return false;
                    }
                }
            }

            return true;
        }

        constexpr bool isLevelValid(uint16_t level)
        {
            return level <= Pwm::MaxLevel;
        }

        constexpr bool areModeLevelsValid(const BaseModeLevels &levels)
        {
            return isLevelValid(levels.drlPositions) &&
                   isLevelValid(levels.lowHighBeam);
        }
    }

    static_assert(
        Detail::hasValidUniqueOutputs(),
        "Light GPIOs must be usable and map to unique RP2350 PWM outputs");
    static_assert(
        Detail::isLevelValid(Intensities::Indicator) &&
            Detail::isLevelValid(Intensities::Drl) &&
            Detail::isLevelValid(Intensities::Positions) &&
            Detail::isLevelValid(Intensities::LowBeam) &&
            Detail::isLevelValid(Intensities::HighBeam) &&
            Detail::isLevelValid(Intensities::FrontProjectors) &&
            Detail::isLevelValid(Intensities::FrontFog) &&
            Detail::isLevelValid(Intensities::RearLightPositions) &&
            Detail::isLevelValid(Intensities::RearLightLowBeam) &&
            Detail::isLevelValid(Intensities::RearLightBrake) &&
            Detail::isLevelValid(Intensities::BrakeLight) &&
            Detail::isLevelValid(Intensities::RearFog) &&
            Detail::isLevelValid(Intensities::ReverseLight) &&
            Detail::areModeLevelsValid(ModeLevels::Off) &&
            Detail::areModeLevelsValid(ModeLevels::Drl) &&
            Detail::areModeLevelsValid(ModeLevels::Positions) &&
            Detail::areModeLevelsValid(ModeLevels::LowBeam),
        "Light PWM intensities must be in the 0..MaxLevel range");
    static_assert(
        Intensities::Drl != Intensities::Positions &&
            Intensities::LowBeam != Intensities::HighBeam &&
            Intensities::FrontProjectors != Intensities::FrontFog,
        "Functions sharing a GPIO must use distinct PWM intensities");
    static_assert(
        Intensities::RearLightPositions > 0 &&
            Intensities::RearLightPositions < Intensities::RearLightLowBeam &&
            Intensities::RearLightLowBeam < Intensities::RearLightBrake &&
            Intensities::BrakeLight > 0,
        "RearLight must increase from Positions to LowBeam to Brake");
    static_assert(
        Intensities::ReverseLight > 0,
        "ReverseLight ON intensity must be greater than zero");
}
