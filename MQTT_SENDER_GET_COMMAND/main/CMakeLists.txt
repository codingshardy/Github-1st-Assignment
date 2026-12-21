idf_component_register(
    SRCS "spiffs.cpp" "mqtt.cpp" "wifi.cpp" "gpio.cpp" "main.cpp" "eeprom.cpp" "webserver.cpp" "crc.cpp" "modbus.cpp" "ota.cpp"
    INCLUDE_DIRS ""
    PRIV_REQUIRES nvs_flash mqtt esp_wifi driver spiffs esp_http_server esp_http_client app_update json
)
