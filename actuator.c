#include "actuator.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "Actuator";

void actuator_init(void) {
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << LED_GPIO) | (1ULL << BUZZER_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);

    // Inicializa apagados
    gpio_set_level(LED_GPIO, 0);
    gpio_set_level(BUZZER_GPIO, 0);

    ESP_LOGI(TAG, "Actuador inicializado (LED GPIO=%d, BUZZER GPIO=%d)", LED_GPIO, BUZZER_GPIO);
}

void actuator_trigger_alarm(int duration_ms) {
    ESP_LOGI(TAG, "⚠️  Alarma activada por %d ms", duration_ms);

    // Enciende LED integrado
    gpio_set_level(LED_GPIO, 1);

    // Enciende buzzer (si está conectado)
    gpio_set_level(BUZZER_GPIO, 1);

    // Mantiene la alarma activa durante el intervalo
    vTaskDelay(pdMS_TO_TICKS(duration_ms));

    // Apaga ambos
    gpio_set_level(LED_GPIO, 0);
    gpio_set_level(BUZZER_GPIO, 0);

    ESP_LOGI(TAG, "✅ Alarma desactivada");
}

void actuator_stop_alarm(void) {
    gpio_set_level(LED_GPIO, 0);
    gpio_set_level(BUZZER_GPIO, 0);
    ESP_LOGI(TAG, "⛔ Alarma detenida manualmente");
}
