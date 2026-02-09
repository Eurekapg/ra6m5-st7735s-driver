===============================================================
  RA6M5 + ST7735S TFT LCD 驱动配置说明 (Version 2.0)
  DshanMCU RA6M5 V4.0 开发板
===============================================================

【项目文件】
- src/st7735s.h       - ST7735S驱动头文件
- src/st7735s.c       - ST7735S驱动实现
- src/hal_entry.c     - 主程序（包含LCD初始化和显示示例）
- ra_gen/pin_data.c   - 引脚配置

【新增特性 v2.0】
✓ 硬件SPI和软件SPI双模式支持
✓ 帧缓冲机制（40KB RAM）消除屏幕闪烁
✓ 引脚配置结构体化，灵活适配不同硬件
✓ BMP图片显示（24位/16位RGB565）
✓ RAW RGB565和RLE压缩图片支持
✓ 优化的批量数据传输性能

【TFT LCD硬件连接 - P3排母（右侧）】
┌──────────────┬──────────┬─────────────┬──────────┐
│ TFT引脚      │ 功能     │ MCU引脚     │ 排母位置 │
├──────────────┼──────────┼─────────────┼──────────┤
│ GND          │ 地       │ GND         │ P3-49/50 │
│ VCC          │ 电源3.3V │ VDD 3V3     │ P3-47    │
│ SCL (SCK)    │ SPI时钟  │ P511        │ P3-41左  │
│ SDA (MOSI)   │ SPI数据  │ P002        │ P3-41右  │
│ RES (RESET)  │ 复位     │ P406        │ P3-39左  │
│ DC           │ 数据命令 │ P700        │ P3-37右  │
│ CS           │ 片选     │ P701        │ P3-37左  │
│ BL           │ 背光     │ P512        │ P3-39右  │
└──────────────┴──────────┴─────────────┴──────────┘

【LED和按键连接 - P2排母（左侧）】
- LED: P001 (P2-45左) + 限流电阻 + GND
- KEY: P106 (P2-31左) + GND（按下接地）

【引脚接线顺序（从上到下）】
P3排母：
  37左 → CS   (P701)
  37右 → DC   (P700)
  39左 → RES  (P406)
  39右 → BL   (P512)
  41左 → SCK  (P511)
  41右 → MOSI (P002)
  47   → VCC  (3.3V)
  49   → GND

【驱动功能】
- 屏幕尺寸: 128x160 像素
- 颜色: RGB565 (16位色)
- 通信: 硬件SPI / 软件SPI (可选)
- 缓冲: 帧缓冲 / 直接写入 (可选)
- 支持功能:
  * 屏幕初始化和背光控制
  * 基础绘图: 点、线、矩形、圆形
  * 填充矩形和清屏
  * 文本显示 (5x7字体, ASCII字符)
  * BMP图片显示 (24位/16位)
  * RAW RGB565图片显示
  * RLE压缩图片显示
  * 帧缓冲刷新和直接访问

【初始化方式】

1. 默认模式（软件SPI + 无缓冲，向后兼容）:
   ST7735_Init();
   ST7735_SetBacklight(true);

2. 使用帧缓冲（推荐，消除闪烁）:
   ST7735_Config_t config = {
       .pins = ST7735_DEFAULT_PIN_CONFIG(),
       .spi_mode = ST7735_SPI_SOFTWARE,
       .buffer_mode = ST7735_BUFFER_ENABLED,
       .p_spi = NULL
   };
   ST7735_InitEx(&config);
   ST7735_SetBacklight(true);

3. 使用硬件SPI + 帧缓冲（最佳性能）:
   // 需先在FSP配置中添加SPI外设
   extern spi_instance_t g_spi0;  // 在ra_gen中配置的SPI实例

   ST7735_Config_t config = {
       .pins = ST7735_DEFAULT_PIN_CONFIG(),
       .spi_mode = ST7735_SPI_HARDWARE,
       .buffer_mode = ST7735_BUFFER_ENABLED,
       .p_spi = &g_spi0
   };
   ST7735_InitEx(&config);
   ST7735_SetBacklight(true);

