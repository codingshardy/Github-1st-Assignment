#ifndef MODBUS_H
#define MODBUS_H

#include <stdint.h>
#include <stddef.h>

void modbus_init();

size_t modbus_process_request(
    const uint8_t *request,
    size_t request_length,
    uint8_t *response
);

void modbus_print_registers();

#endif