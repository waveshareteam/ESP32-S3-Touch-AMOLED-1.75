# 04_LVGL_QMI8658_ui

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Plot three axes of acceleration from the QMI8658 in LVGL.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.75 development board.

## How to Run

Install Arduino-ESP32 3.3.10 and set the sketchbook to [examples/arduino](../../). Open `04_LVGL_QMI8658_ui.ino`, select these **Tools** options and upload.

| Tools | Value |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

Tilt the board to change the three traces. The serial monitor prints acceleration at 115200 baud.

## Troubleshooting

Initialization stops if the QMI8658 cannot be found. Check the serial log before restarting.
