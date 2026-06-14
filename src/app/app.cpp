#include "app/app.h"
#include "pico/stdlib.h"

#define FRONT_PIN 22
#define TURN_LEFT_PIN 21
#define TURN_RIGHT_PIN 20
#define TAIL_PIN 19

#define PWM_OFF 0
#define PWM_LOW 300
#define PWM_FULL 1000

App::App()
{
}

void App::init()
{
    frontLights.init(FRONT_PIN);
    turnLeft.init(TURN_LEFT_PIN);
    turnRight.init(TURN_RIGHT_PIN);
    tailLights.init(TAIL_PIN);

    frontLights.setBrightness(PWM_OFF);
    turnLeft.setBrightness(PWM_OFF);
    turnRight.setBrightness(PWM_OFF);
    tailLights.setBrightness(PWM_OFF);
}

void App::setFront(bool state)
{
    frontOn = state;

    if (state)
        frontLights.setBrightness(PWM_FULL);
    else
        frontLights.setBrightness(PWM_OFF);
}

void App::setBrake(bool state)
{
    brakeActive = state;

    if (state)
    {
        tailLights.setBrightness(PWM_FULL);
    }
    else
    {
        // revine la pozitie
        tailLights.setBrightness(PWM_LOW);
    }
}

void App::setTurn(TurnState state)
{
    turnState = state;

    // reset
    turnLeft.setBrightness(PWM_OFF);
    turnRight.setBrightness(PWM_OFF);

    blinkState = false;
}

void App::update()
{
    uint32_t now = to_ms_since_boot(get_absolute_time());

    // blink control
    if (turnState != TurnState::OFF)
    {
        if (now - lastBlink > 500)
        {
            lastBlink = now;
            blinkState = !blinkState;

            uint32_t value = blinkState ? PWM_FULL : PWM_OFF;

            if (turnState == TurnState::LEFT)
            {
                turnLeft.setBrightness(value);
            }

            else if (turnState == TurnState::RIGHT)
            {
                turnRight.setBrightness(value);
            }

            else if (turnState == TurnState::HAZARD)
            {
                turnLeft.setBrightness(value);
                turnRight.setBrightness(value);
            }
        }
    }
}