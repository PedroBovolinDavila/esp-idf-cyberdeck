idf_component_register(SRC_DIRS "." "drivers" "ui" "core"
    INCLUDE_DIRS "." "drivers" "ui" "core"
    REQUIRES esp_driver_i2c esp_driver_gpio esp_timer esp_hw_support esp_wifi esp_event esp_netif esp_http_server nvs_flash lwip json
    EMBED_TXTFILES "panel.html")
