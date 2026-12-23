# 03_LVGL_PCF85063_simpleTime

[English](README.md) | [简体中文](README_ZH.md)

## 功能

读取 PCF85063 实时时钟，用 LVGL 显示日期和时间。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。

## 怎么运行

安装 Arduino-ESP32 3.3.10，将项目文件夹设为 [examples/arduino](../../)。打开 `03_LVGL_PCF85063_simpleTime.ino`，按下表设置「工具」菜单后上传。

| 工具菜单 | 取值 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

屏幕和 115200 波特率的串口日志会同步更新时间。

## 常见问题

每次启动都会用 `setup()` 中的固定值设置时钟，请在上传前调整日期和时间。
