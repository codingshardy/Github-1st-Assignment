#include "wifi.h"
#include "ota.h"

#include "nvs_flash.h"
#include "esp_log.h"
#include "esp_err.h"

static const char *TAG = "MAIN";

#define FIRMWARE_URL "http://10.129.2.219:8000/build/testing.bin"

extern "C" void app_main(void)
{
    ESP_LOGI(TAG, "Starting OTA Application");

    // Initialize NVS
    esp_err_t ret = nvs_flash_init();

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }

    ESP_ERROR_CHECK(ret);

    ESP_LOGI(TAG, "NVS initialized");

    // Connect Wi-Fi
    ret = wifi_init_sta();

    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Wi-Fi connection failed");
        return;
    }

    ESP_LOGI(TAG, "Wi-Fi ready for OTA");
        // 3. Firmware version information
    ESP_LOGI(TAG, "================================");
    ESP_LOGI(TAG, "OTA FIRMWARE VERSION: 2.0");
    ESP_LOGI(TAG, "Running from updated firmware!");
    ESP_LOGI(TAG, "================================");


    // Start firmware update
    ESP_LOGI(TAG, "Starting firmware download");

    ret = ota_perform_update(FIRMWARE_URL);

    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "OTA update failed: %s",
                 esp_err_to_name(ret));
    }
}