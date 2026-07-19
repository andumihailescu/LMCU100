#pragma once

#include <cstdint>
#include "ecu_context/ecu_context.h"
#include "lmcu_commands_type.h"

namespace LMCUCommands
{
    void NOT_IMPLEMENTED(const uint8_t *, uint8_t, ECUContext *);
    void LMCU_SoftwareVersion(const uint8_t *, uint8_t, ECUContext *);
    void LMCU_SetIndicatorState(const uint8_t *, uint8_t, ECUContext *);
    void LMCU_SetExteriorLightsState(const uint8_t *, uint8_t, ECUContext *);
    void LMCU_SetBrakeState(const uint8_t *, uint8_t, ECUContext *);
    void LMCU_SetReverseLightState(const uint8_t *, uint8_t, ECUContext *);
}
