#pragma once

#include <cstdint>
#include "lmcu_commands_type.h"

#define MAX_CMDS 256

namespace LMCUCommandsLookupTable
{
    struct CommandEntry
    {
        uint8_t command_id;
        CommandHandler handler;
        uint8_t length;
        bool has_concatenated_data;
    };
    extern const CommandEntry commands[MAX_CMDS];
}