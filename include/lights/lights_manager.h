#pragma once

#include "pico/types.h"

class LightsManager
{
private:
    uint pwm_slice;
    uint pwm_channel;

    uint32_t currentBrightness = 0;

public:
    LightsManager();

    void init(uint pin);
    void setBrightness(uint32_t brightness);

    uint32_t getBrightness();
    void off();
};