4. 自定义引脚配置:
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

【常用函数】

== 初始化和配置 ==
ST7735_Init();                               // 默认初始化（向后兼容）
ST7735_InitEx(&config);                      // 使用配置结构体初始化
ST7735_SetBacklight(true);                   // 开启背光
const ST7735_Config_t *cfg = ST7735_GetConfig(); // 获取当前配置

== 帧缓冲函数（仅缓冲模式有效）==
ST7735_ClearBuffer(COLOR_BLACK);             // 清空缓冲区
ST7735_UpdateDisplay();                      // 刷新缓冲区到屏幕
uint16_t *buf = ST7735_GetFrameBuffer();     // 获取缓冲区指针直接操作

== 基础绘图 ==
ST7735_FillScreen(COLOR_BLACK);              // 清屏
ST7735_DrawPixel(x, y, color);               // 画点
ST7735_DrawLine(x0, y0, x1, y1, color);      // 画线
ST7735_DrawRect(x, y, w, h, color);          // 画矩形框
ST7735_FillRect(x, y, w, h, color);          // 填充矩形
ST7735_DrawCircle(x, y, r, color);           // 画圆
ST7735_DrawString(x, y, "text", fg, bg, 1);  // 显示文字

== 图片显示 ==
// BMP图片（24位或16位）
ST7735_DrawBMP(x, y, bmp_file_data);

// RAW RGB565图片数据
const uint16_t img_data[] = {0xF800, 0x07E0, ...};
ST7735_DrawRawImage(x, y, img_data, width, height);

// 使用图片结构体
ST7735_Image_t img = {
    .data = image_data,
    .width = 64,
    .height = 64,
    .format = ST7735_IMG_BMP_24BIT  // 或其他格式
};
ST7735_DrawImage(10, 10, &img);

【预定义颜色】
COLOR_BLACK, COLOR_WHITE, COLOR_RED, COLOR_GREEN
COLOR_BLUE, COLOR_YELLOW, COLOR_CYAN, COLOR_MAGENTA
COLOR_GRAY, COLOR_ORANGE

【自定义RGB565颜色】
格式: 0xRRRRRGGGGGGBBBBB
示例: 0xF800 (红色), 0x07E0 (绿色), 0x001F (蓝色)
转换宏: ST7735_RGB888ToRGB565(r, g, b)

【使用示例】

1. 软件SPI + 直接写入模式（向后兼容，代码最少）:
   ST7735_Init();
   ST7735_SetBacklight(true);
   ST7735_FillScreen(COLOR_BLACK);
   ST7735_DrawString(10, 10, "Hello RA6M5", COLOR_WHITE, COLOR_BLACK, 2);

2. 帧缓冲模式（推荐，消除闪烁）:
   ST7735_Config_t config = {
       .pins = ST7735_DEFAULT_PIN_CONFIG(),
       .spi_mode = ST7735_SPI_SOFTWARE,
       .buffer_mode = ST7735_BUFFER_ENABLED,
       .p_spi = NULL
   };
   ST7735_InitEx(&config);
   ST7735_SetBacklight(true);

   // 在缓冲区绘图
   ST7735_ClearBuffer(COLOR_BLACK);
   ST7735_DrawString(10, 10, "Buffered", COLOR_CYAN, COLOR_BLACK, 2);
   ST7735_FillRect(10, 40, 50, 30, COLOR_RED);
   ST7735_DrawCircle(64, 80, 20, COLOR_YELLOW);

   // 一次性刷新到屏幕
   ST7735_UpdateDisplay();

3. 动画效果（帧缓冲）:
   for (int i = 0; i < 128; i++) {
       ST7735_ClearBuffer(COLOR_BLACK);
       ST7735_DrawCircle(i, 80, 10, COLOR_RED);
       ST7735_UpdateDisplay();  // 无闪烁
       R_BSP_SoftwareDelay(20, BSP_DELAY_UNITS_MILLISECONDS);
   }

4. 显示BMP图片:
   #include "my_image.h"  // 包含BMP文件数据
   ST7735_DrawBMP(32, 48, my_image_bmp);

