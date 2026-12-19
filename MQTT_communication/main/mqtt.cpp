#include "mqtt.h"

#include "mqtt_client.h"
#include "esp_log.h"

static const char *TAG = "MQTT";

static esp_mqtt_client_handle_t mqtt_client;

static bool mqtt_connected = false;


// MQTT Event Handler

static void mqtt_event_handler(
    void *handler_args,
    esp_event_base_t base,
    int32_t event_id,
    void *event_data
)
{
    esp_mqtt_event_handle_t event =
        (esp_mqtt_event_handle_t)event_data;

    switch ((esp_mqtt_event_id_t)event_id)
    {
        case MQTT_EVENT_CONNECTED:

            mqtt_connected = true;

            ESP_LOGI(TAG, "MQTT Connected Successfully");

            break;


        case MQTT_EVENT_DISCONNECTED:

            mqtt_connected = false;

            ESP_LOGW(TAG, "MQTT Disconnected");

            break;


        case MQTT_EVENT_SUBSCRIBED:

            ESP_LOGI(TAG, "Subscription Successful");

            break;


        case MQTT_EVENT_PUBLISHED:

            ESP_LOGI(TAG, "Message Published");

            break;


        case MQTT_EVENT_DATA:

            ESP_LOGI(TAG, "Message Received");

            printf(
                "Topic: %.*s\n",
                event->topic_len,
                event->topic
            );

            printf(
                "Message: %.*s\n",
                event->data_len,
                event->data
            );

            break;


        case MQTT_EVENT_ERROR:

            ESP_LOGE(TAG, "MQTT Error");

            break;


        default:

            break;
    }
}


// Initialize MQTT

void mqtt_init()
{
    esp_mqtt_client_config_t config = {};

    config.broker.address.uri =
        "mqtt://broker.hivemq.com";

    mqtt_client = esp_mqtt_client_init(&config);

    ESP_ERROR_CHECK(
        esp_mqtt_client_register_event(
            mqtt_client,
                MQTT_EVENT_ANY,
            mqtt_event_handler,
            NULL
        )
    );

    ESP_ERROR_CHECK(
        esp_mqtt_client_start(mqtt_client)
    );
}


// Publish Message

void mqtt_publish(
    const char *topic,
    const char *message
)
{
    if (!mqtt_connected)
    {
        ESP_LOGW(TAG, "MQTT is not connected");

        return;
    }

    esp_mqtt_client_publish(
        mqtt_client,
        topic,
        message,
        0,
        1,
        0
    );
}


// Subscribe to Topic

void mqtt_subscribe(const char *topic)
{
    if (!mqtt_connected)
    {
        ESP_LOGW(TAG, "MQTT is not connected");

        return;
    }

    esp_mqtt_client_subscribe(
        mqtt_client,
        topic,
        0
    );
}