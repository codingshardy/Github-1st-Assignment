#ifndef EEPROM_H
#define EEPROM_H

#include <stdint.h>

// Initialize NVS
void eeprom_init();

// Write integer data
void eeprom_write(const char *key, int32_t value);

// Read integer data
int32_t eeprom_read(const char *key);

// Close NVS
void eeprom_close();

#endif