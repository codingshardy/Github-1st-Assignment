#include <stdio.h>
#include <string.h>
#include "mqtt.h"
#include "cJSON.h"
#include <stdlib.h>
#include <string.h>
#include "mqtt_client.h"
#include "esp_log.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


// MQTT Broker

#define MQTT_BROKER "mqtt://broker.emqx.io"


// MQTT Topics

#define REQUEST_TOPIC  "esp32/shardy/request"
#define RESPONSE_TOPIC "esp32/shardy/response"
#define DATA_TOPIC     "esp32/shardy/data"


static const char *TAG = "MQTT";

static esp_mqtt_client_handle_t client = NULL;

static volatile bool mqtt_connected = false;


// Generate Sensor Data

void get_sensor_data(char *buffer, size_t size)
{
    float temperature = 28.5;
    float humidity = 65.2;

    snprintf(
        buffer,
        size,
        "{\"temperature\":%.1f,\"humidity\":%.1f}",
        temperature,
        humidity
    );
}


// Publish Sensor Data

void publish_data(const char *topic)
{
    if (!mqtt_connected)
    {
        ESP_LOGW(TAG, "MQTT not connected");

        return;
    }

    char data[128];

    get_sensor_data(data, sizeof(data));

    int msg_id = esp_mqtt_client_publish(
        client,
        topic,
        data,
        0,
        1,
        0
    );

    ESP_LOGI(
        TAG,
        "Published message ID: %d",
        msg_id
    );

    ESP_LOGI(TAG, "Data: %s", data);
}


// Periodic Publishing Task

void periodic_publish_task(void *parameter)
{
    while (1)
    {
        if (mqtt_connected)
        {
            ESP_LOGI(TAG, "Periodic data publishing");

            publish_data(DATA_TOPIC);
        }

        // Wait 5 seconds

        vTaskDelay(
            pdMS_TO_TICKS(5000)
        );
    }
}


// MQTT Event Handler

static void mqtt_event_handler(
    void *handler_args,
    esp_event_base_t base,
    int32_t event_id,
    void *event_data)
{
    esp_mqtt_event_handle_t event =
        (esp_mqtt_event_handle_t)event_data;


    switch ((esp_mqtt_event_id_t)event_id)
    {

        // Connected to Broker

        case MQTT_EVENT_CONNECTED:

            ESP_LOGI(TAG, "MQTT Connected!");

            mqtt_connected = true;


            // Subscribe to Request Topic

            esp_mqtt_client_subscribe(
                client,
                REQUEST_TOPIC,
                1
            );

            ESP_LOGI(TAG, "Subscribed to request topic");

            break;


        // Disconnected from Broker

        case MQTT_EVENT_DISCONNECTED:

            ESP_LOGW(TAG, "MQTT Disconnected!");

            mqtt_connected = false;

            break;


        // Received Message

        case MQTT_EVENT_DATA:
        {
            ESP_LOGI(TAG, "Message Received");

            ESP_LOGI(TAG, "Received payload: '%.*s'",
                    event->data_len,
                    event->data);

            // Allocate memory for JSON payload
            char *json_buffer = (char *)malloc(event->data_len + 1);

            if (json_buffer == NULL)
            {
                ESP_LOGE(TAG, "Memory allocation failed");
                break;
            }

            // Copy payload into buffer
            memcpy(json_buffer, event->data, event->data_len);

            // Add string termination
            json_buffer[event->data_len] = '\0';

            // Parse JSON
            cJSON *root = cJSON_Parse(json_buffer);

            if (root != NULL)
            {
                // Extract "msg" field
                cJSON *msg = cJSON_GetObjectItem(root, "msg");

                if (cJSON_IsString(msg))
                {
                    if (strcmp(msg->valuestring, "GET") == 0)
                    {
                        ESP_LOGI(TAG, "GET command recognised!");

                        publish_data(RESPONSE_TOPIC);
                    }
                    else
                    {
                        ESP_LOGW(TAG, "Unknown command: %s",
                                msg->valuestring);
                    }
                }
                else
                {
                    ESP_LOGW(TAG, "Missing or invalid msg field");
                }

                cJSON_Delete(root);
            }
            else
            {
                ESP_LOGE(TAG, "Invalid JSON received");
            }

            free(json_buffer);

            break;
        }


        default:

            break;
    }
}


// MQTT Initialization

esp_err_t mqtt_init()
{
    esp_mqtt_client_config_t mqtt_config = {};

    mqtt_config.broker.address.uri = "mqtt://broker.emqx.io";
    mqtt_config.network.timeout_ms = 10000;
    mqtt_config.network.reconnect_timeout_ms = 5000;

    // Initialize MQTT Client

    client = esp_mqtt_client_init(&mqtt_config);

    if (client == NULL)
    {
        ESP_LOGE(TAG, "MQTT initialization failed");

        return ESP_FAIL;
    }


    // Register Event Handler

    esp_err_t ret = esp_mqtt_client_register_event(
        client,
        MQTT_EVENT_ANY,
        mqtt_event_handler,
        NULL
    );

    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Event registration failed");

        return ret;
    }


    // Start MQTT Client

    ret = esp_mqtt_client_start(client);

    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "MQTT start failed");

        return ret;
    }


    // Create Periodic Publishing Task

    BaseType_t task_status = xTaskCreate(
        periodic_publish_task,
        "periodic_publish",
        4096,
        NULL,
        5,
        NULL
    );

    if (task_status != pdPASS)
    {
        ESP_LOGE(TAG, "Task creation failed");

        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "MQTT Initialized");

    return ESP_OK;
}