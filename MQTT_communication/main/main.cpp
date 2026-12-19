#include <stdio.h>

#include "wifi.h"
#include "mqtt.h"

#include "nvs_flash.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"

extern "C" void app_main()
{
    // Initialize NVS

    ESP_ERROR_CHECK(nvs_flash_init());

    // Initialize WiFi

    wifi_init();

    // Wait until WiFi connects

    wifi_wait_for_connection();

    ESP_LOGI("MAIN", "WiFi Connected");

    // Initialize MQTT

    mqtt_init();

    // Wait for MQTT connection to establish

    vTaskDelay(pdMS_TO_TICKS(5000));

    // Subscribe to Topic

    mqtt_subscribe("esp32/test");

    // Publish Message

    mqtt_publish(
        "esp32/test",
        "Hello from ESP32!"
    );

    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}