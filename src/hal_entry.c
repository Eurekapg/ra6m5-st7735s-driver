/**
 * @file    hal_entry.c
 * @brief   ST7735S LCD Driver Demo Application
 * @version 2.0
 * @date    2026-02-08
 * @author  Eureka_pg
 *
 * @details
 * Demonstration application for ST7735S TFT LCD driver on Renesas RA6M5
 *
 * Demo Features:
 * - ST7735S LCD initialization with frame buffer mode
 * - Display welcome screen with title and feature list
 * - Colorful graphics: rectangles, circles, text rendering
 * - LED control via button press with debouncing
 * - Real-time LED status display on LCD
 * - Smooth animation with orange progress bar
 *
 * Hardware Setup:
 * - MCU: Renesas RA6M5 (DshanMCU RA6M5 V4.0 board)
 * - Display: ST7735S 128x160 TFT LCD
 * - LED: Connected to P400 with current limiting resistor
 * - Button: Connected to P000, active-low with internal pull-up
 *
 * Pin Configuration:
 * - TFT LCD connected to P3 connector (right side)
 * - LED and button connected to P2 connector (left side)
 * - Refer to ST7735S_TFT_RA6M5.md for detailed pin mapping
 *
 * Usage:
 * 1. Compile and flash to RA6M5 board
 * 2. LCD will display welcome screen automatically
 * 3. Press button (connect P000 to GND) to toggle LED
 * 4. LED status is displayed on LCD in real-time
 * 5. Orange animation bar runs continuously at bottom
 *
 * @note    Requires st7735s.c and st7735s.h in project
 * @note    Frame buffer mode uses 40KB RAM
 * @note    Software SPI mode is used by default (no FSP SPI config needed)
 *
 * @license MIT License
 * @copyright (c) 2026 Eureka_pg
 */

#include "hal_data.h"
#include "st7735s.h"

FSP_CPP_HEADER
void R_BSP_WarmStart(bsp_warm_start_event_t event);
FSP_CPP_FOOTER

/*******************************************************************************************************************//**
 * ST7735S LCD Demo - Version 2.0
 *
 * This demo showcases the new features of ST7735S driver:
 * - Frame buffer mode for flicker-free display
 * - Hardware/Software SPI support
 * - Flexible pin configuration
 * - Image display capabilities
 **********************************************************************************************************************/
