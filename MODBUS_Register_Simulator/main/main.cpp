#include <stdio.h>

#include "crc.h"
#include "esp_log.h"

static const char *TAG = "MODBUS_CRC";

extern "C" void app_main()
{
    // Modbus RTU request
    uint8_t request[] = {
        0x01,
        0x03,
        0x00,
        0x00,
        0x00,
        0x02
    };

    size_t length = sizeof(request);

    // Calculate CRC
    uint16_t crc = modbus_crc16(request, length);

    ESP_LOGI(TAG, "Modbus Request:");

    for (size_t i = 0; i < length; i++)
    {
        printf("%02X ", request[i]);
    }

    printf("\n");

    ESP_LOGI(TAG, "Calculated CRC: 0x%04X", crc);

    // Modbus transmits CRC low byte first
    ESP_LOGI(TAG, "CRC Low Byte: 0x%02X", crc & 0xFF);

    ESP_LOGI(TAG, "CRC High Byte: 0x%02X", (crc >> 8) & 0xFF);
}