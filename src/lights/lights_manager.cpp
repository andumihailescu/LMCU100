#include "lights/lights_manager.h"
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/gpio.h"

LightsManager::LightsManager()
{
}

void LightsManager::init()
{
    gpio_set_function(LEFT_SIGNAL_PIN, GPIO_FUNC_PWM);
    gpio_set_function(RIGHT_SIGNAL_PIN, GPIO_FUNC_PWM);

    left_pwm_slice = pwm_gpio_to_slice_num(LEFT_SIGNAL_PIN);
    right_pwm_slice = pwm_gpio_to_slice_num(RIGHT_SIGNAL_PIN);
    left_pwm_channel = pwm_gpio_to_channel(LEFT_SIGNAL_PIN);
    right_pwm_channel = pwm_gpio_to_channel(RIGHT_SIGNAL_PIN);

    pwm_set_clkdiv(left_pwm_slice, 150.0f);
    pwm_set_wrap(left_pwm_slice, 1000);
    pwm_set_clkdiv(right_pwm_slice, 150.0f);
    pwm_set_wrap(right_pwm_slice, 1000);

    pwm_set_enabled(left_pwm_slice, true);
    pwm_set_enabled(right_pwm_slice, true);
}

void LightsManager::setBrightness(uint32_t brightness)
{
    currentBrightness = brightness;

    // pwm_set_chan_level(
    //     pwm_slice,
    //     pwm_channel,
    //     currentBrightness);
}

void LightsManager::setLeftTurnLightsState(uint32_t brightness)
{
    pwm_set_chan_level(left_pwm_slice, left_pwm_channel, brightness);
}

void LightsManager::setRightTurnLightsState(uint32_t brightness)
{
    pwm_set_chan_level(right_pwm_slice, right_pwm_channel, brightness);
}

void LightsManager::setTurnSignalLeft(uint8_t state)
{
    left.enabled = (state != 0);

    if (left.enabled)
        right.enabled = false;
}

void LightsManager::setTurnSignalRight(uint8_t state)
{
    right.enabled = (state != 0);

    if (right.enabled)
        left.enabled = false;
}

void LightsManager::setHazardLights(uint8_t state)
{
    hazard.enabled = (state != 0);
}

void LightsManager::update(uint32_t now)
{
    turnSignal_Update(hazard, now);
    turnSignal_Update(left, now);
    turnSignal_Update(right, now);
    if (hazard.enabled)
    {
        setLeftTurnLightsState(hazard.output ? 500 : 0);
        setRightTurnLightsState(hazard.output ? 500 : 0);
    }
    else
    {
        setLeftTurnLightsState(left.output ? 500 : 0);
        setRightTurnLightsState(right.output ? 500 : 0);
    }
}

void LightsManager::turnSignal_Update(TurnSignal &s, uint32_t now)
{
    if (!s.enabled)
    {
        s.output = false;
        s.lastToggle = now;
        return;
    }

    uint16_t interval = s.output ? s.onTime : s.offTime;

    if (now - s.lastToggle >= interval)
    {
        s.output = !s.output;
        s.lastToggle = now;
    }
}

uint32_t LightsManager::getBrightness()
{
    return currentBrightness;
}