void hal_entry(void)
{
    /* LED and Key pin definitions */
    #define LED_PIN     BSP_IO_PORT_04_PIN_00   // P400 - LED
    #define KEY_PIN     BSP_IO_PORT_00_PIN_00   // P000 - Button (active low)

    bsp_io_level_t key_state = BSP_IO_LEVEL_HIGH;
    bsp_io_level_t key_last_state = BSP_IO_LEVEL_HIGH;
    bsp_io_level_t led_state = BSP_IO_LEVEL_LOW;

    /* ===== Initialize ST7735S LCD with Frame Buffer ===== */
    // Option 1: Default init (backward compatible, no buffer)
    // ST7735_Init();

    // Option 2: Use frame buffer (recommended for flicker-free display)
    ST7735_Config_t config = {
        .pins = ST7735_DEFAULT_PIN_CONFIG(),
        .spi_mode = ST7735_SPI_SOFTWARE,          // Use software SPI
        .buffer_mode = ST7735_BUFFER_ENABLED,     // Enable 40KB frame buffer
        .p_spi = NULL                             // NULL for software SPI
    };
    ST7735_InitEx(&config);

    // Option 3: Use hardware SPI + frame buffer (best performance)
    // Requires SPI configuration in FSP first!
    // extern spi_instance_t g_spi0;
    // ST7735_Config_t config = {
    //     .pins = ST7735_DEFAULT_PIN_CONFIG(),
    //     .spi_mode = ST7735_SPI_HARDWARE,
    //     .buffer_mode = ST7735_BUFFER_ENABLED,
    //     .p_spi = &g_spi0
    // };
    // ST7735_InitEx(&config);

    ST7735_SetBacklight(true);

    /* ===== Display Welcome Screen ===== */
    ST7735_ClearBuffer(COLOR_BLACK);

    // Title
    ST7735_DrawString(10, 5, "ST7735S DRIVER TEST", COLOR_CYAN, COLOR_BLACK, 1);
    ST7735_DrawLine(5, 18, 123, 18, COLOR_CYAN);

    // Feature list
    ST7735_DrawString(3, 25, "FOR RA6M5 V1.0", COLOR_GREEN, COLOR_BLACK, 1);
    ST7735_DrawString(3, 35, "HW/SW SPI BMP SUPPORT", COLOR_GREEN, COLOR_BLACK, 1);
    ST7735_DrawString(3, 45, "EUREKAPG 2026.02.08", COLOR_GREEN, COLOR_BLACK, 1);

    // Color bars
    ST7735_FillRect(10, 60, 30, 15, COLOR_RED);
    ST7735_FillRect(45, 60, 30, 15, COLOR_GREEN);
    ST7735_FillRect(80, 60, 30, 15, COLOR_BLUE);

    // Geometric shapes
    ST7735_DrawCircle(64, 95, 15, COLOR_YELLOW);
    ST7735_DrawRect(49, 80, 30, 30, COLOR_MAGENTA);

    // Status area
    ST7735_DrawLine(5, 115, 123, 115, COLOR_WHITE);
    ST7735_DrawString(5, 120, "PRESS KEY:", COLOR_WHITE, COLOR_BLACK, 1);
    ST7735_DrawString(5, 135, "LED: OFF", COLOR_RED, COLOR_BLACK, 1);

    // Update display from buffer
    ST7735_UpdateDisplay();

    /* ===== Main Loop ===== */
    uint8_t animation_frame = 0;

    while(1)
    {
        /* Read key state */
        R_IOPORT_PinRead(&g_ioport_ctrl, KEY_PIN, &key_state);

        /* Detect key press (high to low transition) */
        if((key_last_state == BSP_IO_LEVEL_HIGH) && (key_state == BSP_IO_LEVEL_LOW))
        {
            /* Toggle LED state */
            led_state = (led_state == BSP_IO_LEVEL_LOW) ? BSP_IO_LEVEL_HIGH : BSP_IO_LEVEL_LOW;
            R_IOPORT_PinWrite(&g_ioport_ctrl, LED_PIN, led_state);

            /* Update LCD display using frame buffer (no flicker!) */
            if(led_state == BSP_IO_LEVEL_HIGH)
            {
                // Clear old text area
                ST7735_FillRect(5, 135, 120, 8, COLOR_BLACK);
                // Draw new text
                ST7735_DrawString(5, 135, "LED: ON ", COLOR_GREEN, COLOR_BLACK, 1);
            }
            else
            {
                // Clear old text area
                ST7735_FillRect(5, 135, 120, 8, COLOR_BLACK);
                // Draw new text
                ST7735_DrawString(5, 135, "LED: OFF", COLOR_RED, COLOR_BLACK, 1);
            }

            // Update display from buffer
            ST7735_UpdateDisplay();

            /* Simple debounce delay */
            R_BSP_SoftwareDelay(20, BSP_DELAY_UNITS_MILLISECONDS);
        }

        /* Update last key state */
        key_last_state = key_state;

        /* Simple animation - moving pixel */
        animation_frame = (animation_frame + 1) % 110;

        // Clear previous animation area
        ST7735_FillRect(5, 150, 110, 3, COLOR_BLACK);
        // Draw animation bar
        ST7735_FillRect(5 + animation_frame, 150, 10, 3, COLOR_ORANGE);

        // Update display
        ST7735_UpdateDisplay();

        /* Small delay to control animation speed */
        R_BSP_SoftwareDelay(30, BSP_DELAY_UNITS_MILLISECONDS);
    }

#if BSP_TZ_SECURE_BUILD
    /* Enter non-secure code */
    R_BSP_NonSecureEnter();
#endif
}

/*******************************************************************************************************************//**
 * This function is called at various points during the startup process.  This implementation uses the event that is
 * called right before main() to set up the pins.
 *
 * @param[in]  event    Where at in the start up process the code is currently at
 **********************************************************************************************************************/
void R_BSP_WarmStart (bsp_warm_start_event_t event)
{
    if (BSP_WARM_START_RESET == event)
    {
#if BSP_FEATURE_FLASH_LP_VERSION != 0

        /* Enable reading from data flash. */
        R_FACI_LP->DFLCTL = 1U;

        /* Would normally have to wait tDSTOP(6us) for data flash recovery. Placing the enable here, before clock and
         * C runtime initialization, should negate the need for a delay since the initialization will typically take more than 6us. */
#endif
    }

    if (BSP_WARM_START_POST_C == event)
    {
        /* C runtime environment and system clocks are setup. */

        /* Configure pins. */
        R_IOPORT_Open(&g_ioport_ctrl, g_ioport.p_cfg);
    }
}

#if BSP_TZ_SECURE_BUILD

BSP_CMSE_NONSECURE_ENTRY void template_nonsecure_callable ();

/* Trustzone Secure Projects require at least one nonsecure callable function in order to build (Remove this if it is not required to build). */
BSP_CMSE_NONSECURE_ENTRY void template_nonsecure_callable ()
{

}
#endif
