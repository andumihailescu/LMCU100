#include "can/can_manager.h"
#include <cstring>
#include "lmcu/lmcu_commands.h"
#include "lmcu/lmcu_commands_lookup_table.h"

CANManager::CANManager()
{
}

bool CANManager::init(ECUContext *ctx)
{
    can0.reset();
    can0.setBitrate(CAN_1000KBPS, MCP_8MHZ);
    can0.setNormalMode();
    m_ctx = ctx;
    return true;
}

void CANManager::update()
{
    if (can0.readMessage(&rx) == MCP2515::ERROR_OK)
    {
        onCanFrame(rx.data, rx.can_dlc);
    }
}

bool CANManager::sendFrame(uint16_t id, const uint8_t *data, uint8_t length)
{
    tx.can_id = id;
    tx.can_dlc = length;
    memcpy(tx.data, data, length);
    return can0.sendMessage(&tx) == MCP2515::ERROR_OK;
}

void CANManager::onCanFrame(const uint8_t *frame, uint8_t len)
{
    uint8_t command_id = frame[0];
    const uint8_t *payload = &frame[1];
    uint8_t payload_len = len - 1;

    if (command_id >= MAX_CMDS)
        return;

    const auto &cmd = LMCUCommandsLookupTable::commands[command_id];

    if (cmd.handler)
    {
        cmd.handler(payload, payload_len, m_ctx);
    }
}