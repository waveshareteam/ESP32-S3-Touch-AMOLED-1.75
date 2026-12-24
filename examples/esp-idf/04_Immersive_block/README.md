# 04_Immersive_block

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Use QMI8658 motion data to move shapes on an LVGL 9 canvas.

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

Keep the board level during startup. After calibration, tilt it to move the shapes.

## Troubleshooting

If the shapes drift at rest, restart on a stable, level surface and wait for calibration to finish.
