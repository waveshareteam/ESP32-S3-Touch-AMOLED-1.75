# 01_AXP2101

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Configure the AXP2101 power rails and charger, then poll for power events.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.75 development board. Connect a compatible battery to test charging.

## How to Run

Activate ESP-IDF v6.1.1 and run the following in this directory.

```bash
idf.py set-target esp32s3 build flash monitor
```

## Expected Result

The log lists the enabled rails and their voltages after PMU initialization.

## Troubleshooting

The example reports over serial. No display output is expected.
