#include "lights/lights_manager.h"

#include "hardware/pwm.h"
#include "hardware/gpio.h"

LightsManager::LightsManager()
{
}

void LightsManager::init(uint pin)
{
    gpio_set_function(pin, GPIO_FUNC_PWM);

    pwm_slice = pwm_gpio_to_slice_num(pin);
    pwm_channel = pwm_gpio_to_channel(pin);

    pwm_set_enabled(pwm_slice, false);

    // 150MHz / 150 = 1MHz
    pwm_set_clkdiv(pwm_slice, 150.0f);

    // 0-1000 brightness
    pwm_set_wrap(pwm_slice, 1000);

    setBrightness(0);

    pwm_set_enabled(pwm_slice, true);
}

void LightsManager::setBrightness(uint32_t brightness)
{
    if (brightness > 1000)
        brightness = 1000;

    currentBrightness = brightness;

    pwm_set_chan_level(
        pwm_slice,
        pwm_channel,
        currentBrightness);
}

void LightsManager::off()
{
    setBrightness(0);
}

uint32_t LightsManager::getBrightness()
{
    return currentBrightness;
}