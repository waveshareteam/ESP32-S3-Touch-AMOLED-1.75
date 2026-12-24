# Brookesia 出厂固件

[English](README.md) | [简体中文](README_ZH.md)

## 功能

LVGL 9 启动器提供 [13 个应用](APPLICATIONS_ZH.md)，可体验触控、体感、音频、存储、语音对话和板载器件检测。

## 硬件需求

使用 ESP32-S3-Touch-AMOLED-1.75，播放声音需外接扬声器，媒体和录音需 FAT 或 FAT32 格式的 microSD 卡。AIChats 还需要连接 Wi-Fi 并激活服务。

## 怎么运行

恢复演示请使用[实测出厂镜像](../../firmware/README_ZH.md)。源码以 ESP-IDF v6.1.1 为构建目标，与[示例 03](../esp-idf/03_esp-brookesia/README_ZH.md) 共用 Brookesia 核心和 SquareLine 应用。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_75
idf.py set-target esp32s3 build
```

## 预期现象

启动器每页显示四个应用图标，上方显示电池和 Wi-Fi 状态。

## 常见问题

找不到媒体时，请核对[目录和格式](MEDIA_GUIDE_ZH.md)，并在设置中重新扫描存储卡。可配合[示例素材](SD-Card-Media-260805.zip)按[验收清单](HARDWARE_VALIDATION_ZH.md)逐项测试。
