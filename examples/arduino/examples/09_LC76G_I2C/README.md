# 09_LC76G_I2C

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Read NMEA sentences from the LC76G GNSS receiver over I2C.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.75 development board. Use the -G variant or connect a compatible LC76G receiver and antenna.

## How to Run

Install Arduino-ESP32 3.3.10 and set the sketchbook to [examples/arduino](../../). Open `09_LC76G_I2C.ino`, select these **Tools** options and upload.

| Tools | Value |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

Open the serial monitor at 115200 baud to see the received sentences.

## Troubleshooting

Check the receiver and antenna if there is no fix. The standard and -B versions have no onboard LC76G.
