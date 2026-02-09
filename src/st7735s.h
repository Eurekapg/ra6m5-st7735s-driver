/**
 * @file    st7735s.h
 * @brief   ST7735S TFT LCD Driver Header for Renesas RA6M5
 * @version 2.0
 * @date    2026-02-08
 * @author  Eureka_pg
 *
 * @details
 * High-performance driver for 1.8" ST7735S TFT LCD Display (128x160)
 * Designed for Renesas RA6M5 microcontroller with DshanMCU RA6M5 V4.0 board
 *
 * Key Features:
 * - Dual SPI mode: Hardware SPI (10x faster) and Software SPI (GPIO bit-banging)
 * - Frame buffer support (40KB) for flicker-free smooth animations
 * - Flexible pin configuration via structure for different hardware designs
 * - Comprehensive graphics primitives: pixel, line, rectangle, circle
 * - Text rendering with built-in 5x7 ASCII font
 * - Image display: BMP (24-bit/16-bit), RAW RGB565, RLE compressed
 * - RGB565 color format with predefined color palette
 * - Memory efficient with configurable buffer mode
 *
 * Performance:
 * - Software SPI: ~400ms full screen refresh
 * - Hardware SPI: ~40ms full screen refresh (requires FSP SPI configuration)
 * - Frame buffer mode: Eliminates flicker, ideal for animations
 * - Direct mode: Lower RAM usage, instant response
 *
 * Hardware Requirements:
 * - Renesas RA6M5 MCU (512KB RAM, 2MB Flash)
 * - ST7735S-based 128x160 TFT LCD module
 * - 3.3V power supply
 *
 * @note    Default configuration uses Software SPI + Direct write mode
 * @note    Hardware SPI requires SPI peripheral configuration in FSP
 * @note    Frame buffer mode requires 40KB RAM (128 * 160 * 2 bytes)
 *
 * @license MIT License
 * @copyright (c) 2026 Eureka_pg
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#ifndef ST7735S_H
#define ST7735S_H

#include "hal_data.h"
#include <stdint.h>
#include <stdbool.h>

/* ============================= Configuration ============================= */

/* Uncomment this line after configuring SPI in FSP to enable hardware SPI support */
// #define ST7735_ENABLE_HARDWARE_SPI

#ifdef ST7735_ENABLE_HARDWARE_SPI
/* Include SPI API header when hardware SPI is enabled */
#include "r_spi_api.h"
#endif

/* LCD Screen Size */
#define ST7735_WIDTH    128
#define ST7735_HEIGHT   160

/* Frame Buffer Size (128 * 160 * 2 bytes = 40KB) */
#define ST7735_BUFFER_SIZE  (ST7735_WIDTH * ST7735_HEIGHT * 2)

/* ST7735S Commands */
#define ST7735_NOP      0x00
#define ST7735_SWRESET  0x01
#define ST7735_RDDID    0x04
#define ST7735_RDDST    0x09
#define ST7735_SLPIN    0x10
#define ST7735_SLPOUT   0x11
#define ST7735_PTLON    0x12
#define ST7735_NORON    0x13
#define ST7735_INVOFF   0x20
#define ST7735_INVON    0x21
#define ST7735_DISPOFF  0x28
#define ST7735_DISPON   0x29
#define ST7735_CASET    0x2A
#define ST7735_RASET    0x2B
#define ST7735_RAMWR    0x2C
#define ST7735_RAMRD    0x2E
#define ST7735_PTLAR    0x30
#define ST7735_COLMOD   0x3A
#define ST7735_MADCTL   0x36
#define ST7735_FRMCTR1  0xB1
#define ST7735_FRMCTR2  0xB2
#define ST7735_FRMCTR3  0xB3
#define ST7735_INVCTR   0xB4
#define ST7735_DISSET5  0xB6
#define ST7735_PWCTR1   0xC0
#define ST7735_PWCTR2   0xC1
#define ST7735_PWCTR3   0xC2
#define ST7735_PWCTR4   0xC3
#define ST7735_PWCTR5   0xC4
#define ST7735_VMCTR1   0xC5
#define ST7735_GMCTRP1  0xE0
#define ST7735_GMCTRN1  0xE1

/* Color Definitions (RGB565) */
#define COLOR_BLACK     0x0000
#define COLOR_WHITE     0xFFFF
#define COLOR_RED       0xF800
#define COLOR_GREEN     0x07E0
#define COLOR_BLUE      0x001F
#define COLOR_YELLOW    0xFFE0
#define COLOR_CYAN      0x07FF
#define COLOR_MAGENTA   0xF81F
#define COLOR_GRAY      0x8410
#define COLOR_ORANGE    0xFD20

