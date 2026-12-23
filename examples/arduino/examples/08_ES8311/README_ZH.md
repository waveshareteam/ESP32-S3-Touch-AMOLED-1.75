# 08_ES8311

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 ES8311 播放内置 PCM 音频，同时运行 LVGL 控件演示。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。 请连接配套扬声器。

## 怎么运行

安装 Arduino-ESP32 3.3.10，将项目文件夹设为 [examples/arduino](../../)。打开 `08_ES8311.ino`，按下表设置「工具」菜单后上传。

| 工具菜单 | 取值 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

扬声器循环播放音频，屏幕上的控件可响应触摸。

## 常见问题

如果屏幕正常但扬声器无声，请在 115200 波特率的串口日志中检查 I2S 和 ES8311 初始化错误。
