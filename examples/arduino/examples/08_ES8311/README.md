# 08_ES8311

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Play the bundled PCM sample through the ES8311 while running the LVGL widgets demo.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.75 development board. Connect a compatible speaker to the board.

## How to Run

Install Arduino-ESP32 3.3.10 and set the sketchbook to [examples/arduino](../../). Open `08_ES8311.ino`, select these **Tools** options and upload.

| Tools | Value |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The sample loops through the speaker while the touch interface remains active.

## Troubleshooting

If the display works but the speaker is silent, check the 115200 baud log for I2S or ES8311 initialization errors.
