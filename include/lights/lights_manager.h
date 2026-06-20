#pragma once

#include "pico/types.h"

#define LEFT_SIGNAL_PIN 22
#define RIGHT_SIGNAL_PIN 26

class LightsManager
{
private:
    uint left_pwm_slice;
    uint left_pwm_channel;
    uint right_pwm_slice;
    uint right_pwm_channel;

    uint32_t currentBrightness = 0;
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

public:
    LightsManager();

    void init();
    void setBrightness(uint32_t brightness);
    void setTurnSignalLeft(uint8_t state);
    void setTurnSignalRight(uint8_t state);
    void setHazardLights(uint8_t state);
    void update(uint32_t now);
    void turnSignal_Update(TurnSignal &s, uint32_t now);
    void setLeftTurnLightsState(uint32_t brightness);
    void setRightTurnLightsState(uint32_t brightness);
    uint32_t getBrightness();
};