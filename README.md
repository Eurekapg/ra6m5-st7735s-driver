# ST7735S TFT LCD Driver for Renesas RA6M5

![Version](https://img.shields.io/badge/version-2.0-blue.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)
![MCU](https://img.shields.io/badge/MCU-Renesas%20RA6M5-orange.svg)
![Display](https://img.shields.io/badge/Display-ST7735S%20128x160-red.svg)

English | [简体中文](README_CN.md)

High-performance TFT LCD driver for ST7735S display controller, optimized for Renesas RA6M5 microcontroller. Features dual SPI modes, frame buffer support, and comprehensive graphics library.

## ✨ Key Features

- 🚀 **Dual SPI Modes**
  - Software SPI (GPIO bit-banging) - No configuration required
  - Hardware SPI - 10x faster with FSP SPI peripheral

- 🎨 **Frame Buffer Support**
  - 40KB double-buffered rendering
  - Flicker-free smooth animations
  - Instant screen updates

- 📐 **Rich Graphics Library**
  - Primitives: pixel, line, rectangle, circle
  - Text rendering with 5x7 ASCII font
  - Image display: BMP (24/16-bit), RAW RGB565, RLE compressed

- 🔧 **Flexible Configuration**
  - Configurable pin assignment via structure
  - Memory-efficient direct write mode
  - RGB565 color format with predefined palette

- ⚡ **High Performance**
  - Software SPI: ~400ms full screen refresh
  - Hardware SPI: ~40ms full screen refresh
  - Optimized bulk data transfer

## 📋 Table of Contents

- [Hardware Requirements](#-hardware-requirements)
- [Quick Start](#-quick-start)
- [Hardware Connection](#-hardware-connection)
- [API Overview](#-api-overview)
- [Code Examples](#-code-examples)
- [Performance](#-performance)
- [Project Structure](#-project-structure)
- [Troubleshooting](#-troubleshooting)
- [License](#-license)

## 🛠️ Hardware Requirements

- **Microcontroller**: Renesas RA6M5 (512KB RAM, 2MB Flash)
- **Development Board**: DshanMCU RA6M5 V4.0
- **Display**: ST7735S-based 128x160 TFT LCD module
- **Power Supply**: 3.3V (DO NOT use 5V)
- **IDE**: Keil MDK or e2 studio

## 🚀 Quick Start

### 1. Hardware Connection

Connect TFT LCD to P3 connector (right side of board):

| TFT Pin | Function | MCU Pin | Connector Position |
|---------|----------|---------|-------------------|
| GND     | Ground   | GND     | P3-49/50         |
| VCC     | 3.3V     | VDD     | P3-47            |
| SCK     | SPI CLK  | P511    | P3-41 (left)     |
| MOSI    | SPI DATA | P002    | P3-41 (right)    |
| RST     | Reset    | P406    | P3-39 (left)     |
| BL      | Backlight| P512    | P3-39 (right)    |
| DC      | Data/Cmd | P700    | P3-37 (right)    |
| CS      | Chip Sel | P701    | P3-37 (left)     |

### 2. Software Setup

**Option A: Import to Keil MDK**
```bash
1. Open mdk_demo.uvprojx
2. Build project (F7)
3. Flash to board (F8)
```

**Option B: Import to e2 studio**
```bash
1. File > Import > Existing Projects into Workspace
2. Select project root directory
3. Build and flash
```

### 3. Verify Installation

After flashing, the LCD should display:
- ✅ Title "ST7735S v2.0" with feature list
- ✅ Colorful rectangles (red, green, blue)
- ✅ Circle and rectangle shapes
- ✅ Animated orange progress bar at bottom
- ✅ Press button (P106 to GND) to toggle LED

## 🔌 Hardware Connection

### TFT LCD Wiring (P3 Connector - Top to Bottom)

```
P3-37 Left  ───► CS   (P701) ─────┐
P3-37 Right ───► DC   (P700) ───┐ │
P3-39 Left  ───► RST  (P406) ─┐ │ │
P3-39 Right ───► BL   (P512) ┐│ │ │      ╔════════════╗
P3-41 Left  ───► SCK  (P511) ││ │ │  ───►║  ST7735S   ║
P3-41 Right ───► MOSI (P002) ││ │ │  ───►║   128x160  ║
P3-47       ───► VCC  (3.3V) ││ │ │  ───►║  TFT LCD   ║
P3-49/50    ───► GND         ││ │ │  ───►╚════════════╝
                             ││ │ │
```

### LED and Button (P2 Connector)

```
LED:  P400  ──[220Ω]──► LED ──► GND
BTN:  P000  ──────────► Button ──► GND (active low)
```

## 📚 API Overview

### Initialization

```c
// Option 1: Default initialization (backward compatible)
ST7735_Init();
ST7735_SetBacklight(true);

// Option 2: Frame buffer mode (recommended)
ST7735_Config_t config = {
    .pins = ST7735_DEFAULT_PIN_CONFIG(),
    .spi_mode = ST7735_SPI_SOFTWARE,
    .buffer_mode = ST7735_BUFFER_ENABLED,
    .p_spi = NULL
};
ST7735_InitEx(&config);
ST7735_SetBacklight(true);

// Option 3: Hardware SPI + frame buffer (best performance)
extern spi_instance_t g_spi0;  // Configure in FSP first
ST7735_Config_t config = {
    .pins = ST7735_DEFAULT_PIN_CONFIG(),
    .spi_mode = ST7735_SPI_HARDWARE,
    .buffer_mode = ST7735_BUFFER_ENABLED,
    .p_spi = &g_spi0
};
ST7735_InitEx(&config);
```

### Drawing Functions

```c
// Clear screen
ST7735_FillScreen(COLOR_BLACK);

// Draw shapes
ST7735_DrawPixel(64, 80, COLOR_RED);
ST7735_DrawLine(0, 0, 127, 159, COLOR_GREEN);
ST7735_DrawRect(10, 10, 50, 30, COLOR_BLUE);
ST7735_FillRect(70, 10, 50, 30, COLOR_YELLOW);
ST7735_DrawCircle(64, 80, 30, COLOR_CYAN);

// Display text
ST7735_DrawString(10, 10, "Hello RA6M5", COLOR_WHITE, COLOR_BLACK, 2);

// Display image
ST7735_DrawBMP(0, 0, my_image_bmp);  // BMP file
ST7735_DrawRawImage(0, 0, img_data, 64, 64);  // Raw RGB565
```

### Frame Buffer Mode

```c
// Draw in buffer (no screen flicker)
ST7735_ClearBuffer(COLOR_BLACK);
ST7735_DrawString(10, 10, "Buffered", COLOR_CYAN, COLOR_BLACK, 2);
ST7735_FillRect(10, 40, 50, 30, COLOR_RED);
ST7735_DrawCircle(64, 80, 20, COLOR_YELLOW);

// Update display once (fast, no flicker)
ST7735_UpdateDisplay();
```

### Predefined Colors (RGB565)

```c
COLOR_BLACK    COLOR_WHITE    COLOR_RED      COLOR_GREEN
COLOR_BLUE     COLOR_YELLOW   COLOR_CYAN     COLOR_MAGENTA
COLOR_GRAY     COLOR_ORANGE
```

Custom colors:
```c
uint16_t my_color = ST7735_RGB888ToRGB565(128, 64, 255);
```

## 💡 Code Examples

### Example 1: Simple Display

```c
ST7735_Init();
ST7735_SetBacklight(true);
ST7735_FillScreen(COLOR_BLACK);
ST7735_DrawString(10, 10, "Hello World", COLOR_WHITE, COLOR_BLACK, 2);
```

### Example 2: Animated Ball

```c
ST7735_Config_t config = {
    .pins = ST7735_DEFAULT_PIN_CONFIG(),
    .spi_mode = ST7735_SPI_SOFTWARE,
    .buffer_mode = ST7735_BUFFER_ENABLED,
    .p_spi = NULL
};
ST7735_InitEx(&config);
ST7735_SetBacklight(true);

// Smooth animation with frame buffer
for (int x = 0; x < 128; x++) {
    ST7735_ClearBuffer(COLOR_BLACK);
    ST7735_DrawCircle(x, 80, 10, COLOR_RED);
    ST7735_UpdateDisplay();
    R_BSP_SoftwareDelay(20, BSP_DELAY_UNITS_MILLISECONDS);
}
```

### Example 3: Custom Pin Configuration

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

## ⚡ Performance

### Mode Comparison

| Mode                      | Speed  | RAM Usage | Flicker | Use Case                |
|---------------------------|--------|-----------|---------|-------------------------|
| Software SPI + Direct     | Slow   | 0 KB      | Yes     | Simple display, low RAM |
| Software SPI + Buffer     | Slow   | 40 KB     | No      | Flicker-free display    |
| Hardware SPI + Direct     | Fast   | 0 KB      | Yes     | Quick response needed   |
| Hardware SPI + Buffer     | 10x    | 40 KB     | No      | Best experience ⭐      |

### Benchmark (Full Screen Refresh)

- Software SPI: ~400ms
- Hardware SPI: ~40ms (10x faster)
- Frame buffer update: Single SPI transaction

## 📁 Project Structure

```
0302_mdk_demo/
├── src/
│   ├── st7735s.h           # Driver header file
│   ├── st7735s.c           # Driver implementation
│   └── hal_entry.c         # Demo application
├── ra/                     # Renesas FSP library
├── ra_gen/                 # FSP generated code
├── ra_cfg/                 # FSP configuration
├── mdk_demo.uvprojx        # Keil MDK project
├── README.md               # This file
├── API.md                  # Detailed API documentation
└── HARDWARE_SPI_SETUP.txt  # Hardware SPI setup guide
```

## 🔧 Troubleshooting

### Screen is Blank

- ✅ Check 3.3V power supply (VCC and GND)
- ✅ Check backlight pin connection (BL to P512)
- ✅ Verify `ST7735_SetBacklight(true)` is called

### Screen Shows Garbage

- ✅ Check CS, DC, RST pin connections
- ✅ Verify pin configuration matches hardware
- ✅ Check SCK and MOSI pins for software SPI

### Display Flickers

- ✅ Enable frame buffer mode: `ST7735_BUFFER_ENABLED`
- ✅ Call `ST7735_UpdateDisplay()` after drawing
- ✅ Don't call `ST7735_UpdateDisplay()` too frequently

### Compilation Errors

- ✅ Ensure `st7735s.c` is added to project
- ✅ Add `src/` to include path
- ✅ If using hardware SPI, configure SPI in FSP first
- ✅ Check `ST7735_ENABLE_HARDWARE_SPI` macro state

### Hardware SPI Not Working

- ✅ Configure SPI peripheral in FSP (e2 studio)
- ✅ Uncomment `#define ST7735_ENABLE_HARDWARE_SPI` in st7735s.h
- ✅ Pass valid `spi_instance_t*` to `ST7735_InitEx()`
- ✅ Verify SPI pins match FSP configuration

## 🔄 Version History

### v2.0 (2026-02-08)
- ✨ Added hardware SPI and software SPI dual mode support
- ✨ Added 40KB frame buffer for flicker-free display
- ✨ Flexible pin configuration via structure
- ✨ BMP image display (24-bit/16-bit RGB565)
- ✨ RAW RGB565 and RLE compressed image support
- ⚡ Optimized bulk data transfer performance
- 🔄 Backward compatible with v1.0 API

### v1.0 (2026-02-08)
- 🎉 Initial release
- ✅ Software SPI implementation
- ✅ Basic graphics and text rendering

## 📖 Documentation

- [Quick Start Guide](QUICKSTART.md) - Get started in 3 steps
- [API Reference](API.md) - Detailed API documentation
- [Hardware SPI Setup](HARDWARE_SPI_SETUP.txt) - Enable 10x speed boost
- [Pin Configuration Guide](ST7735S_TFT_RA6M5.md) - Hardware wiring details

## 🤝 Contributing

Contributions are welcome! Please feel free to submit pull requests, report bugs, or suggest new features.

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see below for details:

```
MIT License

Copyright (c) 2026 Eureka_pg

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## 🙏 Acknowledgments

- Renesas for the excellent RA6M5 MCU and FSP framework
- Sitronix for ST7735S controller datasheet
- DshanMCU for the RA6M5 V4.0 development board

## 📧 Contact

- Author: Eureka_pg
- Project Link: [https://github.com/YOUR_USERNAME/ra6m5-st7735s-driver](https://github.com/YOUR_USERNAME/ra6m5-st7735s-driver)

---

⭐ If this project helped you, please consider giving it a star!
