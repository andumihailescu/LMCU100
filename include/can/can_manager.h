#pragma once

#include <cstdint>
#include "mcp2515/mcp2515.h"

class ECUContext;

class CANManager
{
public:
    CANManager();
    bool init(ECUContext *ctx);
    void update();
    bool sendFrame(uint16_t id, const uint8_t *data, uint8_t length);

private:
    MCP2515 can0;
    ECUContext *m_ctx;
    can_frame rx;
    can_frame tx;
    void onCanFrame(const uint8_t *frame, uint8_t len);
};