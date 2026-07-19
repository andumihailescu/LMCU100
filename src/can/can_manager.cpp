#include "can/can_manager.h"
#include <cstring>
#include "lmcu/lmcu_commands.h"
#include "lmcu/lmcu_commands_lookup_table.h"
#include "lmcu/lmcu_protocol.h"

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
    if (can0.readMessage(&rx) == MCP2515::ERROR_OK &&
        rx.can_id == LMCUProtocol::CommandCanId)
    {
        onCanFrame(rx.data, rx.can_dlc);
    }
}

bool CANManager::sendFrame(uint16_t id, const uint8_t *data, uint8_t length)
{
    if (length > CAN_MAX_DLEN || (data == nullptr && length != 0))
    {
        return false;
    }

    tx.can_id = id;
    tx.can_dlc = length;

    if (length > 0)
    {
        memcpy(tx.data, data, length);
    }

    return can0.sendMessage(&tx) == MCP2515::ERROR_OK;
}

void CANManager::onCanFrame(const uint8_t *frame, uint8_t len)
{
    if (frame == nullptr || len == 0 || len > CAN_MAX_DLEN)
    {
        return;
    }

    const uint8_t command_id = frame[0];
    const uint8_t *payload = &frame[1];
    const uint8_t payload_len = len - 1;
    const auto &cmd = LMCUCommandsLookupTable::commands[command_id];

    if (cmd.command_id != command_id ||
        cmd.handler == nullptr ||
        cmd.length != payload_len)
    {
        return;
    }

    cmd.handler(payload, payload_len, m_ctx);
}
