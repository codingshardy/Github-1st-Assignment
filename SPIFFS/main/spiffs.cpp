#include <stdio.h>
#include <string.h>
#include <dirent.h>

#include "esp_spiffs.h"
#include "esp_log.h"

#include "spiffs.h"

static const char *TAG = "SPIFFS";

#define MOUNT_PATH "/spiffs"
#define PARTITION_LABEL "storage"


// Initialize SPIFFS
esp_err_t spiffs_init()
{
    ESP_LOGI(TAG, "Initializing SPIFFS...");

    esp_vfs_spiffs_conf_t config = {};

    config.base_path = MOUNT_PATH;
    config.partition_label = PARTITION_LABEL;
    config.max_files = 5;
    config.format_if_mount_failed = true;

    esp_err_t result = esp_vfs_spiffs_register(&config);

    if (result != ESP_OK)
    {
        ESP_LOGE(TAG, "SPIFFS initialization failed: %s",
                 esp_err_to_name(result));

        return result;
    }

    ESP_LOGI(TAG, "SPIFFS mounted successfully");

    return ESP_OK;
}


// Create and write a file
void create_file(const char *filename, const char *data)
{
    char filepath[128];

    snprintf(filepath, sizeof(filepath), "%s/%s",
             MOUNT_PATH, filename);

    FILE *file = fopen(filepath, "w");

    if (file == NULL)
    {
        ESP_LOGE(TAG, "Unable to create file");
        return;
    }

    fprintf(file, "%s", data);

    fclose(file);

    ESP_LOGI(TAG, "File created and written: %s", filename);
}


// Read a file
void read_file(const char *filename)
{
    char filepath[128];

    snprintf(filepath, sizeof(filepath), "%s/%s",
             MOUNT_PATH, filename);

    FILE *file = fopen(filepath, "r");

    if (file == NULL)
    {
        ESP_LOGE(TAG, "Unable to open file");
        return;
    }

    char buffer[128];

    ESP_LOGI(TAG, "Reading file: %s", filename);

    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        printf("%s", buffer);
    }

    fclose(file);
}


// Append information to an existing file
void append_file(const char *filename, const char *data)
{
    char filepath[128];

    snprintf(filepath, sizeof(filepath), "%s/%s",
             MOUNT_PATH, filename);

    FILE *file = fopen(filepath, "a");

    if (file == NULL)
    {
        ESP_LOGE(TAG, "Unable to append to file");
        return;
    }

    fprintf(file, "%s", data);

    fclose(file);

    ESP_LOGI(TAG, "Data appended successfully");
}


// Delete a file
void delete_file(const char *filename)
{
    char filepath[128];

    snprintf(filepath, sizeof(filepath), "%s/%s",
             MOUNT_PATH, filename);

    if (remove(filepath) == 0)
    {
        ESP_LOGI(TAG, "File deleted: %s", filename);
    }
    else
    {
        ESP_LOGE(TAG, "File deletion failed");
    }
}


// Display storage information
void show_storage_info()
{
    size_t total = 0;
    size_t used = 0;

    esp_err_t result = esp_spiffs_info(
        PARTITION_LABEL,
        &total,
        &used
    );

    if (result == ESP_OK)
    {
        ESP_LOGI(TAG, "Total SPIFFS: %d bytes", (int)total);
        ESP_LOGI(TAG, "Used SPIFFS: %d bytes", (int)used);
    }
    else
    {
        ESP_LOGE(TAG, "Unable to get SPIFFS information");
    }
}