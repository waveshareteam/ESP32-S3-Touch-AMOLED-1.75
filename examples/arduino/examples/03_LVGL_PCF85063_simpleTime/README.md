# 03_LVGL_PCF85063_simpleTime

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Read the PCF85063 real-time clock and display the date and time in LVGL.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.75 development board.

## How to Run

Install Arduino-ESP32 3.3.10 and set the sketchbook to [examples/arduino](../../). Open `03_LVGL_PCF85063_simpleTime.ino`, select these **Tools** options and upload.

| Tools | Value |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The time updates on the display and in the 115200 baud serial log.

## Troubleshooting

Every restart sets the RTC from the constants in `setup()`. Set those values before uploading.
