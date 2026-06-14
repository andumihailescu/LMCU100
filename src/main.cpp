#include "pico/stdlib.h"
#include "app/app.h"

App app;

int main()
{
    stdio_init_all();

    app.init();

    while (true)
    {
        app.update();

        sleep_ms(5);
    }
}