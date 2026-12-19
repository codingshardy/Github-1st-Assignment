#include "eeprom.h"

#include "nvs_flash.h"
#include "nvs.h"

#include "esp_log.h"

static const char *TAG = "EEPROM";

static nvs_handle_t my_handle;


// Initialize NVS

void eeprom_init()
{
    esp_err_t err = nvs_flash_init();

    if (err == ESP_ERR_NVS_NO_FREE_PAGES ||
        err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());

        err = nvs_flash_init();
    }

    ESP_ERROR_CHECK(err);

    // Open NVS Namespace

    ESP_ERROR_CHECK(
        nvs_open(
            "storage",
            NVS_READWRITE,
            &my_handle
        )
    );

    ESP_LOGI(TAG, "NVS Initialized Successfully");
}


// Write Data

void eeprom_write(const char *key, int32_t value)
{
    ESP_ERROR_CHECK(
        nvs_set_i32(
            my_handle,
            key,
            value
        )
    );

    // Commit changes

    ESP_ERROR_CHECK(nvs_commit(my_handle));

    ESP_LOGI(
        TAG,
        "Data Written: %ld",
        (long)value
    );
}


// Read Data

int32_t eeprom_read(const char *key)
{
    int32_t value = 0;

    esp_err_t err = nvs_get_i32(
        my_handle,
        key,
        &value
    );

    if (err == ESP_OK)
    {
        ESP_LOGI(
            TAG,
            "Data Read: %ld",
            (long)value
        );
    }
    else if (err == ESP_ERR_NVS_NOT_FOUND)
    {
        ESP_LOGW(TAG, "Key not found: %s", key);
    }
    else
    {
        ESP_LOGE(TAG, "Read failed: %s", esp_err_to_name(err));
    }

    return value;
}


// Close NVS

void eeprom_close()
{
    nvs_close(my_handle);

    ESP_LOGI(TAG, "NVS Closed");
} 