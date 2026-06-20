#include "lmcu/lmcu_commands.h"
#include "lights/lights_manager.h"
#include "can/can_manager.h"
#include "ecu_context/ecu_context.h"
#include "lights/turn_signal_types.h"

namespace LMCUCommands
{
    void NOT_IMPLEMENTED(const uint8_t *rxBuffer, uint8_t len, ECUContext *context) {}

    void LMCU_SoftwareVersion(const uint8_t *rxBuffer, uint8_t len, ECUContext *context)
    {
        const uint8_t sw_version[] =
            {
                0x01, // Major = 1
                0xFF, // Minor = 0
                0xFF, // Patch = 0
                0x19, // CW = 25
                0x1A, // CY = 26
            };

        context->can->sendFrame(0x100, sw_version, sizeof(sw_version));
    }

    void LMCU_SetTaillightsBrightness(const uint8_t *rxBuffer, uint8_t len, ECUContext *context)
    {
        int brightness = rxBuffer[0];
        context->lights->setBrightness(brightness);
    }

    void LMCU_ActivateTurnSignal(const uint8_t *rxBuffer, uint8_t len, ECUContext *context)
    {
        if (len < 2)
            return;

        TurnSignalCommand cmd = static_cast<TurnSignalCommand>(rxBuffer[0]);
        TurnSignalState state = static_cast<TurnSignalState>(rxBuffer[1]);

        bool isOn = (state == TurnSignalState::ON);

        switch (cmd)
        {
        case TurnSignalCommand::LEFT:
            context->lights->setTurnSignalLeft(isOn);
            break;

        case TurnSignalCommand::RIGHT:
            context->lights->setTurnSignalRight(isOn);
            break;

        case TurnSignalCommand::WARNING:
            context->lights->setHazardLights(isOn);
            break;

        default:
            break;
        }
    }
}