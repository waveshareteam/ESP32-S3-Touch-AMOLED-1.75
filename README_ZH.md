<div align="center">
  <h1>ESP32-S3-Touch-AMOLED-1.75</h1>
  <p><strong>配备 1.75 英寸 466 × 466 QSPI AMOLED 圆形触摸屏的 ESP32-S3 开发板</strong></p>
  <p><a href="README.md">English</a> | <strong>简体中文</strong></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/actions/workflows/build.yml"><img alt="构建" src="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/releases/latest"><img alt="最新版本" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-S3-Touch-AMOLED-1.75"></a>
    <a href="LICENSE"><img alt="许可证" src="https://img.shields.io/github/license/waveshareteam/ESP32-S3-Touch-AMOLED-1.75"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/product/esp32-s3-touch-amoled-1.75.htm">🛒 产品</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/releases/latest">📦 固件</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.net/ESP32-S3-Touch-AMOLED-1.75/">📖 文档</a>
  </p>
  <p><img src="docs/images/esp32-s3-touch-amoled-1.75.jpg" alt="ESP32-S3-Touch-AMOLED-1.75 开发板" width="500"></p>
</div>

---

## ✨ 概述

通过 ESP-IDF 和 Arduino 示例，可以在圆屏上查看传感器数据、测试触控和体验音频功能。
标准版（31261）与带外壳的 -B 版（31262）共用示例，-G 版（31264）另配 LC76G 卫星定位模块。

| 功能 | 器件与接口 |
| --- | --- |
| 主控 | ESP32-S3R8，支持 Wi-Fi 和低功耗蓝牙 |
| 存储 | 16 MB Flash，8 MB PSRAM |
| 显示 | 1.75 英寸 CO5300 QSPI AMOLED，466 × 466 |
| 触摸 | CST9217，I2C 双点电容触控 |
| 运动与时钟 | QMI8658 六轴惯性传感器、PCF85063 实时时钟 |
| 音频 | ES7210 双麦克风输入、ES8311 扬声器输出 |
| 电源与存储卡 | AXP2101、单线 SDMMC 接口的 microSD 卡 |
| 板级支持 | [waveshare/waveshare_boards 0.4.1](https://github.com/waveshareteam/waveshare_boards/tree/v0.4.1/boards/esp32_s3_touch_amoled_1_75)，选择非 C 版 `esp32_s3_touch_amoled_1_75` |

## 📦 快速开始

体验示例最快的方法是使用[最新版本](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/releases/latest)中打包好的可烧录固件。

1. 下载所需示例和框架版本对应的 `*-combined.zip`。
2. 解压后通过 `python -m pip install esptool` 安装 esptool。
3. 通过 USB 连接开发板。
4. 将 `PORT` 替换为开发板串口，在 Windows 运行 `flash_combined.bat PORT`，在 Linux 运行 `./flash_combined.sh PORT`。
5. 如果开发板未自动重启，请手动复位。

如需恢复出厂演示，请在 [`firmware`](firmware/) 目录下载文件名带 `FactoryOnly` 的文件。

另见[出厂源码和 SD 卡素材](examples/factory/README_ZH.md)。各发布版本包含的示例与框架版本以对应标签的说明为准。

## 🧪 示例

### ESP-IDF

| 示例 | 主要功能 |
| --- | --- |
| [01_AXP2101](examples/esp-idf/01_AXP2101/README_ZH.md) | 电源管理、充电与电池遥测 |
| [02_lvgl_demo_v9](examples/esp-idf/02_lvgl_demo_v9/README_ZH.md) | LVGL 9 显示性能测试 |
| [03_esp-brookesia](examples/esp-idf/03_esp-brookesia/README_ZH.md) | ESP-Brookesia 手机风格应用界面 |
| [04_Immersive_block](examples/esp-idf/04_Immersive_block/README_ZH.md) | 倾斜开发板控制图形移动 |
| [05_Spec_Analyzer](examples/esp-idf/05_Spec_Analyzer/README_ZH.md) | 麦克风 FFT 频谱分析 |

### Arduino

| 示例 | 主要功能 |
| --- | --- |
| [01_HelloWorld](examples/arduino/examples/01_HelloWorld/README_ZH.md) | 显示初始化与文字输出 |
| [02_GFX_AsciiTable](examples/arduino/examples/02_GFX_AsciiTable/README_ZH.md) | GFX 文字与字符渲染 |
| [03_LVGL_PCF85063_simpleTime](examples/arduino/examples/03_LVGL_PCF85063_simpleTime/README_ZH.md) | LVGL 实时时钟界面 |
| [04_LVGL_QMI8658_ui](examples/arduino/examples/04_LVGL_QMI8658_ui/README_ZH.md) | 三轴加速度曲线 |
| [05_LVGL_AXP2101_ADC_Data](examples/arduino/examples/05_LVGL_AXP2101_ADC_Data/README_ZH.md) | 联网后显示电源和电池数据 |
| [06_LVGL_Widgets](examples/arduino/examples/06_LVGL_Widgets/README_ZH.md) | LVGL 音乐界面、触摸与 IMU 集成 |
| [07_LVGL_SD_Test](examples/arduino/examples/07_LVGL_SD_Test/README_ZH.md) | LVGL 应用中的 microSD 访问 |
| [08_ES8311](examples/arduino/examples/08_ES8311/README_ZH.md) | ES8311 音频输出与 LVGL 界面 |
| [09_LC76G_I2C](examples/arduino/examples/09_LC76G_I2C/README_ZH.md) | 兼容硬件上的 LC76G I2C GNSS |
| [10_Touch_CST9217](examples/arduino/examples/10_Touch_CST9217/README_ZH.md) | 中断驱动的单点、双点原始触摸诊断 |

草图使用的库随仓库提供，位于 [`examples/arduino/libraries`](examples/arduino/libraries/)。

## 🛠️ 开发环境

| 开发框架 | 版本 | 示例数 |
| --- | --- | ---: |
| ESP-IDF | `v6.1.1` | 5 |
| Arduino-ESP32 | `3.3.10` | 10 |

ESP-IDF 图形工程使用 LVGL 9，Arduino 草图使用随附的 LVGL 8 库。

## 📚 资料

- [原理图](hardware/schematic/)
- [硬件参考](docs/HARDWARE_REFERENCE_ZH.md)与[故障排查](docs/troubleshooting_ZH.md)
- [产品页](https://www.waveshare.com/product/esp32-s3-touch-amoled-1.75.htm)
- [Wiki](https://docs.waveshare.net/ESP32-S3-Touch-AMOLED-1.75/)

## 🤝 支持

- 如有产品使用、硬件或订单问题，请联系[微雪技术支持](https://docs.waveshare.net/ESP32-S3-Touch-AMOLED-1.75/Technical-Support/)。

## 📄 许可证

Apache License 2.0，详见 [LICENSE](LICENSE)。
