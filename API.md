# ST7735S Driver API Reference

Complete API reference for ST7735S TFT LCD driver on Renesas RA6M5.

## Table of Contents

- [Configuration Structures](#configuration-structures)
- [Initialization Functions](#initialization-functions)
- [Display Control Functions](#display-control-functions)
- [Frame Buffer Functions](#frame-buffer-functions)
- [Drawing Functions](#drawing-functions)
- [Text Functions](#text-functions)
- [Image Functions](#image-functions)
- [Utility Functions](#utility-functions)
- [Color Definitions](#color-definitions)

---

## Configuration Structures

### ST7735_SPI_Mode_t

SPI communication mode selection.

```c
typedef enum {
    ST7735_SPI_SOFTWARE = 0,    // GPIO bit-banging (slower, no config needed)
    ST7735_SPI_HARDWARE = 1     // Hardware SPI (faster, requires FSP setup)
} ST7735_SPI_Mode_t;
```

### ST7735_Buffer_Mode_t

Frame buffer enable/disable.

```c
typedef enum {
    ST7735_BUFFER_DISABLED = 0, // Direct write (0 RAM, instant, may flicker)
    ST7735_BUFFER_ENABLED = 1   // Frame buffer (40KB RAM, smooth, no flicker)
} ST7735_Buffer_Mode_t;
```

### ST7735_PinConfig_t

Pin assignment configuration structure.

```c
typedef struct {
    bsp_io_port_pin_t cs_pin;       // Chip Select
    bsp_io_port_pin_t dc_pin;       // Data/Command
    bsp_io_port_pin_t rst_pin;      // Reset
    bsp_io_port_pin_t bl_pin;       // Backlight
    bsp_io_port_pin_t sck_pin;      // SPI Clock (software SPI only)
    bsp_io_port_pin_t mosi_pin;     // SPI MOSI (software SPI only)
} ST7735_PinConfig_t;
```

**Default Configuration Macro:**
```c
#define ST7735_DEFAULT_PIN_CONFIG() {           \
    .cs_pin   = BSP_IO_PORT_07_PIN_01,  /* P701 */ \
    .dc_pin   = BSP_IO_PORT_07_PIN_00,  /* P700 */ \
    .rst_pin  = BSP_IO_PORT_04_PIN_06,  /* P406 */ \
    .bl_pin   = BSP_IO_PORT_05_PIN_12,  /* P512 */ \
    .sck_pin  = BSP_IO_PORT_05_PIN_11,  /* P511 */ \
    .mosi_pin = BSP_IO_PORT_00_PIN_02   /* P002 */ \
}
```

### ST7735_Config_t

Complete driver configuration.

```c
typedef struct {
    ST7735_PinConfig_t pins;        // Pin assignments
    ST7735_SPI_Mode_t spi_mode;     // SPI mode
    ST7735_Buffer_Mode_t buffer_mode; // Buffer mode
    void *p_spi;                    // Hardware SPI instance (NULL for software)
} ST7735_Config_t;
```

### ST7735_ImageFormat_t

Supported image formats.

```c
typedef enum {
    ST7735_IMG_BMP_24BIT = 0,       // 24-bit BMP (RGB888)
    ST7735_IMG_BMP_16BIT = 1,       // 16-bit BMP (RGB565)
    ST7735_IMG_RAW_RGB565 = 2,      // Raw RGB565 pixel array
    ST7735_IMG_RLE_COMPRESSED = 3   // RLE compressed RGB565
} ST7735_ImageFormat_t;
```

### ST7735_Image_t

Image information structure.

```c
typedef struct {
    const uint8_t *data;            // Pointer to image data
    uint16_t width;                 // Width in pixels
    uint16_t height;                // Height in pixels
    ST7735_ImageFormat_t format;    // Image format
} ST7735_Image_t;
```

---

## Initialization Functions

### ST7735_Init

```c
void ST7735_Init(void);
```

**Description:**
Initialize ST7735S with default configuration (backward compatible with v1.0).

**Default Settings:**
- Software SPI mode
- Direct write (no buffer)
- Default pin configuration (DshanMCU RA6M5 V4.0)

**Example:**
```c
ST7735_Init();
ST7735_SetBacklight(true);
ST7735_FillScreen(COLOR_BLACK);
```

**Note:** For new projects, consider using `ST7735_InitEx()` for more flexibility.

---

### ST7735_InitEx

```c
void ST7735_InitEx(const ST7735_Config_t *config);
```

**Description:**
Initialize ST7735S with custom configuration.

**Parameters:**
- `config` - Pointer to configuration structure

**Example 1: Frame Buffer Mode (Recommended)**
```c
ST7735_Config_t config = {
    .pins = ST7735_DEFAULT_PIN_CONFIG(),
    .spi_mode = ST7735_SPI_SOFTWARE,
    .buffer_mode = ST7735_BUFFER_ENABLED,
    .p_spi = NULL
};
ST7735_InitEx(&config);
ST7735_SetBacklight(true);
```

**Example 2: Hardware SPI + Frame Buffer**
```c
extern spi_instance_t g_spi0;  // Configure in FSP

ST7735_Config_t config = {
    .pins = ST7735_DEFAULT_PIN_CONFIG(),
    .spi_mode = ST7735_SPI_HARDWARE,
    .buffer_mode = ST7735_BUFFER_ENABLED,
    .p_spi = &g_spi0
};
ST7735_InitEx(&config);
```

**Example 3: Custom Pins**
```c
ST7735_PinConfig_t my_pins = {
    .cs_pin   = BSP_IO_PORT_01_PIN_05,
    .dc_pin   = BSP_IO_PORT_01_PIN_04,
    .rst_pin  = BSP_IO_PORT_01_PIN_03,
    .bl_pin   = BSP_IO_PORT_01_PIN_02,
    .sck_pin  = BSP_IO_PORT_01_PIN_01,
    .mosi_pin = BSP_IO_PORT_01_PIN_00
};

ST7735_Config_t config = {
    .pins = my_pins,
    .spi_mode = ST7735_SPI_SOFTWARE,
    .buffer_mode = ST7735_BUFFER_ENABLED,
    .p_spi = NULL
};
ST7735_InitEx(&config);
```

**Note:** Requires ~120ms for initialization sequence.

---

### ST7735_GetConfig

```c
const ST7735_Config_t* ST7735_GetConfig(void);
```

**Description:**
Get current driver configuration.

**Returns:**
Pointer to current configuration (read-only)

**Example:**
```c
const ST7735_Config_t *cfg = ST7735_GetConfig();
if (cfg->buffer_mode == ST7735_BUFFER_ENABLED) {
    // Frame buffer is enabled
}
```

---

## Display Control Functions

### ST7735_SetBacklight

```c
void ST7735_SetBacklight(bool state);
```

**Description:**
Control LCD backlight on/off.

**Parameters:**
- `state` - `true` to turn on, `false` to turn off

**Example:**
```c
ST7735_SetBacklight(true);   // Turn on backlight
R_BSP_SoftwareDelay(5000, BSP_DELAY_UNITS_MILLISECONDS);
ST7735_SetBacklight(false);  // Turn off backlight
```

---

### ST7735_Reset

```c
void ST7735_Reset(void);
```

**Description:**
Hardware reset the display controller.

**Note:** Automatically called by `ST7735_Init()` and `ST7735_InitEx()`.

---

### ST7735_SetWindow

```c
void ST7735_SetWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1);
```

**Description:**
Set display window for pixel writing (low-level function).

**Parameters:**
- `x0` - Start X coordinate (0-127)
- `y0` - Start Y coordinate (0-159)
- `x1` - End X coordinate (0-127)
- `y1` - End Y coordinate (0-159)

**Note:** Typically used internally. For custom bulk data writing.

---

## Frame Buffer Functions

### ST7735_ClearBuffer

```c
void ST7735_ClearBuffer(uint16_t color);
```

**Description:**
Clear frame buffer with specified color without updating display.

**Parameters:**
- `color` - RGB565 color value

**Example:**
```c
ST7735_ClearBuffer(COLOR_BLACK);
ST7735_DrawString(10, 10, "Hello", COLOR_WHITE, COLOR_BLACK, 2);
ST7735_UpdateDisplay();  // Now display is updated
```

**Note:**
- Only works in buffer mode
- Call `ST7735_UpdateDisplay()` to show changes
- Faster than `ST7735_FillScreen()` in buffer mode

---

### ST7735_UpdateDisplay

```c
void ST7735_UpdateDisplay(void);
```

**Description:**
Transfer frame buffer contents to LCD (refresh display).

**Example:**
```c
// Draw multiple elements in buffer
ST7735_ClearBuffer(COLOR_BLACK);
ST7735_DrawCircle(64, 80, 20, COLOR_RED);
ST7735_DrawString(30, 10, "Frame Buffer", COLOR_CYAN, COLOR_BLACK, 1);
ST7735_FillRect(10, 120, 100, 20, COLOR_GREEN);

// Single refresh - no flicker!
ST7735_UpdateDisplay();
```

**Performance:**
- Software SPI: ~400ms
- Hardware SPI: ~40ms

**Note:**
- Only works in buffer mode
- Call this after drawing operations to refresh screen
- Don't call too frequently (limits animation FPS)

---

### ST7735_GetFrameBuffer

```c
uint16_t* ST7735_GetFrameBuffer(void);
```

**Description:**
Get direct access to frame buffer for advanced manipulation.

**Returns:**
Pointer to 40KB frame buffer (128x160 uint16_t array), or NULL if buffer disabled

**Example:**
```c
uint16_t *fb = ST7735_GetFrameBuffer();
if (fb != NULL) {
    // Direct pixel manipulation
    fb[80 * 128 + 64] = COLOR_RED;  // Center pixel
    ST7735_UpdateDisplay();
}
```

**Buffer Layout:**
```c
// Pixel at (x, y):
fb[y * ST7735_WIDTH + x] = color;
```

---

## Drawing Functions

### ST7735_FillScreen

```c
void ST7735_FillScreen(uint16_t color);
```

**Description:**
Fill entire screen with color.

**Parameters:**
- `color` - RGB565 color value

**Example:**
```c
ST7735_FillScreen(COLOR_BLACK);  // Clear screen
ST7735_FillScreen(COLOR_WHITE);  // White screen
ST7735_FillScreen(COLOR_BLUE);   // Blue background
```

**Behavior:**
- **Buffer mode**: Clears buffer and calls `UpdateDisplay()`
- **Direct mode**: Writes directly to LCD

---

### ST7735_DrawPixel

```c
void ST7735_DrawPixel(uint8_t x, uint8_t y, uint16_t color);
```

**Description:**
Draw single pixel at specified position.

**Parameters:**
- `x` - X coordinate (0-127)
- `y` - Y coordinate (0-159)
- `color` - RGB565 color value

**Example:**
```c
// Draw white dots
for (int i = 0; i < 128; i++) {
    ST7735_DrawPixel(i, 80, COLOR_WHITE);
}
```

---

### ST7735_DrawLine

```c
void ST7735_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color);
```

**Description:**
Draw line between two points using Bresenham's algorithm.

**Parameters:**
- `x0, y0` - Start point coordinates
- `x1, y1` - End point coordinates
- `color` - RGB565 color value

**Example:**
```c
// Draw cross
ST7735_DrawLine(0, 0, 127, 159, COLOR_RED);     // Diagonal
ST7735_DrawLine(127, 0, 0, 159, COLOR_RED);     // Diagonal
ST7735_DrawLine(0, 80, 127, 80, COLOR_GREEN);   // Horizontal
ST7735_DrawLine(64, 0, 64, 159, COLOR_BLUE);    // Vertical
```

---

### ST7735_DrawRect

```c
void ST7735_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color);
```

**Description:**
Draw rectangle outline.

**Parameters:**
- `x, y` - Top-left corner coordinates
- `w` - Width in pixels
- `h` - Height in pixels
- `color` - RGB565 color value

**Example:**
```c
ST7735_DrawRect(10, 10, 50, 30, COLOR_YELLOW);  // Yellow box
```

---

### ST7735_FillRect

```c
void ST7735_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color);
```

**Description:**
Draw filled rectangle.

**Parameters:**
- `x, y` - Top-left corner coordinates
- `w` - Width in pixels
- `h` - Height in pixels
- `color` - RGB565 color value

**Example:**
```c
// Draw progress bar
ST7735_FillRect(10, 140, 100, 10, COLOR_GREEN);  // Filled bar
ST7735_DrawRect(10, 140, 100, 10, COLOR_WHITE);  // Border
```

---

### ST7735_DrawCircle

```c
void ST7735_DrawCircle(uint8_t x0, uint8_t y0, uint8_t r, uint16_t color);
```

**Description:**
Draw circle outline using midpoint circle algorithm.

**Parameters:**
- `x0, y0` - Center coordinates
- `r` - Radius in pixels
- `color` - RGB565 color value

**Example:**
```c
// Concentric circles
ST7735_DrawCircle(64, 80, 10, COLOR_RED);
ST7735_DrawCircle(64, 80, 20, COLOR_GREEN);
ST7735_DrawCircle(64, 80, 30, COLOR_BLUE);
```

---

## Text Functions

### ST7735_DrawChar

```c
void ST7735_DrawChar(uint8_t x, uint8_t y, char ch,
                     uint16_t color, uint16_t bg, uint8_t size);
```

**Description:**
Draw single ASCII character.

**Parameters:**
- `x, y` - Top-left corner coordinates
- `ch` - ASCII character (0x20-0x7E)
- `color` - Foreground color (RGB565)
- `bg` - Background color (RGB565)
- `size` - Font scale factor (1, 2, 3...)

**Font Specifications:**
- Base size: 5x7 pixels
- Size 1: 5x7 pixels (6x8 with spacing)
- Size 2: 10x14 pixels (12x16 with spacing)
- Size 3: 15x21 pixels (18x24 with spacing)

**Example:**
```c
ST7735_DrawChar(10, 10, 'A', COLOR_WHITE, COLOR_BLACK, 1);  // Small
ST7735_DrawChar(20, 10, 'B', COLOR_RED, COLOR_BLACK, 2);    // Medium
ST7735_DrawChar(40, 10, 'C', COLOR_GREEN, COLOR_BLACK, 3);  // Large
```

---

### ST7735_DrawString

```c
void ST7735_DrawString(uint8_t x, uint8_t y, const char *str,
                       uint16_t color, uint16_t bg, uint8_t size);
```

**Description:**
Draw text string.

**Parameters:**
- `x, y` - Top-left starting position
- `str` - Null-terminated ASCII string
- `color` - Foreground color (RGB565)
- `bg` - Background color (RGB565)
- `size` - Font scale factor (1, 2, 3...)

**Special Characters:**
- `\n` - Newline (moves to next line)

**Example:**
```c
ST7735_DrawString(10, 10, "Hello World", COLOR_WHITE, COLOR_BLACK, 1);
ST7735_DrawString(10, 30, "Line 1\nLine 2", COLOR_CYAN, COLOR_BLACK, 1);
ST7735_DrawString(10, 60, "BIG TEXT", COLOR_RED, COLOR_BLACK, 2);
```

**Character Width:**
- Size 1: 6 pixels per character (5+1 spacing)
- Size 2: 12 pixels per character
- Size 3: 18 pixels per character

---

## Image Functions

### ST7735_DrawBMP

```c
bool ST7735_DrawBMP(uint8_t x, uint8_t y, const uint8_t *bmp_data);
```

**Description:**
Display BMP image from file data.

**Parameters:**
- `x, y` - Top-left position
- `bmp_data` - Pointer to complete BMP file data (with header)

**Returns:**
`true` if successful, `false` if error

**Supported Formats:**
- 24-bit BMP (RGB888) - Auto-converts to RGB565
- 16-bit BMP (RGB565) - Direct display

**Example:**
```c
#include "logo.h"  // Contains: const uint8_t logo_bmp[] = {...};

ST7735_DrawBMP(32, 48, logo_bmp);
```

**Note:**
- BMP is stored bottom-up, function handles conversion
- Maximum size: 128x160 pixels
- Use bin2c or xxd to convert BMP to C array

---

### ST7735_DrawRawImage

```c
void ST7735_DrawRawImage(uint8_t x, uint8_t y, const uint16_t *data,
                         uint16_t width, uint16_t height);
```

**Description:**
Display raw RGB565 pixel array.

**Parameters:**
- `x, y` - Top-left position
- `data` - Pointer to RGB565 pixel array
- `width` - Image width in pixels
- `height` - Image height in pixels

**Example:**
```c
// 8x8 red square
const uint16_t red_square[64] = {
    COLOR_RED, COLOR_RED, COLOR_RED, ...,  // Row 1
    COLOR_RED, COLOR_RED, COLOR_RED, ...,  // Row 2
    ...
};
ST7735_DrawRawImage(60, 80, red_square, 8, 8);
```

**Data Format:**
```c
data[y * width + x] = pixel_color;
```

---

### ST7735_DrawImage

```c
bool ST7735_DrawImage(uint8_t x, uint8_t y, const ST7735_Image_t *img);
```

**Description:**
Display image using image structure (supports multiple formats).

**Parameters:**
- `x, y` - Top-left position
- `img` - Pointer to image structure

**Returns:**
`true` if successful, `false` if error

**Example:**
```c
const uint8_t logo_data[] = {...};  // BMP or RAW data

ST7735_Image_t logo = {
    .data = logo_data,
    .width = 64,
    .height = 64,
    .format = ST7735_IMG_BMP_24BIT
};

ST7735_DrawImage(32, 48, &logo);
```

---

## Utility Functions

### ST7735_RGB888ToRGB565

```c
static inline uint16_t ST7735_RGB888ToRGB565(uint8_t r, uint8_t g, uint8_t b);
```

**Description:**
Convert 24-bit RGB color to 16-bit RGB565 format.

**Parameters:**
- `r` - Red component (0-255)
- `g` - Green component (0-255)
- `b` - Blue component (0-255)

**Returns:**
RGB565 color value

**Example:**
```c
uint16_t purple = ST7735_RGB888ToRGB565(128, 0, 255);
uint16_t orange = ST7735_RGB888ToRGB565(255, 165, 0);
uint16_t custom = ST7735_RGB888ToRGB565(100, 150, 200);
```

**RGB565 Format:**
```
Bit:  15 14 13 12 11 | 10 9 8 7 6 5 | 4 3 2 1 0
      R  R  R  R  R  | G  G G G G G | B B B B B
```

---

## Color Definitions

### Predefined Colors (RGB565)

```c
#define COLOR_BLACK     0x0000    // R=0,   G=0,   B=0
#define COLOR_WHITE     0xFFFF    // R=255, G=255, B=255
#define COLOR_RED       0xF800    // R=255, G=0,   B=0
#define COLOR_GREEN     0x07E0    // R=0,   G=255, B=0
#define COLOR_BLUE      0x001F    // R=0,   G=0,   B=255
#define COLOR_YELLOW    0xFFE0    // R=255, G=255, B=0
#define COLOR_CYAN      0x07FF    // R=0,   G=255, B=255
#define COLOR_MAGENTA   0xF81F    // R=255, G=0,   B=255
#define COLOR_GRAY      0x8410    // R=128, G=128, B=128
#define COLOR_ORANGE    0xFD20    // R=255, G=165, B=0
```

### Custom Color Examples

```c
// Web colors
uint16_t coral       = ST7735_RGB888ToRGB565(255, 127, 80);
uint16_t turquoise   = ST7735_RGB888ToRGB565(64, 224, 208);
uint16_t gold        = ST7735_RGB888ToRGB565(255, 215, 0);
uint16_t silver      = ST7735_RGB888ToRGB565(192, 192, 192);

// Dark variants
uint16_t dark_red    = ST7735_RGB888ToRGB565(128, 0, 0);
uint16_t dark_green  = ST7735_RGB888ToRGB565(0, 128, 0);
uint16_t dark_blue   = ST7735_RGB888ToRGB565(0, 0, 128);
```

---

## Constants

### Display Dimensions

```c
#define ST7735_WIDTH    128    // Pixels
#define ST7735_HEIGHT   160    // Pixels
```

### Buffer Size

```c
#define ST7735_BUFFER_SIZE  (ST7735_WIDTH * ST7735_HEIGHT * 2)  // 40KB
```

---

## Complete Usage Example

```c
#include "hal_data.h"
#include "st7735s.h"

void demo_application(void)
{
    // 1. Initialize with frame buffer
    ST7735_Config_t config = {
        .pins = ST7735_DEFAULT_PIN_CONFIG(),
        .spi_mode = ST7735_SPI_SOFTWARE,
        .buffer_mode = ST7735_BUFFER_ENABLED,
        .p_spi = NULL
    };
    ST7735_InitEx(&config);
    ST7735_SetBacklight(true);

    // 2. Draw welcome screen
    ST7735_ClearBuffer(COLOR_BLACK);
    ST7735_DrawString(15, 10, "ST7735S Driver", COLOR_CYAN, COLOR_BLACK, 1);
    ST7735_DrawString(25, 25, "Version 2.0", COLOR_WHITE, COLOR_BLACK, 1);
    ST7735_DrawLine(5, 40, 123, 40, COLOR_GRAY);

    // 3. Draw colored rectangles
    ST7735_FillRect(10, 50, 30, 20, COLOR_RED);
    ST7735_FillRect(50, 50, 30, 20, COLOR_GREEN);
    ST7735_FillRect(90, 50, 30, 20, COLOR_BLUE);

    // 4. Draw circle
    ST7735_DrawCircle(64, 100, 20, COLOR_YELLOW);

    // 5. Display text
    ST7735_DrawString(30, 130, "Ready!", COLOR_ORANGE, COLOR_BLACK, 2);

    // 6. Update screen (single refresh, no flicker!)
    ST7735_UpdateDisplay();

    // 7. Animation loop
    for (int x = 0; x < 128; x++) {
        ST7735_ClearBuffer(COLOR_BLACK);
        ST7735_DrawCircle(x, 80, 10, COLOR_RED);
        ST7735_UpdateDisplay();
        R_BSP_SoftwareDelay(20, BSP_DELAY_UNITS_MILLISECONDS);
    }
}
```

---

## Performance Tips

1. **Use Frame Buffer Mode** for smooth animations
2. **Batch Drawing Operations** before calling `UpdateDisplay()`
3. **Avoid Frequent Screen Updates** (limit to 30-60 FPS)
4. **Use Hardware SPI** for 10x speed improvement
5. **Draw Only Changed Regions** when possible

---

## Error Handling

All drawing functions perform bounds checking:
- Out-of-bounds pixels are silently ignored
- NULL pointer parameters are checked
- Invalid image formats return `false`

---

## Thread Safety

This driver is **not thread-safe**. Use mutex if accessing from multiple threads:

```c
// Use FSP mutex or RTOS mutex
mutex_lock(&lcd_mutex);
ST7735_DrawString(10, 10, "Thread Safe", COLOR_WHITE, COLOR_BLACK, 1);
ST7735_UpdateDisplay();
mutex_unlock(&lcd_mutex);
```

---

## Memory Requirements

- **RAM**:
  - Frame buffer mode: 40KB + ~100 bytes
  - Direct mode: ~100 bytes
- **Flash**: ~10-15KB (code + font data)

---

**For more examples and guides, see:**
- [README.md](README.md) - Quick start and overview
- [QUICKSTART.md](QUICKSTART.md) - 3-step setup guide
- [HARDWARE_SPI_SETUP.txt](HARDWARE_SPI_SETUP.txt) - Enable hardware SPI

---

**Last Updated:** 2026-02-08
**Version:** 2.0
