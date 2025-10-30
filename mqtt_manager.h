#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include "mqtt_client.h"
#include "esp_log.h"
#include "config.h"

// Inicializa y arranca el cliente MQTT
void mqtt_manager_start(void);

// Publica un mensaje en un feed de Adafruit IO
void mqtt_manager_publish(const char *topic, const char *message);

// Callback (opcional) que puedes definir en main.c para procesar mensajes entrantes
void mqtt_manager_set_message_callback(void (*callback)(const char *topic, const char *data));

#endif // MQTT_MANAGER_H
