# 01_HelloWorld

[English](README.md) | [简体中文](README_ZH.md)

## 功能

使用 Arduino GFX 显示不同颜色和字号的文字。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。

## 怎么运行

安装 Arduino-ESP32 3.3.10，将项目文件夹设为 [examples/arduino](../../)。打开 `01_HelloWorld.ino`，按下表设置「工具」菜单后上传。

| 工具菜单 | 取值 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

首次显示 `Hello World!` 五秒后，每隔 200 毫秒绘制一次新文字。

## 常见问题

若屏幕一直空白，请在 115200 波特率的串口日志中查找 `gfx->begin() failed!`。
