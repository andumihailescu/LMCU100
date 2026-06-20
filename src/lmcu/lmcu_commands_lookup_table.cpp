#include "lmcu/lmcu_commands_lookup_table.h"
#include "lmcu/lmcu_commands.h"

namespace LMCUCommandsLookupTable
{
    const CommandEntry commands[MAX_CMDS] =
        {
            {0x00, LMCUCommands::NOT_IMPLEMENTED, 0, false},
            {0x01, LMCUCommands::LMCU_SoftwareVersion, 0, false},
            {0x02, LMCUCommands::LMCU_SetTaillightsBrightness, 2, false},
            {0x03, LMCUCommands::LMCU_ActivateTurnSignal, 2, false},
    };
}