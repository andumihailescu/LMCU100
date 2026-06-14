#pragma once

#include <cstdint>

#define MAX_CMDS 256

namespace LMCUCommands
{
    using CommandHandler = void (*)(const uint8_t *, uint8_t);

    struct CommandEntry
    {
        uint8_t command_id;
        CommandHandler handler;
        uint8_t length;
        bool has_concatenated_data;
    };

    void NOT_IMPLEMENTED(const uint8_t *, uint8_t);
    void LMCU_SoftwareVersion(const uint8_t *, uint8_t);
    void LMCU_SET_TAILLIGHTS_BRIGHTNESS(const uint8_t *, uint8_t);

    extern const CommandEntry commands[MAX_CMDS];
}