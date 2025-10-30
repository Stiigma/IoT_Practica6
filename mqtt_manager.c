#include "mqtt_manager.h"
#include "wifi_manager.h"


static const char *TAG = "MQTTManager";
static esp_mqtt_client_handle_t mqtt_client = NULL;
static void (*message_callback)(const char *topic, const char *data) = NULL;

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data) {
    esp_mqtt_event_handle_t event = event_data;

    switch (event_id) {
        case MQTT_EVENT_CONNECTED:
            ESP_LOGI(TAG, "Conectado al broker MQTT (%s)", MQTT_BROKER_URI);
            // Suscripción a los feeds de Adafruit IO
            esp_mqtt_client_subscribe(mqtt_client, FEED_MOVIMIENTO, 1);
            ESP_LOGI(TAG, "Suscrito al feed: %s", FEED_MOVIMIENTO);

            esp_mqtt_client_subscribe(mqtt_client, FEED_ESTADO, 1);
            ESP_LOGI(TAG, "Suscrito al feed: %s", FEED_ESTADO);
            break;

        case MQTT_EVENT_DISCONNECTED:
            ESP_LOGW(TAG, "Desconectado del broker MQTT. Reintentando...");
            break;

        case MQTT_EVENT_SUBSCRIBED:
            ESP_LOGI(TAG, "Suscripción confirmada (msg_id=%d)", event->msg_id);
            break;

        case MQTT_EVENT_PUBLISHED:
            ESP_LOGI(TAG, "Mensaje publicado correctamente (msg_id=%d)", event->msg_id);
            break;

        case MQTT_EVENT_DATA:
            ESP_LOGI(TAG, "Mensaje recibido:");
            ESP_LOGI(TAG, "Tópico: %.*s", event->topic_len, event->topic);
            ESP_LOGI(TAG, "Datos:  %.*s", event->data_len, event->data);
            if (message_callback) {
                char topic[128] = {0};
                char data[128] = {0};
                snprintf(topic, sizeof(topic), "%.*s", event->topic_len, event->topic);
                snprintf(data, sizeof(data), "%.*s", event->data_len, event->data);
                message_callback(topic, data);
            }
            break;

        case MQTT_EVENT_ERROR:
            ESP_LOGE(TAG, "Error en la conexión MQTT");
            break;

        default:
            ESP_LOGD(TAG, "Evento MQTT no manejado: %d", event_id);
            break;
    }
}

void mqtt_manager_start(void) {
    if (!wifi_manager_is_connected()) {
        ESP_LOGE(TAG, "Wi-Fi no conectado. No se puede iniciar MQTT.");
        return;
    }

    esp_mqtt_client_config_t mqtt_cfg = {
        .broker = {
            .address = {
                .uri = MQTT_BROKER_URI,
                .port = 1883,
            },
        },
        .credentials = {
            .username = AIO_USERNAME,
            .authentication = {
                .password = AIO_KEY,
            },
        },
    };

    mqtt_client = esp_mqtt_client_init(&mqtt_cfg);
    esp_mqtt_client_register_event(mqtt_client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);

    ESP_LOGI(TAG, "Conectando al broker MQTT: %s", MQTT_BROKER_URI);
    esp_mqtt_client_start(mqtt_client);
}

void mqtt_manager_publish(const char *topic, const char *message) {
    if (!mqtt_client) {
        ESP_LOGE(TAG, "Cliente MQTT no inicializado. No se puede publicar.");
        return;
    }

    int msg_id = esp_mqtt_client_publish(mqtt_client, topic, message, 0, 1, 0);
    if (msg_id >= 0) {
        ESP_LOGI(TAG, "Publicando en %s → %s (msg_id=%d)", topic, message, msg_id);
    } else {
        ESP_LOGE(TAG, "Error al publicar mensaje MQTT");
    }
}

void mqtt_manager_set_message_callback(void (*callback)(const char *topic, const char *data)) {
    message_callback = callback;
}
