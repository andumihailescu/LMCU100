#pragma once

#include "lights/lights_manager.h"
#include "can/can_manager.h"
#include <cstdint>

enum class TurnState
{
    OFF,
    LEFT,
    RIGHT,
    HAZARD
};

class App
{

private:
    // hardware layers
    LightsManager frontLights;
    LightsManager turnLeft;
    LightsManager turnRight;
    LightsManager tailLights;

    // CAN
    CANManager can;

    // states
    bool frontOn = false;
    bool brakeActive = false;

    TurnState turnState = TurnState::OFF;

    // blink
    uint32_t lastBlink = 0;
    bool blinkState = false;

    // constants
    static constexpr uint32_t PWM_OFF = 0;
    static constexpr uint32_t PWM_LOW = 300;
    static constexpr uint32_t PWM_FULL = 1000;

    // pins
    static constexpr uint FRONT_PIN = 22;
    static constexpr uint TURN_LEFT_PIN = 21;
    static constexpr uint TURN_RIGHT_PIN = 20;
    static constexpr uint TAIL_PIN = 19;

public:
    App();

    void init();

    void update();

    // commands
    void setFront(bool state);

    void setBrake(bool state);

    void setTurn(TurnState state);
};