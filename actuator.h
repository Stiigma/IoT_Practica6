#ifndef ACTUATOR_H
#define ACTUATOR_H

#include "driver/gpio.h"
#include "esp_log.h"
#include "config.h"

// Inicializa los pines del buzzer y LED
void actuator_init(void);

// Activa la alarma (enciende LED y buzzer) por un tiempo determinado (ms)
void actuator_trigger_alarm(int duration_ms);

// Apaga manualmente la alarma (LED y buzzer)
void actuator_stop_alarm(void);

#endif // ACTUATOR_H
