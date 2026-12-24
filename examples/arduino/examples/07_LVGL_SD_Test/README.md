# 07_LVGL_SD_Test

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Mount a microSD card in one-bit SDMMC mode and list its root directory.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.75 development board. Insert a FAT or FAT32 microSD card with sample files before startup.

## How to Run

Install Arduino-ESP32 3.3.10 and set the sketchbook to [examples/arduino](../../). Open `07_LVGL_SD_Test.ino`, select these **Tools** options and upload.

| Tools | Value |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The display shows card type, capacity and a short file list. The serial log lists root entries at 115200 baud.

## Troubleshooting

Only the root directory is scanned. Long lists are truncated on screen.
