#pragma once

#include <cstdint>
#include "mcp2515/mcp2515.h"
#include "lmcu/lmcu_commands.h"
#include "lmcu/lmcu_commands_lookup_table.h"

class CANManager
{
public:
    CANManager();

    bool init();

    void update();

private:
    MCP2515 can0;
    struct can_frame rx;
    bool sendFrame(
        uint16_t id,
        const uint8_t *data,
        uint8_t length);

    void onCanFrame(const uint8_t *frame, uint8_t len);
};