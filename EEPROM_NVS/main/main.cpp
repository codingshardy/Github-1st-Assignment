#include <stdio.h>

#include "eeprom.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"

static const char *TAG = "MAIN";

extern "C" void app_main()
{
    // Initialize EEPROM/NVS

    eeprom_init();

    // Read Previous Counter

    int32_t counter = eeprom_read("counter");

    ESP_LOGI(TAG, "Previous Counter: %ld", (long)counter);

    while (1)
    {
        // Increment Counter

        counter++;

        // Write Updated Counter

        eeprom_write("counter", counter);

        ESP_LOGI(
            TAG,
            "Machine Operation Count: %ld",
            (long)counter
        );

        // Wait 5 Seconds

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}