idf_component_register(SRCS "main.c" "actuator.c" "pir_sensor.c" "mqtt_manager.c" "wifi_manager.c"
                       INCLUDE_DIRS "."
                       REQUIRES esp_wifi nvs_flash esp_netif esp_event driver mqtt)
