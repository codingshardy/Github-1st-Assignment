#include <stdio.h>

#include "gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "GPIO_CONTROL";

extern "C" void app_main()
{
    gpio_init();

    bool led_state = false;

    ESP_LOGI(TAG, "GPIO Input/Output Control Started");

    while (1)
    {
        if (button_pressed())
        {
            // Basic debounce
            vTaskDelay(pdMS_TO_TICKS(50));

            if (button_pressed())
            {
                led_state = !led_state;

                if (led_state)
                {
                    led_on();
                    ESP_LOGI(TAG, "Button Pressed - LED ON");
                }
                else
                {
                    led_off();
                    ESP_LOGI(TAG, "Button Pressed - LED OFF");
                }

                // Wait until button is released
                while (button_pressed())
                {
                    vTaskDelay(pdMS_TO_TICKS(10));
                }
            }
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}