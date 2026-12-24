# Factory firmware

[English](README.md) | [简体中文](README_ZH.md)

Each 16 MiB file is a complete image for ESP32-S3-Touch-AMOLED-1.75. Install one image at offset `0x0`.

| File | Purpose | SHA-256 |
| --- | --- | --- |
| [ESP32-S3-Touch-AMOLED-1.75_FactoryOnly_20260824.bin](ESP32-S3-Touch-AMOLED-1.75_FactoryOnly_20260824.bin) | Restore the factory demo | `dfe97bc7c4257ce802da750e77eb855ac871872f42c048564b3dde3de0a887af` |
| [ESP32-S3-Touch-AMOLED-1.75_FactoryOnly_20260805.bin](ESP32-S3-Touch-AMOLED-1.75_FactoryOnly_20260805.bin) | Previous factory demo | `2b7e01ff1f37027385a3820e006f945464cfcee2a05954b3239cf75f250080b6` |

Back up your settings, connect the board and replace `PORT` with its serial port. Run these commands in this directory.

```bash
python -m pip install esptool
python -m esptool --chip esp32s3 --port PORT --baud 460800 write-flash 0x0 ESP32-S3-Touch-AMOLED-1.75_FactoryOnly_20260824.bin
```

The [factory source](../examples/factory/), [SD card samples](../examples/factory/SD-Card-Media-260805.zip) and [media guide](../examples/factory/MEDIA_GUIDE.md) are available separately. The offline preflight script checks the historical 20260805 image and its matching samples by default.
