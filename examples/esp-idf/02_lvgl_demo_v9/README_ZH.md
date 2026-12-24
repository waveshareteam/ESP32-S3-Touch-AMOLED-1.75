# 02_lvgl_demo_v9

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在圆形 AMOLED 屏幕上运行 LVGL 9 基准测试。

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

屏幕依次展示多组图形渲染测试。

## 常见问题

工程使用 LVGL 9.4。如改过默认配置，请确认已启用基准测试。
