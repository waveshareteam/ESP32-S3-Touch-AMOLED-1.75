# 02_GFX_AsciiTable

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Draw a character table on the CO5300 display.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.75 development board.

## How to Run

Install Arduino-ESP32 3.3.10 and set the sketchbook to [examples/arduino](../../). Open `02_GFX_AsciiTable.ino`, select these **Tools** options and upload.

| Tools | Value |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

White characters appear on a black background with green and blue hexadecimal indices.

## Troubleshooting

The sketch draws the table once. Reset the board to draw it again.
