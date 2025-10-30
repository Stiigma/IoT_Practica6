#ifndef PIR_SENSOR_H
#define PIR_SENSOR_H

#include "driver/gpio.h"
#include "esp_log.h"
#include "config.h"

// Inicializa el sensor PIR (configura el GPIO)
void pir_sensor_init(void);

// Devuelve el estado actual del PIR: true = movimiento detectado
bool pir_sensor_is_motion_detected(void);

// Registra un callback que se ejecutará automáticamente cuando se detecte movimiento
void pir_sensor_set_callback(void (*callback)(bool state));

#endif // PIR_SENSOR_H
