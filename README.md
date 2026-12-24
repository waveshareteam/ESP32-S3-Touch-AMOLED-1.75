<div align="center">
  <h1>ESP32-S3-Touch-AMOLED-1.75</h1>
  <p><strong>ESP32-S3 development board with a 1.75-inch 466 × 466 QSPI AMOLED touch display</strong></p>
  <p><strong>English</strong> | <a href="README_ZH.md">简体中文</a></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/actions/workflows/build.yml"><img alt="Build" src="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/releases/latest"><img alt="Latest Release" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-S3-Touch-AMOLED-1.75"></a>
    <a href="LICENSE"><img alt="License" src="https://img.shields.io/github/license/waveshareteam/ESP32-S3-Touch-AMOLED-1.75"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/product/esp32-s3-touch-amoled-1.75.htm">🛒 Product</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/releases/latest">📦 Firmware</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.75">📖 Documentation</a>
  </p>
  <p><img src="docs/images/esp32-s3-touch-amoled-1.75.jpg" alt="ESP32-S3-Touch-AMOLED-1.75 development board" width="500"></p>
</div>

---

## ✨ Overview

Try the round display, motion sensor and audio hardware with the ESP-IDF and Arduino examples.
The standard board (31261) and enclosed -B version (31262) share the same examples. The -G version (31264) adds an LC76G GNSS receiver.

| Feature | Device / interface |
| --- | --- |
| MCU | ESP32-S3R8 with Wi-Fi and Bluetooth LE |
| Memory | 16 MB Flash, 8 MB PSRAM |
| Display | 1.75-inch CO5300 QSPI AMOLED, 466 × 466 |
| Touch | CST9217, two-point capacitive touch over I2C |
| Motion and time | QMI8658 six-axis IMU, PCF85063 RTC |
| Audio | ES7210 dual microphones, ES8311 speaker output |
| Power and storage | AXP2101, microSD over one-bit SDMMC |
| Board support | [waveshare/waveshare_boards 0.4.1](https://github.com/waveshareteam/waveshare_boards/tree/v0.4.1/boards/esp32_s3_touch_amoled_1_75), select `esp32_s3_touch_amoled_1_75` (non-C) |

## 📦 Quick Start

The fastest way to try an example is a ready-to-flash package from the
[latest release](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/releases/latest).

1. Download the `*-combined.zip` package for the example and framework version you need.
2. Extract the archive and install esptool with `python -m pip install esptool`.
3. Connect the board over USB.
4. Replace `PORT` with the board’s port and run `flash_combined.bat PORT` on Windows or `./flash_combined.sh PORT` on Linux.
5. Reset the board if it does not restart automatically.

To restore the out-of-box demo, download the file whose name contains `FactoryOnly` from the [`firmware`](firmware/) folder.

[Factory source and SD card samples](examples/factory/) are available separately. Release packages cover the examples and framework versions listed for each tag.

## 🧪 Examples

### ESP-IDF

| Example | Main feature |
| --- | --- |
| [01_AXP2101](examples/esp-idf/01_AXP2101/) | Power management, charging, and battery telemetry |
| [02_lvgl_demo_v9](examples/esp-idf/02_lvgl_demo_v9/) | LVGL 9 display benchmark |
| [03_esp-brookesia](examples/esp-idf/03_esp-brookesia/) | ESP-Brookesia phone-style application UI |
| [04_Immersive_block](examples/esp-idf/04_Immersive_block/) | Motion-controlled falling-block demo |
| [05_Spec_Analyzer](examples/esp-idf/05_Spec_Analyzer/) | Microphone FFT spectrum analyzer |

### Arduino

| Example | Main feature |
| --- | --- |
| [01_HelloWorld](examples/arduino/examples/01_HelloWorld/) | Display bring-up and text output |
| [02_GFX_AsciiTable](examples/arduino/examples/02_GFX_AsciiTable/) | GFX text and character rendering |
| [03_LVGL_PCF85063_simpleTime](examples/arduino/examples/03_LVGL_PCF85063_simpleTime/) | LVGL real-time clock interface |
| [04_LVGL_QMI8658_ui](examples/arduino/examples/04_LVGL_QMI8658_ui/) | Three-axis acceleration chart |
| [05_LVGL_AXP2101_ADC_Data](examples/arduino/examples/05_LVGL_AXP2101_ADC_Data/) | Power and battery readings after Wi-Fi connects |
| [06_LVGL_Widgets](examples/arduino/examples/06_LVGL_Widgets/) | LVGL music UI, touch input, and IMU integration |
| [07_LVGL_SD_Test](examples/arduino/examples/07_LVGL_SD_Test/) | microSD access through an LVGL application |
| [08_ES8311](examples/arduino/examples/08_ES8311/) | ES8311 audio output and LVGL interface |
| [09_LC76G_I2C](examples/arduino/examples/09_LC76G_I2C/) | LC76G GNSS over I2C on compatible hardware |
| [10_Touch_CST9217](examples/arduino/examples/10_Touch_CST9217/) | Raw interrupt-driven single- and two-point touch diagnostics |

Libraries used by the sketches are bundled in [`examples/arduino/libraries`](examples/arduino/libraries/).

## 🛠️ Development Environment

| Framework | Version | Examples |
| --- | --- | ---: |
| ESP-IDF | `v6.1.1` | 5 |
| Arduino-ESP32 | `3.3.10` | 10 |

The display projects use LVGL 9 on ESP-IDF. Arduino sketches use the bundled LVGL 8 library.

## 📚 Resources

- [Schematic](hardware/schematic/)
- [Hardware reference](docs/HARDWARE_REFERENCE.md) and [troubleshooting](docs/troubleshooting.md)
- [Product page](https://www.waveshare.com/product/esp32-s3-touch-amoled-1.75.htm)
- [Wiki](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.75)

## 🤝 Support

- For example or repository problems, [open an issue](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/issues/new/choose).
- For hardware or order questions, contact [Waveshare support](https://service.waveshare.com/).

## 📄 License

Apache License 2.0. See [LICENSE](LICENSE).
