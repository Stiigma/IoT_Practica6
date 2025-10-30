#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "pir_sensor.h"
#include "actuator.h"
#include "config.h"

static const char *TAG = "Main";

// Callback que se ejecuta cada vez que cambia el estado del PIR
static void pir_event_handler(bool state) {
    if (state) {
        ESP_LOGI(TAG, "Movimiento detectado → Activando alarma");
        actuator_trigger_alarm(ALARMA_DURATION_MS);
    } else {
        ESP_LOGI(TAG, "No hay movimiento → Sistema en reposo");
    }
}

void app_main(void) {
    ESP_LOGI(TAG, "==== INICIO DE PRUEBA: PIR + ACTUADOR ====");

    // Inicialización de componentes
    actuator_init();
    pir_sensor_init();

    // Registrar el callback para que se ejecute en cada detección
    pir_sensor_set_callback(pir_event_handler);

    ESP_LOGI(TAG, "Sistema listo. Esperando detección de movimiento...");

    // Bucle principal vacío: el callback maneja los eventos
    while (true) {
        vTaskDelay(pdMS_TO_TICKS(1000));  // Mantener el task vivo
    }
}
