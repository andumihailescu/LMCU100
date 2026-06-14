#pragma once

#include "lights/lights_manager.h"
#include "can/can_manager.h"
#include <cstdint>

class App
{

private:
    // CAN
    CANManager can;

public:
    App();

    void init();

    void update();
};