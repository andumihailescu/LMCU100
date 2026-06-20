#include "app/app.h"
#include "pico/stdlib.h"
#include "time/time.h"

bool timer_callback(struct repeating_timer *t)
{
    time_tick();
    return true;
}

App::App()
{
}

void App::init()
{
    add_repeating_timer_ms(10, timer_callback, NULL, &timer);
    can.init(&m_ctx);
    lights.init();
    m_ctx.can = &can;
    m_ctx.lights = &lights;
}

void App::update()
{
    uint32_t now = millis();
    can.update();
    lights.update(now);
}