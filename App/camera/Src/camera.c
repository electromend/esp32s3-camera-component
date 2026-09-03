/*=========================================================
 *                      Camera Driver
 *========================================================*/

#include "camera.h"

#include <string.h>

#include "esp_log.h"
#include "project_config.h"

/*=========================================================
 *                     Private Define
 *========================================================*/

static const char *TAG = "CAMERA";

/*=========================================================
 *                     Private Types
 *========================================================*/

/**
 * @brief Camera runtime statistics.
 */
typedef struct
{
    uint32_t frame_counter;
    uint32_t capture_ok;
    uint32_t capture_error;
    uint32_t release_counter;
} camera_statistics_t;

/**
 * @brief Internal camera driver context.
 *        No other module should access this directly.
 */
typedef struct
{
    bool                 initialized;
    camera_info_t        info;
    camera_fb_t         *last_frame;
    camera_statistics_t  statistics;
} camera_context_t;

/*=========================================================
 *                   Private Variables
 *========================================================*/

/** @brief Internal driver state. */
static camera_context_t g_camera;

/*=========================================================
 *                Private Function Prototypes
 *========================================================*/

/** @brief Build camera_config_t from project config. */
static void camera_build_config(camera_config_t *config);

/** @brief Update camera info after driver init. */
static void camera_update_info(void);

/*=========================================================
 *                   Private Functions
 *========================================================*/

/**
 * @brief  Update camera info from driver after initialization.
 *         Reads sensor data and stores it in g_camera.info.
 */
static void camera_update_info(void)
{
    sensor_t *sensor = esp_camera_sensor_get();

    if (sensor == NULL)
    {
        ESP_LOGW(TAG, "Camera Sensor Not Found");
        return;
    }

    g_camera.info.width        = CAMERA_FRAME_WIDTH;
    g_camera.info.height       = CAMERA_FRAME_HEIGHT;
    g_camera.info.pixel_format = CAMERA_PIXEL_FORMAT;
    g_camera.info.frame_size   = CAMERA_FRAME_SIZE;
    g_camera.info.fb_count     = CAMERA_FB_COUNT;

    ESP_LOGI(TAG, "Camera Information Updated");
}
/*=========================================================
 *              camera_build_config()
 *==========================================================
 */
/**
 * @brief  Build and populate camera_config_t from project settings.
 * @param  config  Pointer to camera_config_t to fill.
 */
static void camera_build_config(camera_config_t *config)
{
    memset(config, 0, sizeof(camera_config_t));

    /*--- Camera Pins ---*/
    config->pin_pwdn     = CAM_PIN_PWDN;
    config->pin_reset    = CAM_PIN_RESET;
    config->pin_xclk     = CAM_PIN_XCLK;
    config->pin_sccb_sda = CAM_PIN_SIOD;
    config->pin_sccb_scl = CAM_PIN_SIOC;
    config->pin_d7       = CAM_PIN_D7;
    config->pin_d6       = CAM_PIN_D6;
    config->pin_d5       = CAM_PIN_D5;
    config->pin_d4       = CAM_PIN_D4;
    config->pin_d3       = CAM_PIN_D3;
    config->pin_d2       = CAM_PIN_D2;
    config->pin_d1       = CAM_PIN_D1;
    config->pin_d0       = CAM_PIN_D0;
    config->pin_vsync    = CAM_PIN_VSYNC;
    config->pin_href     = CAM_PIN_HREF;
    config->pin_pclk     = CAM_PIN_PCLK;

    /*--- Clock ---*/
    config->xclk_freq_hz = CAMERA_XCLK_FREQ_HZ;
    config->ledc_timer   = LEDC_TIMER_0;
    config->ledc_channel = LEDC_CHANNEL_0;

    /*--- Image Format ---*/
    config->pixel_format = CAMERA_PIXEL_FORMAT;
    config->frame_size   = CAMERA_FRAME_SIZE;

    /*--- Frame Buffer ---*/
    config->fb_count    = CAMERA_FB_COUNT;
    config->fb_location = CAMERA_FB_LOCATION;
    config->grab_mode   = CAMERA_GRAB_MODE;
}

/*=========================================================
 *                    Public Functions
 *========================================================*/

/**
 * @brief  Initialize camera driver.
 * @return ESP_OK on success, error code otherwise.
 */
esp_err_t camera_init(void)
{
    esp_err_t err;

    camera_config_t config;

    if (g_camera.initialized)
    {
        ESP_LOGW(TAG, "Camera Already Initialized");

        return ESP_OK;
    }

    ESP_LOGI(TAG, "Initializing Camera...");

    camera_build_config(&config);

    err = esp_camera_init(&config);

    if (err != ESP_OK)
    {
        ESP_LOGE(TAG,
                 "Camera Init Failed : %s",
                 esp_err_to_name(err));

        return err;
    }

    memset(&g_camera, 0, sizeof(g_camera));

    g_camera.initialized = true;

    camera_update_info();

    ESP_LOGI(TAG, "Camera Ready");

    return ESP_OK;
}

