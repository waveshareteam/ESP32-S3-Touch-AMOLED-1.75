# 10_Touch_CST9217

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过串口报告 CST9217 原始触摸坐标，屏幕和 LVGL 保持关闭。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。

## 怎么运行

安装 Arduino-ESP32 3.3.10，将项目文件夹设为 [examples/arduino](../../)。打开 `10_Touch_CST9217.ino`，按下表设置「工具」菜单后上传。

| 工具菜单 | 取值 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

用一根或两根手指触摸，串口以 115200 波特率输出触点数及各点的原始坐标。

## 常见问题

屏幕保持黑屏。原始坐标与 LVGL 示例中经过镜像处理的坐标可能不同。
