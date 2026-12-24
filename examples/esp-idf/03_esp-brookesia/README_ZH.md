# 03_esp-brookesia

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 LVGL 9 启动 ESP-Brookesia 手机界面和 SquareLine 应用。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。

## 怎么运行

激活 ESP-IDF v6.1.1，在本目录运行以下命令。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_75
idf.py set-target esp32s3 build flash monitor
```

## 预期现象

启动器显示应用图标和状态栏时钟，点击图标可打开演示。

## 常见问题

时钟读取系统时间，示例不会自动联网校时。
