# 07_LVGL_SD_Test

[English](README.md) | [简体中文](README_ZH.md)

## 功能

以单线 SDMMC 模式挂载 microSD 卡，列出根目录内容。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。 启动前插入存有测试文件的 FAT 或 FAT32 格式 microSD 卡。

## 怎么运行

安装 Arduino-ESP32 3.3.10，将项目文件夹设为 [examples/arduino](../../)。打开 `07_LVGL_SD_Test.ino`，按下表设置「工具」菜单后上传。

| 工具菜单 | 取值 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

屏幕显示卡类型、容量和部分文件名，串口以 115200 波特率输出根目录条目。

## 常见问题

示例只扫描根目录，文件较多时屏幕只显示部分条目。
