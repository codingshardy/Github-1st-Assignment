#include <stdio.h>
#include <string.h>

#include "webserver.h"

#include "esp_http_server.h"
#include "esp_log.h"
#include "driver/gpio.h"

static const char *TAG = "WEBSERVER";

#define LED_PIN GPIO_NUM_15

static bool led_state = false;


// HTML Dashboard
static const char webpage[] =
"<!DOCTYPE html>"
"<html>"
"<head>"
"<title>ESP32 Dashboard</title>"
"<style>"
"body{font-family:Arial;text-align:center;margin-top:80px;}"
"button{padding:15px 30px;margin:10px;font-size:18px;}"
"</style>"
"</head>"
"<body>"
"<h1>ESP32 Device Dashboard</h1>"
"<h2>LED Control</h2>"
"<button onclick=\"fetch('/api/led/on',{method:'POST'})\">LED ON</button>"
"<button onclick=\"fetch('/api/led/off',{method:'POST'})\">LED OFF</button>"
"<h3 id='status'>Status: Unknown</h3>"
"<script>"
"setInterval(()=>{"
"fetch('/api/status').then(r=>r.json()).then(d=>{"
"document.getElementById('status').innerHTML='LED: '+d.led;"
"});"
"},1000);"
"</script>"
"</body>"
"</html>";


// Main webpage handler
static esp_err_t root_handler(httpd_req_t *req)
{
    httpd_resp_set_type(req, "text/html");

    httpd_resp_send(req, webpage, HTTPD_RESP_USE_STRLEN);

    return ESP_OK;
}


// LED ON API
static esp_err_t led_on_handler(httpd_req_t *req)
{
    gpio_set_level(LED_PIN, 1);

    led_state = true;

    httpd_resp_sendstr(req, "LED ON");

    ESP_LOGI(TAG, "LED turned ON");

    return ESP_OK;
}


// LED OFF API
static esp_err_t led_off_handler(httpd_req_t *req)
{
    gpio_set_level(LED_PIN, 0);

    led_state = false;

    httpd_resp_sendstr(req, "LED OFF");

    ESP_LOGI(TAG, "LED turned OFF");

    return ESP_OK;
}


// Status API
static esp_err_t status_handler(httpd_req_t *req)
{
    char response[100];

    snprintf(
        response,
        sizeof(response),
        "{\"device\":\"ESP32\",\"led\":\"%s\",\"status\":\"running\"}",
        led_state ? "ON" : "OFF"
    );

    httpd_resp_set_type(req, "application/json");

    httpd_resp_sendstr(req, response);

    return ESP_OK;
}


// Start server
void webserver_start()
{
    gpio_reset_pin(LED_PIN);

    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    gpio_set_level(LED_PIN, 0);

    httpd_config_t config = HTTPD_DEFAULT_CONFIG();

    httpd_handle_t server = NULL;

    if (httpd_start(&server, &config) == ESP_OK)
    {
        ESP_LOGI(TAG, "HTTP Server Started");

        httpd_uri_t root_uri = {
            .uri = "/",
            .method = HTTP_GET,
            .handler = root_handler,
            .user_ctx = NULL
        };

        httpd_register_uri_handler(server, &root_uri);


        httpd_uri_t on_uri = {
            .uri = "/api/led/on",
            .method = HTTP_POST,
            .handler = led_on_handler,
            .user_ctx = NULL
        };

        httpd_register_uri_handler(server, &on_uri);


        httpd_uri_t off_uri = {
            .uri = "/api/led/off",
            .method = HTTP_POST,
            .handler = led_off_handler,
            .user_ctx = NULL
        };

        httpd_register_uri_handler(server, &off_uri);


        httpd_uri_t status_uri = {
            .uri = "/api/status",
            .method = HTTP_GET,
            .handler = status_handler,
            .user_ctx = NULL
        };

        httpd_register_uri_handler(server, &status_uri);
    }
    else
    {
        ESP_LOGE(TAG, "Failed to start HTTP server");
    }
}