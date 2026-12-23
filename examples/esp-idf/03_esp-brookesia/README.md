# 03_esp-brookesia

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Start the ESP-Brookesia phone interface and its SquareLine app with LVGL 9.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.75 development board.

## How to Run

Activate ESP-IDF v6.1.1 and run the following in this directory.

```bash
idf.py set-target esp32s3 build flash monitor
```

## Expected Result

The launcher displays the app icon and a status bar clock. Tap the icon to open the demo.

## Troubleshooting

The clock uses system time. The demo does not synchronize it over the network.
