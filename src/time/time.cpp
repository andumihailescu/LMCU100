#include "time.h"

static volatile uint32_t g_msTicks = 0;

void time_init()
{
    g_msTicks = 0;
}

void time_tick()
{
    g_msTicks++;
}

uint32_t millis()
{
    return g_msTicks;
}