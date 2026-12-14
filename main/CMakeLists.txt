idf_component_register(SRCS "dashboard.cpp" "main.cpp" 
                    INCLUDE_DIRS "." "include"
                    REQUIRES    freertos nvs_flash joltwallet__littlefs mdns esp_netif esp_wifi cjson esp_http_client
                                mbedtls
                                devices gui)

