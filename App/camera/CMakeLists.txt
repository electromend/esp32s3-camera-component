idf_component_register(SRCS "Src/camera.c" 
                        
                    INCLUDE_DIRS "Inc" 
                   
                    REQUIRES 
                    heap 
                    log 
                    driver 
                    esp_common
                    esp_psram 
                    esp32-camera 
                    esp_system 
                    config
                    )