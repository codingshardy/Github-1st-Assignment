#include "gpio.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_PIN GPIO_NUM_2

void gpio_init()
{
    gpio_reset_pin(LED_PIN);

    gpio_set_direction(
        LED_PIN,
        GPIO_MODE_OUTPUT
    ); 
}

void led_on()
{
    gpio_set_level(LED_PIN, 1);
}

void led_off()
{
    gpio_set_level(LED_PIN, 0);
}

void led_blink()
{
    led_on();

    vTaskDelay(pdMS_TO_TICKS(1000));

    led_off();

    vTaskDelay(pdMS_TO_TICKS(1000));
}