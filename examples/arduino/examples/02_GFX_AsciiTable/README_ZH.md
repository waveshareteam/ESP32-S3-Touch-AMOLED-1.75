# 02_GFX_AsciiTable

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 CO5300 屏幕上绘制字符表。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。

## 怎么运行

安装 Arduino-ESP32 3.3.10，将项目文件夹设为 [examples/arduino](../../)。打开 `02_GFX_AsciiTable.ino`，按下表设置「工具」菜单后上传。

| 工具菜单 | 取值 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

屏幕显示黑底白字，绿色和蓝色的十六进制数字标出行列。

## 常见问题

草图只绘制一次，复位后会重新绘制。
