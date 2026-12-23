# 09_LC76G_I2C

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 I2C 读取 LC76G 卫星定位模块的 NMEA 语句。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.75 开发板。 使用 -G 版，或外接兼容的 LC76G 接收器及天线。

## 怎么运行

安装 Arduino-ESP32 3.3.10，将项目文件夹设为 [examples/arduino](../../)。打开 `09_LC76G_I2C.ino`，按下表设置「工具」菜单后上传。

| 工具菜单 | 取值 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

打开 115200 波特率的串口监视器即可查看收到的语句。

## 常见问题

若无法定位，请检查接收器和天线。标准版与 -B 版未板载 LC76G。
