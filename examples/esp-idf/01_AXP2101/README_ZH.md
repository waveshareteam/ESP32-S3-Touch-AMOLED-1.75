# 01_AXP2101

[English](README.md) | [简体中文](README_ZH.md)

## 功能

配置 AXP2101 的供电通道和充电参数，轮询电源事件。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。 测试充电时请接入配套电池。

## 怎么运行

激活 ESP-IDF v6.1.1，在本目录运行以下命令。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_75
idf.py set-target esp32s3 build flash monitor
```

## 预期现象

电源管理芯片初始化后，日志会列出各路供电的开关状态与电压。

## 常见问题

请通过串口查看结果，本示例不启动显示屏。
