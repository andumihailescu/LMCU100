#include "lmcu/lmcu_commands.h"
#include "config/software_version.h"
#include "lights/lights_manager.h"
#include "can/can_manager.h"
#include "ecu_context/ecu_context.h"
#include "lights/brake_light_types.h"
#include "lights/exterior_light_types.h"
#include "lights/reverse_light_types.h"
#include "lights/turn_signal_types.h"
#include "lmcu/lmcu_protocol.h"

namespace LMCUCommands
{
    void NOT_IMPLEMENTED(const uint8_t *rxBuffer, uint8_t len, ECUContext *context) {}

    void LMCU_SoftwareVersion(const uint8_t *rxBuffer, uint8_t len, ECUContext *context)
    {
        if (context == nullptr || context->can == nullptr)
        {
            return;
        }

        context->can->sendFrame(
            LMCUProtocol::ResponseCanId,
            SoftwareVersionConfig::ResponsePayload.data(),
            static_cast<uint8_t>(
                SoftwareVersionConfig::ResponsePayload.size()));
    }

    void LMCU_SetIndicatorState(
        const uint8_t *rxBuffer,
        uint8_t len,
        ECUContext *context)
    {
        if (context == nullptr || context->lights == nullptr)
        {
            return;
        }

        IndicatorState state{};

        if (!decodeIndicatorState(rxBuffer, len, state))
        {
            return;
        }

        context->lights->setIndicatorState(state);
    }

    void LMCU_SetExteriorLightsState(
        const uint8_t *rxBuffer,
        uint8_t len,
        ECUContext *context)
    {
        if (context == nullptr || context->lights == nullptr)
        {
            return;
        }

        ExteriorLightState state{};

        if (!decodeExteriorLightState(rxBuffer, len, state))
        {
            return;
        }

        context->lights->setExteriorLightsState(state);
    }

    void LMCU_SetBrakeState(
        const uint8_t *rxBuffer,
        uint8_t len,
        ECUContext *context)
    {
        if (context == nullptr || context->lights == nullptr)
        {
            return;
        }

        BrakeState state{};

        if (!decodeBrakeState(rxBuffer, len, state))
        {
            return;
        }

        context->lights->setBrakeState(state);
    }

    void LMCU_SetReverseLightState(
        const uint8_t *rxBuffer,
        uint8_t len,
        ECUContext *context)
    {
        if (context == nullptr || context->lights == nullptr)
        {
            return;
        }

        ReverseLightState state{};

        if (!decodeReverseLightState(rxBuffer, len, state))
        {
            return;
        }

        context->lights->setReverseLightState(state);
    }
}
