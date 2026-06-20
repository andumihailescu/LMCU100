#pragma once

class LightsManager;
class CANManager;

struct ECUContext
{
    LightsManager *lights = nullptr;
    CANManager *can = nullptr;

    ECUContext() = default;

    bool isValid() const
    {
        return lights != nullptr && can != nullptr;
    }
};