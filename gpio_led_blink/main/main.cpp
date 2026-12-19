#include "gpio.h"

extern "C" void app_main()
{
    gpio_init();

    while (1)
    {
        led_blink();
    }
}