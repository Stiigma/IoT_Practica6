#include "pir_sensor.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

static const char *TAG = "PIRSensor";
static void (*pir_callback)(bool state) = NULL;

// Queue to pass ISR events to a task (safe context)
static QueueHandle_t pir_evt_queue = NULL;

// ISR para manejar cambios en el pin del PIR
static void IRAM_ATTR pir_gpio_isr_handler(void *arg) {
    uint32_t level = (uint32_t)gpio_get_level(PIR_SENSOR_GPIO);
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (pir_evt_queue) {
        xQueueSendFromISR(pir_evt_queue, &level, &xHigherPriorityTaskWoken);
        if (xHigherPriorityTaskWoken != pdFALSE) {
            portYIELD_FROM_ISR();
        }
    }
}

// Task that receives PIR events from the ISR and calls the registered callback
static void pir_event_task(void *arg) {
    uint32_t level = 0;
    for (;;) {
        if (xQueueReceive(pir_evt_queue, &level, portMAX_DELAY) == pdTRUE) {
            if (pir_callback) {
                pir_callback((bool)level);
            }
        }
    }
}

void pir_sensor_init(void) {
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << PIR_SENSOR_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_ANYEDGE
    };
    gpio_config(&io_conf);

    // Create queue and task to handle events outside ISR context
    if (!pir_evt_queue) {
        pir_evt_queue = xQueueCreate(10, sizeof(uint32_t));
        if (pir_evt_queue == NULL) {
            ESP_LOGE(TAG, "Failed to create PIR event queue");
            return;
        }
    }

    // Crear tarea que procesará los eventos del PIR
    xTaskCreate(pir_event_task, "pir_evt_task", 2048, NULL, tskIDLE_PRIORITY + 5, NULL);

    // Instalar servicio de interrupciones y registrar handler ISR
    gpio_install_isr_service(0);
    gpio_isr_handler_add(PIR_SENSOR_GPIO, pir_gpio_isr_handler, NULL);

    ESP_LOGI(TAG, "Sensor PIR inicializado en GPIO %d", PIR_SENSOR_GPIO);
}

bool pir_sensor_is_motion_detected(void) {
    int level = gpio_get_level(PIR_SENSOR_GPIO);
    if (level == 1) {
        ESP_LOGI(TAG, "Movimiento detectado (HIGH)");
        return true;
    } else {
        ESP_LOGD(TAG, "Sin movimiento (LOW)");
        return false;
    }
}

void pir_sensor_set_callback(void (*callback)(bool state)) {
    pir_callback = callback;
    ESP_LOGI(TAG, "Callback de PIR configurado correctamente");
}
