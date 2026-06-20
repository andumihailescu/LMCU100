#pragma once
#include "ecu_context/ecu_context.h"
#include "lights/lights_manager.h"
#include "can/can_manager.h"
#include <cstdint>

class App
{

private:
    repeating_timer timer;
    ECUContext m_ctx;
    CANManager can;
    LightsManager lights;

public:
    App();

    void init();

    void update();
};