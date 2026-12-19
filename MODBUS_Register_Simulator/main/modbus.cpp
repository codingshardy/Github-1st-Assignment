#include <stdio.h>
#include <string.h>

#include "modbus.h"
#include "crc.h"
#include "esp_log.h"

static const char *TAG = "MODBUS";

#define SLAVE_ID 1
#define REGISTER_COUNT 4

// Simulated holding registers
static uint16_t holding_registers[REGISTER_COUNT] =
{
    230,
    50,
    120,
    28
};

// Generate Modbus Exception Response
static size_t create_exception_response(
    uint8_t function_code,
    uint8_t exception_code,
    uint8_t *response
)
{
    response[0] = SLAVE_ID;

    response[1] = function_code | 0x80;

    response[2] = exception_code;

    uint16_t crc = modbus_crc16(response, 3);

    response[3] = crc & 0xFF;

    response[4] = (crc >> 8) & 0xFF;

    return 5;
}

// Initialize Modbus
void modbus_init()
{
    ESP_LOGI(TAG, "Modbus Simulator Initialized");

    modbus_print_registers();
}


// Display register values
void modbus_print_registers()
{
    ESP_LOGI(TAG, "Holding Register Values:");

    for (int i = 0; i < REGISTER_COUNT; i++)
    {
        ESP_LOGI(
            TAG,
            "Register %d = %d",
            i,
            holding_registers[i]
        );
    }
}


// Process Modbus request
size_t modbus_process_request(
    const uint8_t *request,
    size_t request_length,
    uint8_t *response
)
{
    // Minimum Modbus RTU request length
    if (request_length < 8)
    {
        ESP_LOGE(TAG, "Invalid request length");
        return 0;
    }

    // Check slave address
    if (request[0] != SLAVE_ID)
    {
        ESP_LOGE(TAG, "Incorrect slave ID");
        return 0;
    }

    // Extract received CRC
    uint16_t received_crc =
        request[request_length - 2] |
        (request[request_length - 1] << 8);

    // Calculate CRC
    uint16_t calculated_crc =
        modbus_crc16(request, request_length - 2);

    if (received_crc != calculated_crc)
    {
        ESP_LOGE(TAG, "CRC validation failed");
        return 0;
    }

    ESP_LOGI(TAG, "CRC validation successful");

    uint8_t function_code = request[1];

    // Function Code 03: Read Holding Registers
    if (function_code == 0x03)
    {
        uint16_t start_address =
            (request[2] << 8) | request[3];

        uint16_t quantity =
            (request[4] << 8) | request[5];

if (quantity == 0 || quantity > 125)
{
    return create_exception_response(
        function_code,
        0x03,
        response
    );
}

if (start_address >= REGISTER_COUNT ||
    quantity > REGISTER_COUNT - start_address)
{
    return create_exception_response(
        function_code,
        0x02,
        response
    );
}

        response[0] = SLAVE_ID;
        response[1] = 0x03;
        response[2] = quantity * 2;

        size_t index = 3;

        for (int i = 0; i < quantity; i++)
        {
            uint16_t value =
                holding_registers[start_address + i];

            response[index++] = value >> 8;
            response[index++] = value & 0xFF;
        }

        uint16_t crc =
            modbus_crc16(response, index);

        response[index++] = crc & 0xFF;
        response[index++] = crc >> 8;

        ESP_LOGI(TAG, "Read request processed");

        return index;
    }

    // Function Code 06: Write Single Register
    else if (function_code == 0x06)
    {
        uint16_t address =
            (request[2] << 8) | request[3];

        uint16_t value =
            (request[4] << 8) | request[5];

    if (address >= REGISTER_COUNT)
    {
        return create_exception_response(
            function_code,
            0x02,
            response
        );
    }
        holding_registers[address] = value;

        // FC06 response echoes the request
        memcpy(response, request, 6);

        uint16_t crc =
            modbus_crc16(response, 6);

        response[6] = crc & 0xFF;
        response[7] = crc >> 8;

        ESP_LOGI(
            TAG,
            "Register %d updated to %d",
            address,
            value
        );

        return 8;
    }

    ESP_LOGE(TAG, "Unsupported function code");

    return create_exception_response(
        function_code,
        0x01,
        response
    );
}