#pragma once

#include <cstdint>
#include "ecu_context/ecu_context.h"
#include "lmcu_commands_type.h"

namespace LMCUCommands
{
    void NOT_IMPLEMENTED(const uint8_t *, uint8_t, ECUContext *);
    void LMCU_SoftwareVersion(const uint8_t *, uint8_t, ECUContext *);
    void LMCU_SetTaillightsBrightness(const uint8_t *, uint8_t, ECUContext *);
    void LMCU_ActivateTurnSignal(const uint8_t *, uint8_t, ECUContext *);
}