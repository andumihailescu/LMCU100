#include "lmcu/lmcu_commands_lookup_table.h"
#include "lmcu/lmcu_commands.h"
#include "lights/brake_light_types.h"
#include "lights/exterior_light_types.h"
#include "lights/reverse_light_types.h"
#include "lights/turn_signal_types.h"
#include "lmcu/lmcu_protocol.h"

namespace LMCUCommandsLookupTable
{
    const CommandEntry commands[MAX_CMDS] =
        {
            {
                LMCUProtocol::CommandId::NotImplemented,
                LMCUCommands::NOT_IMPLEMENTED,
                0,
                false,
            },
            {
                LMCUProtocol::CommandId::SoftwareVersion,
                LMCUCommands::LMCU_SoftwareVersion,
                0,
                false,
            },
            {
                LMCUProtocol::CommandId::Reserved,
                LMCUCommands::NOT_IMPLEMENTED,
                0,
                false,
            },
            {
                LMCUProtocol::CommandId::SetIndicatorState,
                LMCUCommands::LMCU_SetIndicatorState,
                static_cast<uint8_t>(INDICATOR_STATE_PAYLOAD_LENGTH),
                false,
            },
            {
                LMCUProtocol::CommandId::SetExteriorLightsState,
                LMCUCommands::LMCU_SetExteriorLightsState,
                static_cast<uint8_t>(EXTERIOR_LIGHT_STATE_PAYLOAD_LENGTH),
                false,
            },
            {
                LMCUProtocol::CommandId::SetBrakeState,
                LMCUCommands::LMCU_SetBrakeState,
                static_cast<uint8_t>(BRAKE_STATE_PAYLOAD_LENGTH),
                false,
            },
            {
                LMCUProtocol::CommandId::SetReverseLightState,
                LMCUCommands::LMCU_SetReverseLightState,
                static_cast<uint8_t>(REVERSE_LIGHT_STATE_PAYLOAD_LENGTH),
                false,
            },
    };
}
