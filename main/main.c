
#include <stdio.h>

#include "esp_log.h"
#include "esp_err.h"

#include "camera.h"


static const char *TAG = "MAIN";


void app_main(void)
{
    ESP_LOGI(TAG,"System Start");


    /*
     * Camera Initialize
     */

    esp_err_t ret;

    ret = camera_init();

    if(ret != ESP_OK)
    {
        ESP_LOGE(TAG,"Camera Init Failed");

        return;
    }


    /*
     * Print Camera Information
     */

    camera_print_info();



    /*
     * Capture Test Frame
     */

    ESP_LOGI(TAG,"Capturing Frame...");


    camera_fb_t *frame;


    frame = camera_capture();



    if(frame == NULL)
    {
        ESP_LOGE(TAG,"Capture Failed");

        return;
    }



    /*
     * Print Frame Information
     */

    camera_print_frame_info(frame);



    /*
     * Release Frame
     */

    camera_release(frame);



    /*
     * Statistics
     */

    camera_print_statistics();



    ESP_LOGI(TAG,"Camera Test Finished");

}