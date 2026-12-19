#ifndef MQTT_H
#define MQTT_H

void mqtt_init();

void mqtt_publish(
    const char *topic,
    const char *message
);

void mqtt_subscribe(
    const char *topic
);

#endif