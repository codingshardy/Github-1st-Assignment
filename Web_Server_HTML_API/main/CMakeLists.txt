idf_component_register(
    SRCS "spiffs.cpp" "mqtt.cpp" "wifi.cpp" "gpio.cpp" "main.cpp" "eeprom.cpp" "webserver.cpp"
    INCLUDE_DIRS ""
    PRIV_REQUIRES nvs_flash mqtt esp_wifi driver spiffs  esp_http_server
)
