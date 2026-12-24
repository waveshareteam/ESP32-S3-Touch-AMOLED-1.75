# 05_LVGL_AXP2101_ADC_Data

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Read AXP2101 power measurements and display the charging state in LVGL.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.75 development board. A 2.4 GHz Wi-Fi network is required. A battery is optional.

## How to Run

Install Arduino-ESP32 3.3.10 and set the sketchbook to [examples/arduino](../../). Open `05_LVGL_AXP2101_ADC_Data.ino`, select these **Tools** options and upload.

| Tools | Value |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The display shows temperature, supply voltages and charging state. A connected battery adds a percentage reading.

## Troubleshooting

Set the station and access point credentials locally before uploading. The sketch waits for a Wi-Fi connection before starting the display.
