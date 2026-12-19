#include "gpio.h"

// LED connected to GPIO 2
#define LED_PIN GPIO_NUM_2

// Push button connected to GPIO 4
#define BUTTON_PIN GPIO_NUM_4

void gpio_init()
{
    // Configure LED as output
    gpio_config_t led_config = {};

    led_config.pin_bit_mask = (1ULL << LED_PIN);
    led_config.mode = GPIO_MODE_OUTPUT;
    led_config.pull_up_en = GPIO_PULLUP_DISABLE;
    led_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    led_config.intr_type = GPIO_INTR_DISABLE;

    gpio_config(&led_config);

    // Configure button as input
    gpio_config_t button_config = {};

    button_config.pin_bit_mask = (1ULL << BUTTON_PIN);
    button_config.mode = GPIO_MODE_INPUT;
    button_config.pull_up_en = GPIO_PULLUP_ENABLE;
    button_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    button_config.intr_type = GPIO_INTR_DISABLE;

    gpio_config(&button_config);

    // Initially turn LED OFF
    led_off();
}

bool button_pressed()
{
    // Button is active LOW
    return gpio_get_level(BUTTON_PIN) == 0;
}

void led_on()
{
    gpio_set_level(LED_PIN, 1);
}

void led_off()
{
    gpio_set_level(LED_PIN, 0);
}