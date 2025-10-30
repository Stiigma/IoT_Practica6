#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "config.h"

// Inicializa el módulo Wi-Fi y conecta a la red
void wifi_manager_init(void);

// Devuelve true si el Wi-Fi está conectado
bool wifi_manager_is_connected(void);

#endif // WIFI_MANAGER_H