/**
 * @brief  Deinitialize camera driver and free resources.
 * @return ESP_OK always.
 */
esp_err_t camera_deinit(void)
{
    if (!g_camera.initialized)
    {
        return ESP_OK;
    }

    esp_camera_deinit();
    memset(&g_camera, 0, sizeof(g_camera));

    ESP_LOGI(TAG, "Camera Stopped");

    return ESP_OK;
}


/**
 * @brief  Capture one frame from camera.
 * @return Pointer to camera_fb_t, or NULL on failure.
 */
camera_fb_t *camera_capture(void)
{
    camera_fb_t *frame;

    /* Check camera ready */
    if (!g_camera.initialized)
    {
        ESP_LOGE(TAG, "Camera Not Initialized");
        g_camera.statistics.capture_error++;
        return NULL;
    }

    /* Get frame */
    frame = esp_camera_fb_get();

    if (frame == NULL)
    {
        ESP_LOGE(TAG, "Frame Capture Failed");
        g_camera.statistics.capture_error++;
        return NULL;
    }

    /* Update statistics */
    g_camera.statistics.frame_counter++;
    g_camera.statistics.capture_ok++;

    /* Store last frame */
    g_camera.last_frame = frame;

    return frame;
}

/**
 * @brief  Return frame buffer to driver.
 *         Must be called after frame processing is complete.
 * @param  frame  Pointer to frame buffer.
 */
void camera_release(camera_fb_t *frame)
{
    if (frame == NULL)
    {
        return;
    }

    esp_camera_fb_return(frame);

    g_camera.statistics.release_counter++;

    if (g_camera.last_frame == frame)
    {
        g_camera.last_frame = NULL;
    }
}

/**
 * @brief  Check if camera is initialized and ready.
 * @return true if ready, false otherwise.
 */
bool camera_is_ready(void)
{
    return g_camera.initialized;
}

/**
 * @brief  Get camera info struct.
 * @return Pointer to read-only camera_info_t.
 */
const camera_info_t *camera_get_info(void)
{
    return &g_camera.info;
}

/**
 * @brief  Print camera configuration to console.
 */
void camera_print_info(void)
{
    ESP_LOGI(TAG, "========== Camera ==========");
    ESP_LOGI(TAG, "Width       : %u", g_camera.info.width);
    ESP_LOGI(TAG, "Height      : %u", g_camera.info.height);
    ESP_LOGI(TAG, "PixelFormat : %d", g_camera.info.pixel_format);
    ESP_LOGI(TAG, "Frame Size  : %d", g_camera.info.frame_size);
    ESP_LOGI(TAG, "Ready       : %s",
             g_camera.initialized ? "YES" : "NO");
}

/**
 * @brief  Print frame metadata to console.
 *         Does not free any memory.
 * @param  frame  Pointer to frame buffer.
 */
void camera_print_frame_info(camera_fb_t *frame)
{
    if (frame == NULL)
    {
        ESP_LOGW(TAG, "Frame = NULL");
        return;
    }

    ESP_LOGI(TAG, "========== Frame ==========");
    ESP_LOGI(TAG, "Address : %p",  frame->buf);
    ESP_LOGI(TAG, "Width   : %u",  frame->width);
    ESP_LOGI(TAG, "Height  : %u",  frame->height);
    ESP_LOGI(TAG, "Length  : %u",  frame->len);
    ESP_LOGI(TAG, "Format  : %d",  frame->format);
    ESP_LOGI(TAG, "Time    : %llu us",
             (unsigned long long)frame->timestamp.tv_sec * 1000000ULL +
             frame->timestamp.tv_usec);
}

/**
 * @brief  Print camera runtime statistics.
 */
void camera_print_statistics(void)
{
    ESP_LOGI(TAG, "======= Camera Statistics =======");
    ESP_LOGI(TAG, "Frame Counter : %lu",
             (unsigned long)g_camera.statistics.frame_counter);
    ESP_LOGI(TAG, "Capture OK    : %lu",
             (unsigned long)g_camera.statistics.capture_ok);
    ESP_LOGI(TAG, "Capture Error : %lu",
             (unsigned long)g_camera.statistics.capture_error);
    ESP_LOGI(TAG, "Released      : %lu",
             (unsigned long)g_camera.statistics.release_counter);

    if (g_camera.statistics.capture_ok >
        g_camera.statistics.release_counter)
    {
        ESP_LOGI(TAG, "Pending Frame : %lu",
                 (unsigned long)(g_camera.statistics.capture_ok -
                                 g_camera.statistics.release_counter));
    }
}