/* ============================= Configuration Structures ============================= */

/**
 * @brief SPI Mode Selection
 */
typedef enum {
    ST7735_SPI_SOFTWARE = 0,    // GPIO bit-banging SPI (slower, no additional config needed)
    ST7735_SPI_HARDWARE = 1     // Hardware SPI module (faster, requires FSP SPI configuration)
} ST7735_SPI_Mode_t;

/**
 * @brief Display Buffer Mode
 */
typedef enum {
    ST7735_BUFFER_DISABLED = 0, // Direct write to LCD (faster response, may flicker)
    ST7735_BUFFER_ENABLED = 1   // Frame buffer mode (40KB RAM, flicker-free, smooth animation)
} ST7735_Buffer_Mode_t;

/**
 * @brief Pin Configuration Structure
 * Allows flexible pin assignment for different hardware designs
 */
typedef struct {
    bsp_io_port_pin_t cs_pin;       // Chip Select (CS)
    bsp_io_port_pin_t dc_pin;       // Data/Command (DC)
    bsp_io_port_pin_t rst_pin;      // Reset (RST)
    bsp_io_port_pin_t bl_pin;       // Backlight (BL)
    bsp_io_port_pin_t sck_pin;      // SPI Clock (only for software SPI)
    bsp_io_port_pin_t mosi_pin;     // SPI MOSI (only for software SPI)
} ST7735_PinConfig_t;

/**
 * @brief Driver Configuration Structure
 */
typedef struct {
    ST7735_PinConfig_t pins;        // Pin assignments
    ST7735_SPI_Mode_t spi_mode;     // SPI mode selection
    ST7735_Buffer_Mode_t buffer_mode; // Frame buffer enable/disable
    void *p_spi;                    // Hardware SPI instance (NULL for software SPI)
} ST7735_Config_t;

/**
 * @brief Image Format Types
 */
typedef enum {
    ST7735_IMG_BMP_24BIT = 0,       // 24-bit BMP (RGB888, needs conversion)
    ST7735_IMG_BMP_16BIT = 1,       // 16-bit BMP (RGB565, direct display)
    ST7735_IMG_RAW_RGB565 = 2,      // Raw RGB565 data array
    ST7735_IMG_RLE_COMPRESSED = 3   // RLE compressed RGB565 data
} ST7735_ImageFormat_t;

/**
 * @brief Image Information Structure
 */
typedef struct {
    const uint8_t *data;            // Pointer to image data
    uint16_t width;                 // Image width in pixels
    uint16_t height;                // Image height in pixels
    ST7735_ImageFormat_t format;    // Image format
} ST7735_Image_t;

/* Default Pin Configuration for DshanMCU RA6M5 V4.0 */
#define ST7735_DEFAULT_PIN_CONFIG() {           \
    .cs_pin   = BSP_IO_PORT_07_PIN_01,  /* P701 */ \
    .dc_pin   = BSP_IO_PORT_07_PIN_00,  /* P700 */ \
    .rst_pin  = BSP_IO_PORT_04_PIN_06,  /* P406 */ \
    .bl_pin   = BSP_IO_PORT_05_PIN_12,  /* P512 */ \
    .sck_pin  = BSP_IO_PORT_05_PIN_11,  /* P511 */ \
    .mosi_pin = BSP_IO_PORT_00_PIN_02   /* P002 */ \
}

/* ============================= Backward Compatibility ============================= */
/* Legacy pin definitions - use ST7735_PinConfig_t for new designs */
#define ST7735_CS_PIN   BSP_IO_PORT_07_PIN_01   // P701 - SPI CS (P3-37左)
#define ST7735_DC_PIN   BSP_IO_PORT_07_PIN_00   // P700 - Data/Command (P3-37右)
#define ST7735_RST_PIN  BSP_IO_PORT_04_PIN_06   // P406 - Reset (P3-39左)
#define ST7735_BL_PIN   BSP_IO_PORT_05_PIN_12   // P512 - Backlight (P3-39右)

