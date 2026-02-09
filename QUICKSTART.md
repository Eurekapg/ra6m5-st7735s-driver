# Quick Start Guide - ST7735S on RA6M5

Get your ST7735S TFT LCD running in just 3 steps!

## 🎯 3-Step Quick Start

### Step 1: Connect Hardware (2 minutes)

Connect TFT LCD to **P3 connector** (right side of board):

```
┌─────────────┬──────────┬─────────┐
│ TFT Pin     │ MCU Pin  │ P3 Pos  │
├─────────────┼──────────┼─────────┤
│ GND         │ GND      │ 49/50   │
│ VCC (3.3V)  │ VDD      │ 47      │
│ SCK         │ P511     │ 41-Left │
│ MOSI        │ P002     │ 41-Right│
│ RST         │ P406     │ 39-Left │
│ BL          │ P512     │ 39-Right│
│ DC          │ P700     │ 37-Right│
│ CS          │ P701     │ 37-Left │
└─────────────┴──────────┴─────────┘
```

**Visual Guide (Top to Bottom):**
```
P3-37 Left  → CS   (P701)
P3-37 Right → DC   (P700)
P3-39 Left  → RST  (P406)
P3-39 Right → BL   (P512)
P3-41 Left  → SCK  (P511)
P3-41 Right → MOSI (P002)
P3-47       → VCC  (3.3V)
P3-49/50    → GND
```

⚠️ **IMPORTANT:** Use 3.3V only! DO NOT connect 5V.

---

### Step 2: Compile & Flash (1 minute)

**Using Keil MDK:**
```bash
1. Open mdk_demo.uvprojx
2. Press F7 to compile
3. Press F8 to flash
```

**Using e2 studio:**
```bash
1. File → Import → Existing Projects
2. Build Project (Ctrl+B)
3. Debug/Flash (F11)
```

---

### Step 3: Verify (Instant)

LCD should display:

✅ **Title:** "ST7735S v2.0"
✅ **Feature List** (green text)
✅ **Color Blocks** (red, green, blue rectangles)
✅ **Shapes** (yellow circle, magenta rectangle)
✅ **Animation** (orange bar moving at bottom)

**Optional:** Press button (P000 to GND) to toggle LED

---

## 🎨 Your First Program

Create a simple "Hello World":

```c
#include "hal_data.h"
#include "st7735s.h"

void hal_entry(void)
{
    // Initialize LCD (software SPI, frame buffer)
    ST7735_Config_t config = {
        .pins = ST7735_DEFAULT_PIN_CONFIG(),
        .spi_mode = ST7735_SPI_SOFTWARE,
        .buffer_mode = ST7735_BUFFER_ENABLED,
        .p_spi = NULL
    };
    ST7735_InitEx(&config);
    ST7735_SetBacklight(true);

    // Draw on screen
    ST7735_ClearBuffer(COLOR_BLACK);
    ST7735_DrawString(20, 60, "Hello RA6M5!", COLOR_WHITE, COLOR_BLACK, 2);
    ST7735_UpdateDisplay();

    while (1) {
        // Your code here
    }
}
```

---

## 🚀 Next Steps

### Add Colors

```c
ST7735_ClearBuffer(COLOR_BLUE);  // Blue background
ST7735_DrawString(10, 10, "Colored Text", COLOR_YELLOW, COLOR_BLUE, 2);
ST7735_UpdateDisplay();
```

### Draw Shapes

```c
ST7735_ClearBuffer(COLOR_BLACK);
ST7735_FillRect(10, 10, 50, 30, COLOR_RED);      // Red rectangle
ST7735_DrawCircle(64, 80, 20, COLOR_GREEN);      // Green circle
ST7735_DrawLine(0, 0, 127, 159, COLOR_CYAN);     // Cyan diagonal
ST7735_UpdateDisplay();
```

### Create Animation

```c
// Bouncing ball
for (int x = 0; x < 128; x++) {
    ST7735_ClearBuffer(COLOR_BLACK);
    ST7735_DrawCircle(x, 80, 10, COLOR_RED);
    ST7735_UpdateDisplay();
    R_BSP_SoftwareDelay(20, BSP_DELAY_UNITS_MILLISECONDS);
}
```

---

## 🔥 Performance Boost (Optional)

Get **10x faster** refresh with Hardware SPI:

1. Configure SPI in FSP (e2 studio):
   - Add SPI module (g_spi0)
   - Set pins: MOSI, MISO, SCK
   - Configure: 8-bit mode, 20MHz

2. Uncomment in `st7735s.h`:
   ```c
   #define ST7735_ENABLE_HARDWARE_SPI
   ```

