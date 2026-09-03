#ifndef CAMERA_H
#define CAMERA_H

#ifdef __cplusplus
extern "C"
{
#endif

/*=========================================================
 *                      Include Files
 *========================================================*/

#include <stdbool.h>
#include <stdint.h>

#include "esp_camera.h"
#include "esp_err.h"

#include "project_config.h"

/*=========================================================
 *                    Camera Information
 *========================================================*/

/**
 * @brief Camera static configuration info.
 *        Read-only. Shared across modules via camera_get_info().
 */
typedef struct
{
    uint16_t    width;        /**< Image width in pixels */
    uint16_t    height;       /**< Image height in pixels */
    pixformat_t pixel_format; /**< Pixel format (e.g. JPEG, RGB565) */
    framesize_t frame_size;   /**< Frame size enum */
    uint8_t     fb_count;     /**< Number of driver frame buffers */
} camera_info_t;

/*=========================================================
 *                       Public API
 *========================================================*/

/**
 * @brief  Initialize camera driver.
 * @return ESP_OK on success, ESP_FAIL otherwise.
 */
esp_err_t camera_init(void);

/**
 * @brief  Deinitialize camera driver and free resources.
 * @return ESP_OK on success, ESP_FAIL otherwise.
 */
esp_err_t camera_deinit(void);

/**
 * @brief  Capture one frame.
 * @return Pointer to camera_fb_t, or NULL on failure.
 */
camera_fb_t *camera_capture(void);

/**
 * @brief  Return frame buffer to driver.
 *         Must be called after frame processing is complete.
 * @param  frame  Pointer to frame buffer.
 */
void camera_release(camera_fb_t *frame);

/**
 * @brief  Check if camera is initialized and ready.
 * @return true if ready, false otherwise.
 */
bool camera_is_ready(void);

/**
 * @brief  Validate frame buffer contents.
 * @param  frame  Pointer to frame buffer.
 * @return true if valid, false otherwise.
 */
bool camera_frame_valid(const camera_fb_t *frame);

/**
 * @brief  Print camera configuration to console.
 */
void camera_print_info(void);

/**
 * @brief  Capture one frame and print its info.
 *         Used for initial hardware verification.
 * @return ESP_OK on success, ESP_FAIL otherwise.
 */
esp_err_t camera_capture_test(void);

/**
 * @brief  Print frame metadata to console.
 *         Does not free any memory.
 * @param  frame  Pointer to frame buffer.
 */
void camera_print_frame_info(camera_fb_t *frame);

/**
 * @brief  Print camera runtime statistics.
 */
void camera_print_statistics(void);

/**
 * @brief  Get camera info struct.
 * @return Pointer to read-only camera_info_t.
 */
const camera_info_t *camera_get_info(void);

#ifdef __cplusplus
}
#endif

#endif /* CAMERA_H */