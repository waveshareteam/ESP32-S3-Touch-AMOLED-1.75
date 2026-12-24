# 04_Immersive_block

[English](README.md) | [简体中文](README_ZH.md)

## 功能

使用 QMI8658 的运动数据控制 LVGL 9 界面中的图形。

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

启动时保持开发板水平，校准后倾斜开发板即可移动图形。

## 常见问题

若静止时图形仍明显漂移，请将开发板平放在稳定的台面上，重启并等待校准完成。
