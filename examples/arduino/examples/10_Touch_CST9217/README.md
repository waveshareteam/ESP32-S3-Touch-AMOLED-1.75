# 10_Touch_CST9217

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Report raw CST9217 touch coordinates over serial, without starting the display or LVGL.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.75 development board.

## How to Run

Install Arduino-ESP32 3.3.10 and set the sketchbook to [examples/arduino](../../). Open `10_Touch_CST9217.ino`, select these **Tools** options and upload.

| Tools | Value |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

Touch with one or two fingers. The 115200 baud log prints the point count and each pair of raw coordinates.

## Troubleshooting

The display stays dark. Raw coordinates can differ from the mirrored coordinates in the LVGL examples.
