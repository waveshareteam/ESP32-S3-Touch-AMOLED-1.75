# 05_LVGL_AXP2101_ADC_Data

[English](README.md) | [简体中文](README_ZH.md)

## 功能

读取 AXP2101 电源数据，用 LVGL 显示充电状态。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。 需有 2.4 GHz Wi-Fi 网络，电池可选。

## 怎么运行

安装 Arduino-ESP32 3.3.10，将项目文件夹设为 [examples/arduino](../../)。打开 `05_LVGL_AXP2101_ADC_Data.ino`，按下表设置「工具」菜单后上传。

| 工具菜单 | 取值 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

屏幕显示温度、供电电压和充电状态，接入电池后还会显示电量百分比。

## 常见问题

上传前请在本地设置联网和热点凭据。草图会等待 Wi-Fi 连接成功后再初始化屏幕。
