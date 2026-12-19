#ifndef SPIFFS_H
#define SPIFFS_H

#include "esp_err.h"

esp_err_t spiffs_init();

void create_file(const char *filename, const char *data);

void read_file(const char *filename);

void append_file(const char *filename, const char *data);

void delete_file(const char *filename);

void show_storage_info();

#endif