# 06_LVGL_Widgets

[English](README.md) | [简体中文](README_ZH.md)

## 功能

运行 LVGL 音乐界面，使用 CST9217 触控操作。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。

## 怎么运行

安装 Arduino-ESP32 3.3.10，将项目文件夹设为 [examples/arduino](../../)。打开 `06_LVGL_Widgets.ino`，按下表设置「工具」菜单后上传。

| 工具菜单 | 取值 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

点击控件可操作播放器界面并查看动画。

## 常见问题

本示例演示交互界面，测试扬声器播放请使用 [08_ES8311](../08_ES8311/README_ZH.md)。
