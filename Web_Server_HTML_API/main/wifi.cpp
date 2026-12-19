#include "wifi.h"
#include "stdio.h"
#include "string.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_log.h"
#include "nvs_flash.h"

static const char *TAG = "WIFI";

void wifi_init()
{
    ESP_ERROR_CHECK(nvs_flash_init());

    ESP_ERROR_CHECK(esp_netif_init());

    ESP_ERROR_CHECK(esp_event_loop_create_default());

    esp_netif_create_default_wifi_ap();

    wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();

    ESP_ERROR_CHECK(esp_wifi_init(&config));

    wifi_config_t wifi_config = {};

    snprintf((char *)wifi_config.ap.ssid,
             sizeof(wifi_config.ap.ssid),
             "ESP32_WEB_SERVER");

    snprintf((char *)wifi_config.ap.password,
             sizeof(wifi_config.ap.password),
             "12345678");

    wifi_config.ap.ssid_len = strlen("ESP32_WEB_SERVER");

    wifi_config.ap.channel = 1;
    wifi_config.ap.max_connection = 4;
    wifi_config.ap.authmode = WIFI_AUTH_WPA2_PSK;

    ESP_ERROR_CHECK(
        esp_wifi_set_mode(WIFI_MODE_AP)
    );

    ESP_ERROR_CHECK(
        esp_wifi_set_config(WIFI_IF_AP, &wifi_config)
    );

    ESP_ERROR_CHECK(
        esp_wifi_start()
    );

    ESP_LOGI(TAG, "WiFi Access Point Started");
    ESP_LOGI(TAG, "SSID: ESP32_WEB_SERVER");
    ESP_LOGI(TAG, "Password: 12345678");
    ESP_LOGI(TAG, "IP Address: 192.168.4.1");
}