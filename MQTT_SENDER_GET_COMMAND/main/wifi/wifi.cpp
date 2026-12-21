#include <string.h>

#include "wifi.h"

#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "nvs_flash.h"

#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"

// WiFi Credentials
#define WIFI_SSID      "Test"
#define WIFI_PASSWORD  "password_nahi_milega"

// Event Group
static EventGroupHandle_t wifi_event_group;

#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT      BIT1

static const char *TAG = "WIFI";

static int retry_count = 0;
#define MAX_RETRY 5


// WiFi Event Handler
static void wifi_event_handler(
    void *arg,
    esp_event_base_t event_base,
    int32_t event_id,
    void *event_data)
{
    if (event_base == WIFI_EVENT &&
        event_id == WIFI_EVENT_STA_START)
    {
        ESP_LOGI(TAG, "WiFi Started");

        esp_wifi_connect();
    }

    else if (event_base == WIFI_EVENT &&
             event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        if (retry_count < MAX_RETRY)
        {
            esp_wifi_connect();

            retry_count++;

            ESP_LOGI(TAG, "Retrying WiFi connection...");
        }
        else
        {
            xEventGroupSetBits(
                wifi_event_group,
                WIFI_FAIL_BIT
            );
        }
    }

    else if (event_base == IP_EVENT &&
             event_id == IP_EVENT_STA_GOT_IP)
    {
        ip_event_got_ip_t *event =
            (ip_event_got_ip_t *)event_data;

        ESP_LOGI(
            TAG,
            "Got IP: " IPSTR,
            IP2STR(&event->ip_info.ip)
        );

        retry_count = 0;

        xEventGroupSetBits(
            wifi_event_group,
            WIFI_CONNECTED_BIT
        );
    }
}


// WiFi Initialization
esp_err_t wifi_init_sta()
{
    // 1. Initialize NVS

    esp_err_t ret = nvs_flash_init();

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());

        ret = nvs_flash_init();
    }

    ESP_ERROR_CHECK(ret);


    // 2. Create Event Group

    wifi_event_group = xEventGroupCreate();


    // 3. Initialize Network Interface

    ESP_ERROR_CHECK(esp_netif_init());


    // 4. Initialize Default Event Loop

    ESP_ERROR_CHECK(
        esp_event_loop_create_default()
    );


    // 5. Create WiFi Station Interface

    esp_netif_create_default_wifi_sta();


    // 6. Initialize WiFi Driver

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();

    ESP_ERROR_CHECK(
        esp_wifi_init(&cfg)
    );


    // 7. Register WiFi Events

    ESP_ERROR_CHECK(
        esp_event_handler_register(
            WIFI_EVENT,
            ESP_EVENT_ANY_ID,
            &wifi_event_handler,
            NULL
        )
    );

    ESP_ERROR_CHECK(
        esp_event_handler_register(
            IP_EVENT,
            IP_EVENT_STA_GOT_IP,
            &wifi_event_handler,
            NULL
        )
    );


    // 8. Configure WiFi Credentials

    wifi_config_t wifi_config = {};

    strcpy(
        (char *)wifi_config.sta.ssid,
        WIFI_SSID
    );

    strcpy(
        (char *)wifi_config.sta.password,
        WIFI_PASSWORD
    );

    wifi_config.sta.threshold.authmode =
        WIFI_AUTH_WPA2_PSK;


    // 9. Set WiFi Mode

    ESP_ERROR_CHECK(
        esp_wifi_set_mode(WIFI_MODE_STA)
    );


    // 10. Set WiFi Configuration

    ESP_ERROR_CHECK(
        esp_wifi_set_config(
            WIFI_IF_STA,
            &wifi_config
        )
    );


    // 11. Start WiFi

    ESP_ERROR_CHECK(
        esp_wifi_start()
    );


    ESP_LOGI(TAG, "Connecting to WiFi...");


    // 12. Wait for Connection

    EventBits_t bits = xEventGroupWaitBits(
        wifi_event_group,
        WIFI_CONNECTED_BIT | WIFI_FAIL_BIT,
        pdFALSE,
        pdFALSE,
        portMAX_DELAY
    );


    if (bits & WIFI_CONNECTED_BIT)
    {
        ESP_LOGI(TAG, "WiFi Connected Successfully!");

        return ESP_OK;
    }

    ESP_LOGE(TAG, "WiFi Connection Failed");

    return ESP_FAIL;
}