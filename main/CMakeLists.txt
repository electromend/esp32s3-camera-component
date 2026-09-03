idf_component_register(SRCS "main.c"
                        
                    INCLUDE_DIRS "." 
                    
                    REQUIRES lvgl freertos log driver esp_common esp_psram esp32-camera esp_system driver config camera
                    )
