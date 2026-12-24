# 04_LVGL_QMI8658_ui

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 LVGL 绘制 QMI8658 的三轴加速度曲线。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。

## 怎么运行

安装 Arduino-ESP32 3.3.10，将项目文件夹设为 [examples/arduino](../../)。打开 `04_LVGL_QMI8658_ui.ino`，按下表设置「工具」菜单后上传。

| 工具菜单 | 取值 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

倾斜开发板时，三条曲线随之变化，串口以 115200 波特率输出加速度。

## 常见问题

找不到 QMI8658 时初始化会停止，请先查看串口日志再重启。
