# 出厂固件

[English](README.md) | [简体中文](README_ZH.md)

以下文件均为 ESP32-S3-Touch-AMOLED-1.75 的 16 MiB 完整镜像。请选择一个文件，从 `0x0` 烧录。

| 文件 | 用途 | SHA-256 |
| --- | --- | --- |
| [ESP32-S3-Touch-AMOLED-1.75_FactoryOnly_20260824.bin](ESP32-S3-Touch-AMOLED-1.75_FactoryOnly_20260824.bin) | 恢复出厂演示 | `dfe97bc7c4257ce802da750e77eb855ac871872f42c048564b3dde3de0a887af` |
| [ESP32-S3-Touch-AMOLED-1.75_FactoryOnly_20260805.bin](ESP32-S3-Touch-AMOLED-1.75_FactoryOnly_20260805.bin) | 历史出厂演示 | `2b7e01ff1f37027385a3820e006f945464cfcee2a05954b3239cf75f250080b6` |

请备份设置并连接开发板，将 `PORT` 替换为实际串口，在本目录执行以下命令。

```bash
python -m pip install esptool
python -m esptool --chip esp32s3 --port PORT --baud 460800 write-flash 0x0 ESP32-S3-Touch-AMOLED-1.75_FactoryOnly_20260824.bin
```

另见[出厂源码](../examples/factory/README_ZH.md)、[SD 卡素材包](../examples/factory/SD-Card-Media-260805.zip)和[素材制作指南](../examples/factory/MEDIA_GUIDE_ZH.md)。离线预检脚本默认核对 20260805 历史镜像和配套素材。
