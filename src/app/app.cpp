#include "app/app.h"
#include "pico/stdlib.h"

App::App()
{
}

void App::init()
{
    can.init();
}

void App::update()
{
    can.update();
}