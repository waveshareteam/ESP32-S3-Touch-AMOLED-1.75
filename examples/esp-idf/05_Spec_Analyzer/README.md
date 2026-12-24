# 05_Spec_Analyzer

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Mix the two ES7210 microphone channels and compute a 1024-point FFT for an LVGL 9 spectrum display.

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

Speak near the board and watch the 64 spectrum bars and peak markers change.

## Troubleshooting

If the graph stays still, check the serial log for codec initialization and I2S read errors.
