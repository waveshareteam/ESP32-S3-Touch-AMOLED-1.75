# Brookesia factory firmware

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

The LVGL 9 launcher includes [13 apps](APPLICATIONS.md) for touch, motion, audio, storage, voice chat and board diagnostics.

## Hardware Required

Use the ESP32-S3-Touch-AMOLED-1.75 with a speaker for playback and a FAT/FAT32 microSD card for media and recordings. AIChats requires Wi-Fi and service activation.

## How to Run

To restore the demo, use the [tested factory image](../../firmware/README.md). The source targets ESP-IDF v6.1.1 and shares the Brookesia core and SquareLine app with [example 03](../esp-idf/03_esp-brookesia/).

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_75
idf.py set-target esp32s3 build
```

## Expected Result

After startup the launcher shows four icons per page, with battery and Wi-Fi indicators above them.

## Troubleshooting

If media is missing, check the [card layout and formats](MEDIA_GUIDE.md) and rescan the card in Settings. See the [validation checklist](HARDWARE_VALIDATION.md) for tests using the [sample files](SD-Card-Media-260805.zip).
