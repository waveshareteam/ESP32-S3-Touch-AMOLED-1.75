# 05_Spec_Analyzer

[English](README.md) | [简体中文](README_ZH.md)

## 功能

混合 ES7210 的两路麦克风信号，进行 1024 点 FFT 并用 LVGL 9 绘制频谱。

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

对着板载麦克风说话，观察 64 条频谱柱和峰值标记的变化。

## 常见问题

若频谱停止变化，请检查串口日志中的编解码器初始化和 I2S 读取错误。