【性能对比】

模式                    | 速度    | RAM使用 | 闪烁 | 适用场景
------------------------|---------|---------|------|------------------
软件SPI + 直接写入      | 慢      | 0KB     | 有   | 简单显示，内存紧张
软件SPI + 帧缓冲        | 慢      | 40KB    | 无   | 需要消除闪烁
硬件SPI + 直接写入      | 快      | 0KB     | 有   | 快速响应
硬件SPI + 帧缓冲        | 很快    | 40KB    | 无   | 最佳体验（推荐）

【编译说明】
1. 确保 st7735s.c 已添加到Keil项目
2. 项目已配置包含路径: src/
3. 使用帧缓冲需要确保有足够RAM（40KB）
4. 【重要】当前默认配置为软件SPI，可直接编译使用
5. 如需启用硬件SPI以获得10倍速度提升：
   - 参考 HARDWARE_SPI_SETUP.txt 文档
   - 在FSP中配置SPI模块
   - 取消注释 st7735s.h 中的 ST7735_ENABLE_HARDWARE_SPI
   - 修改应用代码使用硬件SPI配置
6. 编译后下载到开发板

【程序功能】
- LCD显示欢迎文本和图形
- 按键控制LED开关
- LCD实时显示LED状态
- 支持图片显示和动画

【注意事项】
1. TFT供电必须是3.3V，不能用5V
2. 所有信号引脚电平为3.3V
3. 背光引脚可直接连接或通过电阻限流
4. 按键已配置内部上拉，只需按键接GND
5. 使用帧缓冲会占用40KB RAM，请确认RAM充足
6. RA6M5有512KB RAM，使用帧缓冲完全没问题
7. 硬件SPI模式需要正确配置FSP SPI外设
8. 引脚配置可通过结构体灵活修改，无需改动驱动代码
9. 帧缓冲模式下绘图后需调用 ST7735_UpdateDisplay() 刷新
10. BMP图片需包含完整文件头，支持24位和16位格式

【图片资源准备】

1. BMP格式（Windows画图工具）:
   - 分辨率: 建议不超过128x160
   - 色深: 24位RGB 或 16位RGB565
   - 保存为.bmp文件
   - 使用bin2c工具转换为C数组

2. RAW RGB565格式:
   const uint16_t my_icon[] = {
       0xF800, 0xF800, 0xF800,  // 红色像素
       0x07E0, 0x07E0, 0x07E0,  // 绿色像素
       0x001F, 0x001F, 0x001F   // 蓝色像素
   };
   ST7735_DrawRawImage(0, 0, my_icon, 3, 3);

3. RLE压缩格式:
   - 使用自定义工具压缩RGB565数据
   - 格式: [count][color] 重复模式
   - 可显著减少存储空间

【故障排查】
- 屏幕不亮: 检查VCC/GND供电和背光BL引脚
- 屏幕全白/全黑: 检查CS, DC, RESET引脚连接
- 显示异常: 检查SCK和MOSI引脚连接
- 编译错误: 确认st7735s.c已加入项目
- 帧缓冲不刷新: 确认调用了 ST7735_UpdateDisplay()
- 硬件SPI不工作: 检查FSP SPI配置和引脚分配
- 图片显示异常: 检查图片格式和数据完整性
- 内存不足: 使用直接写入模式或减小缓冲区

【版本历史】

v2.0 (2026-02-08)
+ 添加硬件SPI和软件SPI双模式支持
+ 添加40KB帧缓冲机制消除闪烁
+ 引脚配置结构体化，支持灵活配置
+ BMP图片显示支持（24位/16位RGB565）
+ RAW RGB565和RLE压缩图片支持
+ 优化大数据批量传输性能
+ 向后兼容v1.0 API

v1.0 (2026-02-08)
* 初始版本
* 软件SPI实现
* 基础绘图和文本显示

===============================================================
创建日期: 2026-02-08
驱动版本: 2.0
适配平台: Renesas RA6M5 (DshanMCU_RA6M5_V4.0)
作者: Claude Sonnet 4.5
===============================================================
