# 02_lvgl_demo_v9

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Run the LVGL 9 benchmark on the round AMOLED display.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.75 development board.

## How to Run

Activate ESP-IDF v6.1.1 and run the following in this directory.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_75
idf.py set-target esp32s3 build flash monitor
```

## Expected Result

The display cycles through a series of rendering tests.

## Troubleshooting

Use the project’s LVGL 9.4 dependency and enable the benchmark in the LVGL configuration if you changed the defaults.
