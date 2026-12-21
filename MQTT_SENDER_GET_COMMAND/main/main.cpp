#include "wifi.h"
#include "mqtt.h"

#include "esp_log.h"

extern "C" void app_main(void)
{
    ESP_LOGI("MAIN", "ESP32 Starting...");


    // Initialize WiFi

    ESP_LOGI("MAIN", "Initializing WiFi");

    ESP_ERROR_CHECK(
        wifi_init_sta()
    );


    // Initialize MQTT

    ESP_LOGI("MAIN", "Initializing MQTT");

    ESP_ERROR_CHECK(
        mqtt_init()
    );


    ESP_LOGI("MAIN", "System Started Successfully");
}