# ST7735S TFT LCD 驱动 - Renesas RA6M5

![版本](https://img.shields.io/badge/版本-2.0-blue.svg)
![协议](https://img.shields.io/badge/协议-MIT-green.svg)
![MCU](https://img.shields.io/badge/MCU-Renesas%20RA6M5-orange.svg)
![显示屏](https://img.shields.io/badge/显示屏-ST7735S%20128x160-red.svg)

[English](README.md) | 简体中文

为 ST7735S 显示控制器设计的高性能 TFT LCD 驱动，针对 Renesas RA6M5 微控制器优化。支持双 SPI 模式、帧缓冲和完整的图形库。

## ✨ 主要特性

- 🚀 **双 SPI 模式**
  - 软件 SPI（GPIO 模拟）- 无需额外配置
  - 硬件 SPI - 使用 FSP SPI 外设，速度提升 10 倍

- 🎨 **帧缓冲支持**
  - 40KB 双缓冲渲染
  - 无闪烁流畅动画
  - 瞬时屏幕更新

- 📐 **丰富的图形库**
  - 基础图元：像素、线、矩形、圆形
  - 5x7 ASCII 字体文本渲染
  - 图片显示：BMP（24/16位）、RAW RGB565、RLE 压缩

- 🔧 **灵活配置**
  - 通过结构体配置引脚分配
  - 内存高效的直接写入模式
  - RGB565 色彩格式，预定义调色板

- ⚡ **高性能**
  - 软件 SPI：全屏刷新约 400ms
  - 硬件 SPI：全屏刷新约 40ms
  - 优化的批量数据传输

## 📋 目录

- [硬件要求](#-硬件要求)
- [快速开始](#-快速开始)
- [硬件连接](#-硬件连接)
- [API 概览](#-api-概览)
- [代码示例](#-代码示例)
- [性能对比](#-性能对比)
- [项目结构](#-项目结构)
- [故障排查](#-故障排查)
- [许可协议](#-许可协议)

## 🛠️ 硬件要求

- **微控制器**：Renesas RA6M5（512KB RAM，2MB Flash）
- **开发板**：DshanMCU RA6M5 V4.0
- **显示屏**：基于 ST7735S 的 128x160 TFT LCD 模块
- **电源**：3.3V（请勿使用 5V）
- **IDE**：Keil MDK 或 e2 studio

## 🚀 快速开始

### 1. 硬件连接

将 TFT LCD 连接到 **P3 排母**（开发板右侧）：

| TFT 引脚 | 功能     | MCU 引脚 | 排母位置      |
|----------|----------|----------|---------------|
| GND      | 地       | GND      | P3-49/50      |
| VCC      | 3.3V     | VDD      | P3-47         |
| SCK      | SPI 时钟 | P511     | P3-41（左）   |
| MOSI     | SPI 数据 | P002     | P3-41（右）   |
| RST      | 复位     | P406     | P3-39（左）   |
| BL       | 背光     | P512     | P3-39（右）   |
| DC       | 数据/命令| P700     | P3-37（右）   |
| CS       | 片选     | P701     | P3-37（左）   |

### 2. 软件设置

**方式 A：导入到 Keil MDK**
```bash
1. 打开 mdk_demo.uvprojx
2. 编译项目（F7）
3. 下载到开发板（F8）
```

**方式 B：导入到 e2 studio**
```bash
1. 文件 > 导入 > 现有项目到工作空间
2. 选择项目根目录
3. 编译并下载
```

### 3. 验证安装

下载后，LCD 应显示：
- ✅ 标题 "ST7735S v2.0" 和功能列表
- ✅ 彩色矩形（红、绿、蓝）
- ✅ 圆形和矩形图案
- ✅ 底部橙色动画进度条
- ✅ 按下按键（P000 接 GND）可切换 LED

## 🔌 硬件连接

### TFT LCD 接线（P3 排母 - 从上到下）

```
P3-37 左  ───► CS   (P701) ─────┐
P3-37 右  ───► DC   (P700) ───┐ │
P3-39 左  ───► RST  (P406) ─┐ │ │
P3-39 右  ───► BL   (P512) ┐│ │ │      ╔════════════╗
P3-41 左  ───► SCK  (P511) ││ │ │  ───►║  ST7735S   ║
P3-41 右  ───► MOSI (P002) ││ │ │  ───►║   128x160  ║
P3-47     ───► VCC  (3.3V) ││ │ │  ───►║  TFT LCD   ║
P3-49/50  ───► GND         ││ │ │  ───►╚════════════╝
                           ││ │ │
```

### LED 和按键

```
LED:  P400  ──[220Ω]──► LED ──► GND
按键: P000  ──────────► 按键 ──► GND（按下接地）
```

## 📚 API 概览

### 初始化

```c
// 方式 1：默认初始化（向后兼容）
ST7735_Init();
ST7735_SetBacklight(true);

// 方式 2：帧缓冲模式（推荐）
ST7735_Config_t config = {
    .pins = ST7735_DEFAULT_PIN_CONFIG(),
    .spi_mode = ST7735_SPI_SOFTWARE,
    .buffer_mode = ST7735_BUFFER_ENABLED,
    .p_spi = NULL
};
ST7735_InitEx(&config);
ST7735_SetBacklight(true);

// 方式 3：硬件 SPI + 帧缓冲（最佳性能）
extern spi_instance_t g_spi0;  // 先在 FSP 中配置
ST7735_Config_t config = {
    .pins = ST7735_DEFAULT_PIN_CONFIG(),
    .spi_mode = ST7735_SPI_HARDWARE,
    .buffer_mode = ST7735_BUFFER_ENABLED,
    .p_spi = &g_spi0
};
ST7735_InitEx(&config);
```

### 绘图函数

```c
// 清屏
ST7735_FillScreen(COLOR_BLACK);

// 绘制图形
ST7735_DrawPixel(64, 80, COLOR_RED);
ST7735_DrawLine(0, 0, 127, 159, COLOR_GREEN);
ST7735_DrawRect(10, 10, 50, 30, COLOR_BLUE);
ST7735_FillRect(70, 10, 50, 30, COLOR_YELLOW);
ST7735_DrawCircle(64, 80, 30, COLOR_CYAN);

// 显示文本
ST7735_DrawString(10, 10, "你好 RA6M5", COLOR_WHITE, COLOR_BLACK, 2);

// 显示图片
ST7735_DrawBMP(0, 0, my_image_bmp);  // BMP 文件
ST7735_DrawRawImage(0, 0, img_data, 64, 64);  // 原始 RGB565
```

### 帧缓冲模式

```c
// 在缓冲区绘图（无闪烁）
ST7735_ClearBuffer(COLOR_BLACK);
ST7735_DrawString(10, 10, "缓冲模式", COLOR_CYAN, COLOR_BLACK, 2);
ST7735_FillRect(10, 40, 50, 30, COLOR_RED);
ST7735_DrawCircle(64, 80, 20, COLOR_YELLOW);

// 一次性更新显示（快速，无闪烁）
ST7735_UpdateDisplay();
```

### 预定义颜色（RGB565）

```c
COLOR_BLACK    COLOR_WHITE    COLOR_RED      COLOR_GREEN
COLOR_BLUE     COLOR_YELLOW   COLOR_CYAN     COLOR_MAGENTA
COLOR_GRAY     COLOR_ORANGE
```

自定义颜色：
```c
uint16_t my_color = ST7735_RGB888ToRGB565(128, 64, 255);
```

## 💡 代码示例

### 示例 1：简单显示

```c
ST7735_Init();
ST7735_SetBacklight(true);
ST7735_FillScreen(COLOR_BLACK);
ST7735_DrawString(10, 10, "你好世界", COLOR_WHITE, COLOR_BLACK, 2);
```

### 示例 2：动画小球

```c
ST7735_Config_t config = {
    .pins = ST7735_DEFAULT_PIN_CONFIG(),
    .spi_mode = ST7735_SPI_SOFTWARE,
    .buffer_mode = ST7735_BUFFER_ENABLED,
    .p_spi = NULL
};
ST7735_InitEx(&config);
ST7735_SetBacklight(true);

// 使用帧缓冲实现流畅动画
for (int x = 0; x < 128; x++) {
    ST7735_ClearBuffer(COLOR_BLACK);
    ST7735_DrawCircle(x, 80, 10, COLOR_RED);
    ST7735_UpdateDisplay();
    R_BSP_SoftwareDelay(20, BSP_DELAY_UNITS_MILLISECONDS);
}
```

### 示例 3：自定义引脚配置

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

## ⚡ 性能对比

### 模式比较

| 模式                  | 速度   | RAM 占用 | 闪烁 | 适用场景           |
|-----------------------|--------|----------|------|--------------------|
| 软件 SPI + 直接写入   | 慢     | 0 KB     | 有   | 简单显示，内存紧张 |
| 软件 SPI + 帧缓冲     | 慢     | 40 KB    | 无   | 消除闪烁           |
| 硬件 SPI + 直接写入   | 快     | 0 KB     | 有   | 快速响应           |
| 硬件 SPI + 帧缓冲     | 10倍   | 40 KB    | 无   | 最佳体验 ⭐        |

### 性能测试（全屏刷新）

- 软件 SPI：约 400ms
- 硬件 SPI：约 40ms（快 10 倍）
- 帧缓冲更新：单次 SPI 传输

## 📁 项目结构

```
0302_mdk_demo/
├── src/
│   ├── st7735s.h           # 驱动头文件
│   ├── st7735s.c           # 驱动实现
│   └── hal_entry.c         # 演示应用
├── ra/                     # Renesas FSP 库
├── ra_gen/                 # FSP 生成代码
├── ra_cfg/                 # FSP 配置
├── mdk_demo.uvprojx        # Keil MDK 工程
├── README.md               # 英文说明
├── README_CN.md            # 中文说明（本文件）
├── API.md                  # 详细 API 文档
├── QUICKSTART.md           # 快速开始指南
└── HARDWARE_SPI_SETUP.txt  # 硬件 SPI 配置指南
```

## 🔧 故障排查

### 屏幕无显示

- ✅ 检查 3.3V 电源（VCC 和 GND）
- ✅ 检查背光引脚连接（BL 到 P512）
- ✅ 确认调用了 `ST7735_SetBacklight(true)`

### 屏幕显示乱码

- ✅ 检查 CS、DC、RST 引脚连接
- ✅ 验证引脚配置与硬件匹配
- ✅ 检查软件 SPI 的 SCK 和 MOSI 引脚

### 显示闪烁

- ✅ 启用帧缓冲模式：`ST7735_BUFFER_ENABLED`
- ✅ 绘图后调用 `ST7735_UpdateDisplay()`
- ✅ 不要过于频繁调用 `ST7735_UpdateDisplay()`

### 编译错误

- ✅ 确保 `st7735s.c` 已添加到项目
- ✅ 将 `src/` 添加到包含路径
- ✅ 如使用硬件 SPI，先在 FSP 中配置 SPI
- ✅ 检查 `ST7735_ENABLE_HARDWARE_SPI` 宏状态

### 硬件 SPI 不工作

- ✅ 在 FSP（e2 studio）中配置 SPI 外设
- ✅ 在 st7735s.h 中取消注释 `#define ST7735_ENABLE_HARDWARE_SPI`
- ✅ 向 `ST7735_InitEx()` 传递有效的 `spi_instance_t*`
- ✅ 验证 SPI 引脚与 FSP 配置匹配

## 🔄 版本历史

### v2.0 (2026-02-08)
- ✨ 添加硬件 SPI 和软件 SPI 双模式支持
- ✨ 添加 40KB 帧缓冲实现无闪烁显示
- ✨ 通过结构体实现灵活的引脚配置
- ✨ BMP 图片显示（24位/16位 RGB565）
- ✨ RAW RGB565 和 RLE 压缩图片支持
- ⚡ 优化批量数据传输性能
- 🔄 向后兼容 v1.0 API

### v1.0 (2026-02-08)
- 🎉 初始版本
- ✅ 软件 SPI 实现
- ✅ 基础图形和文本渲染

## 📖 文档

- [快速开始指南](QUICKSTART.md) - 3 步快速上手
- [API 参考](API.md) - 详细 API 文档
- [硬件 SPI 配置](HARDWARE_SPI_SETUP.txt) - 启用 10 倍速度提升
- [引脚配置指南](ST7735S_TFT_RA6M5.md) - 硬件接线详情

## 🤝 贡献

欢迎贡献！请随时提交 Pull Request、报告 Bug 或建议新功能。

1. Fork 本仓库
2. 创建特性分支（`git checkout -b feature/AmazingFeature`）
3. 提交更改（`git commit -m 'Add some AmazingFeature'`）
4. 推送到分支（`git push origin feature/AmazingFeature`）
5. 开启 Pull Request

## 📄 许可协议

本项目采用 MIT 许可协议 - 详见 [LICENSE](LICENSE) 文件

```
MIT License

Copyright (c) 2026 Eureka_pg

特此免费授予任何获得本软件副本和相关文档文件（"软件"）的人不受限制地
处置该软件的权利，包括不受限制地使用、复制、修改、合并、发布、分发、
再许可和/或出售该软件副本，以及再授权被配发了本软件的人如上的权利，
须在下列条件下：

上述版权声明和本许可声明应包含在该软件的所有副本或实质成分中。

本软件是"如此"提供的，没有任何形式的明示或暗示的保证，包括但不限于
对适销性、特定用途的适用性和不侵权的保证。在任何情况下，作者或版权
持有人都不对任何索赔、损害或其他责任负责，无论这些追责来自合同、侵权
或其它行为中，还是产生于、源于或有关于本软件以及本软件的使用或其它
处置。
```

## 🙏 致谢

- Renesas 提供的优秀 RA6M5 MCU 和 FSP 框架
- Sitronix 提供的 ST7735S 控制器数据手册
- DshanMCU 提供的 RA6M5 V4.0 开发板

## 📧 联系方式

- 作者：Eureka_pg
- 项目链接：[https://github.com/YOUR_USERNAME/ra6m5-st7735s-driver](https://github.com/YOUR_USERNAME/ra6m5-st7735s-driver)

---

⭐ 如果这个项目对您有帮助，请给个星标！
