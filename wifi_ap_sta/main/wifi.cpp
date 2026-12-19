#include "wifi.h"

#include <string.h>

#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_log.h"

static const char *TAG = "WIFI";

// WiFi Event Handler

static void wifi_event_handler(
    void *arg,
    esp_event_base_t event_base,
    int32_t event_id,
    void *event_data
)
{
    if (event_base == WIFI_EVENT)
    {
        switch (event_id)
        {
            case WIFI_EVENT_STA_START:

                ESP_LOGI(TAG, "STA Started");

                esp_wifi_connect();

                break;

            case WIFI_EVENT_STA_CONNECTED:

                ESP_LOGI(TAG, "Connected to WiFi Router");

                break;

            case WIFI_EVENT_STA_DISCONNECTED:

                ESP_LOGW(TAG, "Disconnected from Router");

                esp_wifi_connect();

                break;

            case WIFI_EVENT_AP_START:

                ESP_LOGI(TAG, "Access Point Started");

                break;

            case WIFI_EVENT_AP_STACONNECTED:

                ESP_LOGI(TAG, "Device Connected to ESP32 AP");

                break;

            case WIFI_EVENT_AP_STADISCONNECTED:

                ESP_LOGI(TAG, "Device Disconnected from ESP32 AP");

                break;

            default:

                break;
        }
    }

    else if (event_base == IP_EVENT)
    {
        if (event_id == IP_EVENT_STA_GOT_IP)
        {
            ip_event_got_ip_t *event =
                (ip_event_got_ip_t *)event_data;

            ESP_LOGI(
                TAG,
                "STA IP Address: " IPSTR,
                IP2STR(&event->ip_info.ip)
            );
        }
    }
}


// WiFi Initialization

void wifi_init()
{
    ESP_ERROR_CHECK(esp_netif_init());

    ESP_ERROR_CHECK(
        esp_event_loop_create_default()
    );

    // Create Network Interfaces

    esp_netif_create_default_wifi_sta();

    esp_netif_create_default_wifi_ap();

    // Initialize WiFi Driver

    wifi_init_config_t config =
        WIFI_INIT_CONFIG_DEFAULT();

    ESP_ERROR_CHECK(
        esp_wifi_init(&config)
    );

    // Register Event Handlers

    ESP_ERROR_CHECK(
        esp_event_handler_register(
            WIFI_EVENT,
            ESP_EVENT_ANY_ID,
            wifi_event_handler,
            NULL
        )
    );

    ESP_ERROR_CHECK(
        esp_event_handler_register(
            IP_EVENT,
            IP_EVENT_STA_GOT_IP,
            wifi_event_handler,
            NULL
        )
    );

    ESP_LOGI(TAG, "WiFi Initialized Successfully");
}


// Configure and Start WiFi

void wifi_start()
{
    // Station Configuration

    wifi_config_t sta_config = {};

    strncpy(
        (char *)sta_config.sta.ssid,
        "iAM-RnD",
        sizeof(sta_config.sta.ssid) - 1
    );

    strncpy(
        (char *)sta_config.sta.password,
        "IAM@Corp26!$",
        sizeof(sta_config.sta.password) - 1
    );

    // Access Point Configuration

    wifi_config_t ap_config = {};

    strncpy(
        (char *)ap_config.ap.ssid,
        "ESP32_NETWORK",
        sizeof(ap_config.ap.ssid) - 1
    );

    strncpy(
        (char *)ap_config.ap.password,
        "12345678",
        sizeof(ap_config.ap.password) - 1
    );

    ap_config.ap.ssid_len =
        strlen("ESP32_NETWORK");

    ap_config.ap.max_connection = 4;

    ap_config.ap.authmode = WIFI_AUTH_WPA2_PSK;

    // Set AP + STA Mode

    ESP_ERROR_CHECK(
        esp_wifi_set_mode(WIFI_MODE_APSTA)
    );

    // Apply Station Configuration

    ESP_ERROR_CHECK(
        esp_wifi_set_config(
            WIFI_IF_STA,
            &sta_config
        )
    );

    // Apply Access Point Configuration

    ESP_ERROR_CHECK(
        esp_wifi_set_config(
            WIFI_IF_AP,
            &ap_config
        )
    );

    // Start WiFi

    ESP_ERROR_CHECK(
        esp_wifi_start()
    );

    ESP_LOGI(TAG, "AP + STA Mode Started");
}