/* ============================= Backward Compatibility ============================= */
/* Legacy pin definitions - use ST7735_PinConfig_t for new designs */
#define ST7735_CS_PIN   BSP_IO_PORT_07_PIN_01   // P701 - SPI CS (P3-37左)
#define ST7735_DC_PIN   BSP_IO_PORT_07_PIN_00   // P700 - Data/Command (P3-37右)
#define ST7735_RST_PIN  BSP_IO_PORT_04_PIN_06   // P406 - Reset (P3-39左)
#define ST7735_BL_PIN   BSP_IO_PORT_05_PIN_12   // P512 - Backlight (P3-39右)

/* SPI Pins (Software SPI) */
#define ST7735_SCK_PIN  BSP_IO_PORT_05_PIN_11   // P511 - SPI SCK (P3-41左)
#define ST7735_MOSI_PIN BSP_IO_PORT_00_PIN_02   // P002 - SPI MOSI (P3-41右)

/* ============================= Core API Functions ============================= */

/**
 * @brief Initialize ST7735S with configuration
 * @param config Pointer to configuration structure (NULL for default config)
 */
void ST7735_InitEx(const ST7735_Config_t *config);

/**
 * @brief Initialize ST7735S with default settings (backward compatibility)
 */
void ST7735_Init(void);

/**
 * @brief Reset the display
 */
void ST7735_Reset(void);

/**
 * @brief Control backlight
 * @param state true to turn on, false to turn off
 */
void ST7735_SetBacklight(bool state);

/* ============================= Low-Level Command Functions ============================= */

void ST7735_WriteCommand(uint8_t cmd);
void ST7735_WriteData(uint8_t data);
void ST7735_WriteData16(uint16_t data);
void ST7735_SetWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1);

/* ============================= Frame Buffer Functions ============================= */

/**
 * @brief Update LCD from frame buffer (only in buffer mode)
 */
void ST7735_UpdateDisplay(void);

/**
 * @brief Clear frame buffer without updating display
 * @param color Fill color
 */
void ST7735_ClearBuffer(uint16_t color);

/**
 * @brief Get direct access to frame buffer
 * @return Pointer to buffer, or NULL if buffer mode disabled
 */
uint16_t* ST7735_GetFrameBuffer(void);

/* ============================= Drawing Functions ============================= */

/**
 * @brief Fill entire screen with color
 * @param color RGB565 color value
 */
void ST7735_FillScreen(uint16_t color);

/**
 * @brief Draw a single pixel
 */
void ST7735_DrawPixel(uint8_t x, uint8_t y, uint16_t color);

/**
 * @brief Fill rectangle
 */
void ST7735_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color);

/**
 * @brief Draw line
 */
void ST7735_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color);

/**
 * @brief Draw rectangle outline
 */
void ST7735_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color);

/**
 * @brief Draw circle
 */
void ST7735_DrawCircle(uint8_t x0, uint8_t y0, uint8_t r, uint16_t color);

/* ============================= Text Functions ============================= */

/**
 * @brief Draw character
 */
void ST7735_DrawChar(uint8_t x, uint8_t y, char ch, uint16_t color, uint16_t bg, uint8_t size);

/**
 * @brief Draw string
 */
void ST7735_DrawString(uint8_t x, uint8_t y, const char *str, uint16_t color, uint16_t bg, uint8_t size);

/* ============================= Image Display Functions ============================= */

/**
 * @brief Display image at specified position
 * @param x X coordinate
 * @param y Y coordinate
 * @param img Pointer to image structure
 * @return true if success, false if error
 */
bool ST7735_DrawImage(uint8_t x, uint8_t y, const ST7735_Image_t *img);

/**
 * @brief Display BMP image (24-bit or 16-bit)
 * @param x X coordinate
 * @param y Y coordinate
 * @param bmp_data Pointer to BMP file data
 * @return true if success, false if error
 */
bool ST7735_DrawBMP(uint8_t x, uint8_t y, const uint8_t *bmp_data);

/**
 * @brief Display RAW RGB565 image data
 * @param x X coordinate
 * @param y Y coordinate
 * @param data RGB565 pixel array
 * @param width Image width
 * @param height Image height
 */
void ST7735_DrawRawImage(uint8_t x, uint8_t y, const uint16_t *data, uint16_t width, uint16_t height);

/* ============================= Utility Functions ============================= */

/**
 * @brief Convert RGB888 to RGB565
 */
static inline uint16_t ST7735_RGB888ToRGB565(uint8_t r, uint8_t g, uint8_t b)
{
    return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

/**
 * @brief Get current configuration
 */
const ST7735_Config_t* ST7735_GetConfig(void);

#endif /* ST7735S_H */
