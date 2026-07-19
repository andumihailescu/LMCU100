#include "lights/lights_manager.h"
#include "lights/exterior_light_levels.h"
#include "lights/rear_light_levels.h"
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/gpio.h"

LightsManager::LightsManager()
{
}

void LightsManager::init()
{
    PwmOutput *outputs[] = {
        &leftIndicator,
        &rightIndicator,
        &drlPositions,
        &rearLight,
        &lowHighBeam,
        &frontProjectorsFog,
        &brakeLight,
        &rearFog,
        &reverseLight,
    };

    // Bias every transistor command OFF before touching the PWM peripheral.
    // An external PCB resistor is still required to guarantee this state
    // throughout reset and the earliest boot stage.
    for (const auto *output : outputs)
    {
        if (output->config.activeHigh)
        {
            gpio_pull_down(output->config.pin);
        }
        else
        {
            gpio_pull_up(output->config.pin);
        }

        gpio_set_function(output->config.pin, GPIO_FUNC_SIO);
        gpio_set_dir(output->config.pin, GPIO_IN);
    }

    uint32_t sliceMask = 0;

    for (auto *output : outputs)
    {
        initPwmOutput(*output, sliceMask);
    }

    // Apply the retained state before enabling the slices. On first startup
    // this is the all-OFF default; it also makes a repeated init deterministic.
    setPwmLevel(leftIndicator, 0);
    setPwmLevel(rightIndicator, 0);
    applyExteriorLightState();
    applyRearLightState();
    applyReverseLightState();

    for (const auto *output : outputs)
    {
        gpio_set_function(output->config.pin, GPIO_FUNC_PWM);
    }

    for (const auto *output : outputs)
    {
        pwm_set_enabled(output->slice, true);
    }
}
void LightsManager::initPwmOutput(
    PwmOutput &output,
    uint32_t &sliceMask)
{
    output.slice = pwm_gpio_to_slice_num(output.config.pin);
    output.channel = pwm_gpio_to_channel(output.config.pin);

    const uint32_t sliceBit = 1UL << output.slice;

    if ((sliceMask & sliceBit) == 0)
    {
        auto pwmConfig = pwm_get_default_config();
        pwm_config_set_clkdiv(
            &pwmConfig,
            LightsConfig::Pwm::ClockDivider);
        pwm_config_set_wrap(&pwmConfig, LightsConfig::Pwm::Top);
        pwm_init(output.slice, &pwmConfig, false);
        sliceMask |= sliceBit;
    }
}

void LightsManager::setPwmLevel(
    const PwmOutput &output,
    uint32_t level)
{
    pwm_set_chan_level(
        output.slice,
        output.channel,
        LightsConfig::Pwm::hardwareLevel(output.config, level));
}

void LightsManager::setLeftTurnLightsState(uint32_t brightness)
{
    setPwmLevel(leftIndicator, brightness);
}

void LightsManager::setRightTurnLightsState(uint32_t brightness)
{
    setPwmLevel(rightIndicator, brightness);
}

void LightsManager::setTurnSignalRequest(
    TurnSignal &signal,
    bool enabled)
{
    if (enabled == signal.lastCmdState)
    {
        return;
    }

    signal.enabled = enabled;
    signal.lastCmdState = enabled;
    signal.justEnabled = enabled;

    if (!enabled)
    {
        signal.output = false;
    }
}

void LightsManager::setIndicatorState(const IndicatorState &state)
{
    if (state.left && state.right)
    {
        return;
    }

    const bool warningWasEnabled = hazard.enabled;

    setTurnSignalRequest(hazard, state.warning);
    setTurnSignalRequest(left, state.left);
    setTurnSignalRequest(right, state.right);

    if (warningWasEnabled && !state.warning)
    {
        left.justEnabled = state.left;
        right.justEnabled = state.right;
    }
}

void LightsManager::setExteriorLightsState(const ExteriorLightState &state)
{
    if (!isExteriorLightModeValid(state.mode))
    {
        return;
    }

    if (exteriorLightState.mode == state.mode &&
        exteriorLightState.frontProjectors == state.frontProjectors &&
        exteriorLightState.frontFog == state.frontFog &&
        exteriorLightState.rearFog == state.rearFog &&
        exteriorLightState.highBeam == state.highBeam)
    {
        return;
    }

    const bool rearLightModeChanged = exteriorLightState.mode != state.mode;
    exteriorLightState = state;
    applyExteriorLightState();

    if (rearLightModeChanged)
    {
        applyRearLightState();
    }
}

void LightsManager::setBrakeState(const BrakeState &state)
{
    if (brakeState.active == state.active)
    {
        return;
    }

    brakeState = state;
    applyRearLightState();
}

void LightsManager::setReverseLightState(const ReverseLightState &state)
{
    if (reverseLightState.active == state.active)
    {
        return;
    }

    reverseLightState = state;
    applyReverseLightState();
}

void LightsManager::applyExteriorLightState()
{
    const auto levels =
        resolveExteriorLightOutputLevels(exteriorLightState);

    setPwmLevel(drlPositions, levels.drlPositions);
    setPwmLevel(lowHighBeam, levels.lowHighBeam);
    setPwmLevel(frontProjectorsFog, levels.frontProjectorsFog);
    setPwmLevel(rearFog, levels.rearFog);
}

void LightsManager::applyRearLightState()
{
    const auto levels = resolveRearLightOutputLevels(
        exteriorLightState.mode,
        brakeState);

    setPwmLevel(rearLight, levels.rearLight);
    setPwmLevel(brakeLight, levels.brakeLight);
}

void LightsManager::applyReverseLightState()
{
    setPwmLevel(
        reverseLight,
        reverseLightState.active
            ? LightsConfig::Intensities::ReverseLight
            : 0);
}

void LightsManager::update(uint32_t now)
{
    if (hazard.enabled)
    {
        turnSignal_Update(hazard, now);

        setLeftTurnLightsState(
            hazard.output ? LightsConfig::Intensities::Indicator : 0);
        setRightTurnLightsState(
            hazard.output ? LightsConfig::Intensities::Indicator : 0);
    }
    else
    {
        turnSignal_Update(left, now);
        turnSignal_Update(right, now);
        setLeftTurnLightsState(
            left.output ? LightsConfig::Intensities::Indicator : 0);
        setRightTurnLightsState(
            right.output ? LightsConfig::Intensities::Indicator : 0);
    }
}

void LightsManager::turnSignal_Update(TurnSignal &s, uint32_t now)
{
    if (s.justEnabled)
    {
        s.output = true;
        s.lastToggle = now;
        s.justEnabled = false;
    }
    else
    {
        if (!s.enabled)
        {
            s.output = false;
        }
        else
        {
            uint16_t interval = s.output ? s.onTime : s.offTime;

            if (now - s.lastToggle >= interval)
            {
                s.output = !s.output;
                s.lastToggle = now;
            }
        }
    }
}
