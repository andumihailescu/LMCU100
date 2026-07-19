#pragma once

#include "config/lights_config.h"
#include "lights/brake_light_types.h"
#include "lights/exterior_light_types.h"
#include "lights/reverse_light_types.h"
#include "lights/turn_signal_types.h"
#include "pico/types.h"

class LightsManager
{
private:
    struct PwmOutput
    {
        LightsConfig::OutputConfig config;
        uint slice = 0;
        uint channel = 0;
    };

    PwmOutput leftIndicator{LightsConfig::Outputs::LeftIndicator};
    PwmOutput rightIndicator{LightsConfig::Outputs::RightIndicator};
    PwmOutput drlPositions{LightsConfig::Outputs::DrlPositions};
    PwmOutput rearLight{LightsConfig::Outputs::RearLight};
    PwmOutput lowHighBeam{LightsConfig::Outputs::LowHighBeam};
    PwmOutput frontProjectorsFog{LightsConfig::Outputs::FrontProjectorsFog};
    PwmOutput brakeLight{LightsConfig::Outputs::BrakeLight};
    PwmOutput rearFog{LightsConfig::Outputs::RearFog};
    PwmOutput reverseLight{LightsConfig::Outputs::ReverseLight};

    ExteriorLightState exteriorLightState{};
    BrakeState brakeState{};
    ReverseLightState reverseLightState{};

    struct TurnSignal
    {
        bool enabled = false;
        bool output = false;
        bool justEnabled = false;
        bool lastCmdState = false;
        uint32_t lastToggle = 0;

        uint16_t onTime = 70;
        uint16_t offTime = 30;
    };
    TurnSignal left;
    TurnSignal right;
    TurnSignal hazard;

    void initPwmOutput(PwmOutput &output, uint32_t &sliceMask);
    void setPwmLevel(const PwmOutput &output, uint32_t level);
    void applyExteriorLightState();
    void applyRearLightState();
    void applyReverseLightState();
    void setTurnSignalRequest(TurnSignal &signal, bool enabled);

public:
    LightsManager();

    void init();
    void setIndicatorState(const IndicatorState &state);
    void setExteriorLightsState(const ExteriorLightState &state);
    void setBrakeState(const BrakeState &state);
    void setReverseLightState(const ReverseLightState &state);
    void update(uint32_t now);
    void turnSignal_Update(TurnSignal &s, uint32_t now);
    void setLeftTurnLightsState(uint32_t brightness);
    void setRightTurnLightsState(uint32_t brightness);
};