3. Update your code:
   ```c
   extern spi_instance_t g_spi0;

   ST7735_Config_t config = {
       .pins = ST7735_DEFAULT_PIN_CONFIG(),
       .spi_mode = ST7735_SPI_HARDWARE,  // ← Changed
       .buffer_mode = ST7735_BUFFER_ENABLED,
       .p_spi = &g_spi0  // ← Added
   };
   ```

**Result:** Full screen refresh drops from ~400ms to ~40ms! 🚀

See [HARDWARE_SPI_SETUP.txt](HARDWARE_SPI_SETUP.txt) for detailed guide.

---

## 🎨 Common Patterns

### Status Display

```c
void display_status(const char *msg, uint16_t color)
{
    ST7735_ClearBuffer(COLOR_BLACK);
    ST7735_DrawString(10, 70, msg, color, COLOR_BLACK, 2);
    ST7735_UpdateDisplay();
}

// Usage:
display_status("Ready!", COLOR_GREEN);
display_status("Error!", COLOR_RED);
display_status("Wait...", COLOR_YELLOW);
```

### Progress Bar

```c
void show_progress(uint8_t percent)
{
    uint8_t width = (percent * 100) / 100;  // Max 100 pixels

    ST7735_ClearBuffer(COLOR_BLACK);
    ST7735_DrawString(35, 70, "Loading...", COLOR_WHITE, COLOR_BLACK, 1);
    ST7735_FillRect(14, 85, width, 10, COLOR_GREEN);
    ST7735_DrawRect(14, 85, 100, 10, COLOR_WHITE);
    ST7735_UpdateDisplay();
}

// Usage:
for (int i = 0; i <= 100; i++) {
    show_progress(i);
    R_BSP_SoftwareDelay(50, BSP_DELAY_UNITS_MILLISECONDS);
}
```

### Menu Display

```c
void show_menu(void)
{
    ST7735_ClearBuffer(COLOR_BLUE);
    ST7735_DrawString(30, 10, "Main Menu", COLOR_WHITE, COLOR_BLUE, 2);
    ST7735_DrawLine(5, 30, 123, 30, COLOR_WHITE);

    ST7735_DrawString(10, 40, "1. Settings", COLOR_YELLOW, COLOR_BLUE, 1);
    ST7735_DrawString(10, 55, "2. Data", COLOR_YELLOW, COLOR_BLUE, 1);
    ST7735_DrawString(10, 70, "3. About", COLOR_YELLOW, COLOR_BLUE, 1);

    ST7735_UpdateDisplay();
}
```

---

## ❓ Troubleshooting

### Screen is Blank

**Check:**
1. VCC connected to 3.3V (NOT 5V!)
2. GND connected
3. Backlight called: `ST7735_SetBacklight(true)`

**Quick Test:**
```c
// Force backlight on
ST7735_SetBacklight(true);
R_BSP_SoftwareDelay(100, BSP_DELAY_UNITS_MILLISECONDS);
```

---

### Garbage on Screen

**Check:**
1. All 8 pins connected correctly
2. Pin numbers match your board
3. No loose connections

**Test Default Pins:**
```c
// Verify using default configuration
ST7735_Init();  // Simple default init
ST7735_SetBacklight(true);
ST7735_FillScreen(COLOR_RED);  // Should show solid red
```

---

### Display Flickers

**Solution:** Enable frame buffer

```c
// Change from:
ST7735_Init();

// To:
ST7735_Config_t config = {
    .pins = ST7735_DEFAULT_PIN_CONFIG(),
    .spi_mode = ST7735_SPI_SOFTWARE,
    .buffer_mode = ST7735_BUFFER_ENABLED,  // ← Fix flicker
    .p_spi = NULL
};
ST7735_InitEx(&config);
```

---

### Compilation Errors

**Check:**
1. `st7735s.c` added to project files
2. `src/` folder in include paths
3. If using hardware SPI, SPI configured in FSP

---

## 📖 Learn More

- [README.md](README.md) - Full documentation
- [API.md](API.md) - Complete API reference
- [HARDWARE_SPI_SETUP.txt](HARDWARE_SPI_SETUP.txt) - Hardware SPI guide

---

## 🎉 Congratulations!

You now have a working TFT LCD display! Start building your project:

- Dashboard displays
- Data logging UI
- Games and animations
- Status indicators
- Menu systems

**Enjoy coding!** 🚀

---

**Need Help?**
- Check examples in `hal_entry.c`
- Read full documentation
- Review API reference
- Test with demo application

---

**Version:** 2.0 | **Date:** 2026-02-08 | **Author:** Eureka_pg
