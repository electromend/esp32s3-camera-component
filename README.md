# esp32s3-camera-component
Modular camera component for ESP32-S3 built on ESP-IDF, designed for use in FreeRTOS projects.

# ESP32-S3 Camera Component

Modular camera component for ESP32-S3 built on ESP-IDF, designed for use in FreeRTOS projects.

## Features

- Clean API for frame capture and release
- Modular design — easy to integrate into larger projects
- Built-in statistics (capture count, errors, pending frames)
- Compatible with FreeRTOS task structure
- Tested on ESP32-S3 with OV2640

## Hardware

- ESP32-S3 module
- OV2640 camera module

## Dependencies

- ESP-IDF v5.x
- esp32-camera component

## Usage

```c
// Initialize
camera_init();

// Capture frame
camera_fb_t *frame = camera_capture();

// Process frame...

// Release
camera_release(frame);
```

## Project Structure
