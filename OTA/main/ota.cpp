#include "ota.h"

#include <cstring>

#include "esp_log.h"
#include "esp_http_client.h"
#include "esp_ota_ops.h"
#include "esp_partition.h"
#include "esp_system.h"

static const char *TAG = "OTA";

#define OTA_BUFFER_SIZE 1024

esp_err_t ota_perform_update(const char *firmware_url)
{
    esp_err_t err;

    ESP_LOGI(TAG, "Starting OTA firmware update");

    // ------------------------------------------------
    // STEP 1: Find the inactive OTA partition
    // ------------------------------------------------

    const esp_partition_t *update_partition =
        esp_ota_get_next_update_partition(NULL);

    if (update_partition == nullptr)
    {
        ESP_LOGE(TAG, "OTA partition not found");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Target partition: %s",
             update_partition->label);

    // ------------------------------------------------
    // STEP 2: Configure HTTP client
    // ------------------------------------------------

    esp_http_client_config_t config = {};

    config.url = firmware_url;
    config.timeout_ms = 15000;
    config.buffer_size = OTA_BUFFER_SIZE;

    esp_http_client_handle_t client =
        esp_http_client_init(&config);

    if (client == nullptr)
    {
        ESP_LOGE(TAG, "HTTP client initialization failed");
        return ESP_FAIL;
    }

    // ------------------------------------------------
    // STEP 3: Open HTTP connection
    // ------------------------------------------------

    err = esp_http_client_open(client, 0);

    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "HTTP connection failed: %s",
                 esp_err_to_name(err));

        esp_http_client_cleanup(client);
        return err;
    }

    int64_t content_length =
        esp_http_client_fetch_headers(client);

    int status_code =
        esp_http_client_get_status_code(client);

    ESP_LOGI(TAG, "HTTP Status: %d", status_code);
    ESP_LOGI(TAG, "Firmware Size: %lld bytes",
             (long long)content_length);

    if (status_code != 200)
    {
        ESP_LOGE(TAG, "HTTP server returned an error");

        esp_http_client_close(client);
        esp_http_client_cleanup(client);

        return ESP_FAIL;
    }

    if (content_length <= 0 ||
        content_length > update_partition->size)
    {
        ESP_LOGE(TAG, "Invalid firmware size");

        esp_http_client_close(client);
        esp_http_client_cleanup(client);

        return ESP_FAIL;
    }

    // ------------------------------------------------
    // STEP 4: Begin OTA update
    // ------------------------------------------------

    esp_ota_handle_t ota_handle = 0;

    err = esp_ota_begin(
        update_partition,
        OTA_SIZE_UNKNOWN,
        &ota_handle
    );

    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "OTA begin failed: %s",
                 esp_err_to_name(err));

        esp_http_client_close(client);
        esp_http_client_cleanup(client);

        return err;
    }

    ESP_LOGI(TAG, "OTA writing started");

    // ------------------------------------------------
    // STEP 5: Download and write firmware
    // ------------------------------------------------

    char buffer[OTA_BUFFER_SIZE];

    int data_read = 0;
    int total_read = 0;

    while (true)
    {
        data_read = esp_http_client_read(
            client,
            buffer,
            sizeof(buffer)
        );

        if (data_read < 0)
        {
            ESP_LOGE(TAG, "HTTP read error");

            esp_ota_abort(ota_handle);

            esp_http_client_close(client);
            esp_http_client_cleanup(client);

            return ESP_FAIL;
        }

        if (data_read == 0)
        {
            break;
        }

        err = esp_ota_write(
            ota_handle,
            buffer,
            data_read
        );

        if (err != ESP_OK)
        {
            ESP_LOGE(TAG, "OTA write failed: %s",
                     esp_err_to_name(err));

            esp_ota_abort(ota_handle);

            esp_http_client_close(client);
            esp_http_client_cleanup(client);

            return err;
        }

        total_read += data_read;

        ESP_LOGI(TAG, "Downloaded: %d / %lld bytes",
                 total_read,
                 (long long)content_length);
    }

    // ------------------------------------------------
    // STEP 6: Verify downloaded data
    // ------------------------------------------------

    bool complete =
        esp_http_client_is_complete_data_received(client);

    esp_http_client_close(client);
    esp_http_client_cleanup(client);

    if (!complete || total_read != content_length)
    {
        ESP_LOGE(TAG, "Incomplete firmware download");

        esp_ota_abort(ota_handle);

        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Firmware downloaded successfully");

    // ------------------------------------------------
    // STEP 7: Validate firmware image
    // ------------------------------------------------

    err = esp_ota_end(ota_handle);

    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Firmware validation failed: %s",
                 esp_err_to_name(err));

        return err;
    }

    ESP_LOGI(TAG, "Firmware validation successful");

    // ------------------------------------------------
    // STEP 8: Select new firmware boot partition
    // ------------------------------------------------

    err = esp_ota_set_boot_partition(update_partition);

    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Boot partition selection failed");

        return err;
    }

    ESP_LOGI(TAG, "New firmware selected successfully");

    // ------------------------------------------------
    // STEP 9: Restart ESP32
    // ------------------------------------------------

    ESP_LOGI(TAG, "Restarting ESP32...");

    esp_restart();

    return ESP_OK;
}