#include "wifi.h"
#include "webserver.h"

#include "esp_log.h"

static const char *TAG = "MAIN";

extern "C" void app_main()
{
    ESP_LOGI(TAG, "ESP32 Webserver Starting");

    wifi_init();

    webserver_start();

    ESP_LOGI(TAG, "Webserver Ready");
}