#ifndef GPIO_H
#define GPIO_H

#include "driver/gpio.h"

void gpio_init();
bool button_pressed();
void led_on();
void led_off();

#endif