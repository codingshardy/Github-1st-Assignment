idf_component_register(
    SRCS "mqtt.cpp" "wifi.cpp" "gpio.cpp" "main.cpp" "eeprom.cpp"
    INCLUDE_DIRS ""
    PRIV_REQUIRES nvs_flash mqtt esp_wifi driver
)
