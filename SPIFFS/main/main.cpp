#include <stdio.h>

#include "esp_log.h"
#include "spiffs.h"

static const char *TAG = "MAIN";

extern "C" void app_main()
{
    ESP_LOGI(TAG, "SPIFFS File Management Started");

    // Initialize filesystem
    esp_err_t result = spiffs_init();

    if (result != ESP_OK)
    {
        ESP_LOGE(TAG, "Filesystem initialization failed");
        return;
    }

    // Create a file
    create_file(
        "sensor_data.txt",
        "Temperature: 28.5 C\nHumidity: 65 percent\n"
    );

    // Read file
    read_file("sensor_data.txt");

    // Append new information
    append_file(
        "sensor_data.txt",
        "Pressure: 1012 hPa\n"
    );

    // Read updated file
    ESP_LOGI(TAG, "Updated file contents:");

    read_file("sensor_data.txt");

    // Display storage information
    show_storage_info();

    ESP_LOGI(TAG, "SPIFFS operations completed");
}