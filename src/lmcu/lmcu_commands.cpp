#include "lmcu/lmcu_commands.h"

namespace LMCUCommands
{
    void NOT_IMPLEMENTED(const uint8_t *, uint8_t) {}

    void LMCU_SoftwareVersion(const uint8_t *, uint8_t)
    {
        // version logic
        int a = 0;
    }

    void LMCU_SET_TAILLIGHTS_BRIGHTNESS(const uint8_t *data, uint8_t len)
    {
        // logic to set tail light brightness
    }
}