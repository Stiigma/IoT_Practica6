#ifndef CONFIG_H
#define CONFIG_H

// ==============================
// CONFIGURACIÓN GENERAL DEL SISTEMA
// ==============================
#define WIFI_SSID       "Totalpay-70A5"
#define WIFI_PASS       "SecurePass123"

// ==============================
// CONFIGURACIÓN DE ADAFRUIT IO
// ==============================
// Sustituye con tu usuario y tu clave AIO desde https://io.adafruit.com
#define AIO_USERNAME    "stiigma"
#define AIO_KEY         "API_KEY_HERE"  // Reemplaza con tu clave AIO real

// Broker MQTT de Adafruit IO
#define MQTT_BROKER_URI "mqtt://io.adafruit.com"

// ==============================
// FEEDS (TÓPICOS MQTT)
// ==============================
// Ejemplo: usuario/feeds/movimiento
#define FEED_MOVIMIENTO  AIO_USERNAME "/feeds/movimiento"
#define FEED_ESTADO      AIO_USERNAME "/feeds/estado_alarma"  // opcional para dashboard

// ==============================
// CONFIGURACIÓN DE GPIO
// ==============================
// Pines del ESP32 (ajusta según tu conexión real)
#define PIR_SENSOR_GPIO      4     // GPIO para el sensor PIR
#define BUZZER_GPIO          18    // GPIO para el buzzer
#define LED_GPIO             2     // GPIO del LED (opcional)

// ==============================
// PARÁMETROS DEL SISTEMA
// ==============================
#define ALARMA_DURATION_MS   3000   // Duración de la alarma en milisegundos

#endif // CONFIG_H
