#ifndef PROJECT_CONFIG_H
#define PROJECT_CONFIG_H


#include <stdint.h>

#include "esp_camera.h"

/*=========================================================
 *
 *                  Project Information
 *
 *========================================================*/

/* Project Version */

#define PROJECT_NAME               "Project-LCD-Camera-AI"

#define PROJECT_VERSION_MAJOR      (1U)
#define PROJECT_VERSION_MINOR      (0U)
#define PROJECT_VERSION_PATCH      (0U)

/*=========================================================
 *
 *              Camera GPIO Configuration
 *
 *========================================================*/

#define CAM_PIN_PWDN        (-1)

#define CAM_PIN_RESET       (-1)

#define CAM_PIN_XCLK        (15)

#define CAM_PIN_SIOD        (4)

#define CAM_PIN_SIOC        (5)

#define CAM_PIN_D7          (16)

#define CAM_PIN_D6          (17)

#define CAM_PIN_D5          (18)

#define CAM_PIN_D4          (12)

#define CAM_PIN_D3          (10)

#define CAM_PIN_D2          (8)

#define CAM_PIN_D1          (9)

#define CAM_PIN_D0          (11)

#define CAM_PIN_VSYNC       (6)

#define CAM_PIN_HREF        (7)

#define CAM_PIN_PCLK        (13)

/*=========================================================
 *
 *                  Camera Configuration
 *
 *========================================================*/

/* Camera Resolution */

#define CAMERA_FRAME_WIDTH         (240U)
#define CAMERA_FRAME_HEIGHT        (240U)

/* Camera Format */

#define CAMERA_PIXEL_FORMAT        PIXFORMAT_RGB565
#define CAMERA_FRAME_SIZE          FRAMESIZE_240X240

/* Camera Clock */

#define CAMERA_XCLK_FREQ_HZ        (20000000U)

/* Camera Buffers */

#define CAMERA_FB_COUNT            (1U)

#define CAMERA_FB_LOCATION         CAMERA_FB_IN_PSRAM

#define CAMERA_GRAB_MODE           CAMERA_GRAB_WHEN_EMPTY

/*=========================================================
 *
 *                  LCD Configuration
 *
 *========================================================*/

/* LCD Resolution */

#define LCD_WIDTH                  (240U)
#define LCD_HEIGHT                 (240U)

/* LCD Color */

#define LCD_PIXEL_SIZE             (sizeof(uint16_t))

/*=========================================================
 *
 *                  Memory Configuration
 *
 *========================================================*/

/* RGB565 */

#define BYTES_PER_PIXEL            (2U)

/* Full Frame Size */

#define FRAME_SIZE_BYTES \
    (CAMERA_FRAME_WIDTH * \
     CAMERA_FRAME_HEIGHT * \
     BYTES_PER_PIXEL)

/* Internal Frame Pool */

#define FRAME_POOL_SIZE            (2U)

/* AI */

#define AI_INPUT_BUFFER_SIZE       (28U * 28U)

/* JPEG */

#define JPEG_BUFFER_SIZE           (100U * 1024U)

/* SD */

#define SD_BUFFER_SIZE             (32U * 1024U)

/*=========================================================
 *
 *                  LVGL Configuration
 *
 *========================================================*/

/*
 * Number of display lines used
 * by LVGL Draw Buffer.
 */

#define LVGL_BUFFER_LINES          (40U)

/*
 * Refresh Period
 */

#define LVGL_TICK_PERIOD_MS        (5U)

/*=========================================================
 *
 *                  AI Configuration
 *
 *========================================================*/

/*
 * Digit Recognition Model
 */

#define AI_INPUT_WIDTH             (28U)

#define AI_INPUT_HEIGHT            (28U)

#define AI_INPUT_CHANNELS          (1U)

#define AI_CLASSES                 (10U)

/*=========================================================
 *
 *                  System Configuration
 *
 *========================================================*/

#define SYSTEM_LOG_ENABLE          (1U)

#define SYSTEM_USE_PSRAM           (1U)


#endif