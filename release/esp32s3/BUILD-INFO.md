# Prebuilt firmware — ESP32-S3 SuperMini + GKGD P2.5 64x64

Ready-to-flash binaries for the reference build documented in the main `README.md`
(section *Reference Build: ESP32-S3 SuperMini + 64x64 HUB75E*).
Everything here was built and verified on real hardware on 2026-12-15.

## Artifacts

| File | Flash offset | Size (bytes) | SHA-256 |
|:--|:--:|--:|:--|
| `bootloader.bin` | `0x0` | 15104 | `E01A2300DE23C8D601E9F2A37684B5DBC83AE37132D5A8833E23520AFD895F92` |
| `partitions.bin` | `0x8000` | 3072 | `0A8B5720E7B77FF11F1462458C3A509DEE79224E5279898F26D6A2E3AE0517B7` |
| `boot_app0.bin` | `0xE000` | 8192 | `F94C5D786A7A8FAB06AC5D10E33BF37711A6697636DC037559EA19CC410A17F0` |
| `firmware.bin` | `0x10000` | 939824 | `192A24EE9275232619C0BE99E8F3A190BCEA0BD87D4723580A9D235FCC236068` |

`firmware.bin` image header: `E9 05 02 2F` → DIO / 4 MB flash / 80 MHz.
Firmware version string: `1.4.4`, `CW_FW_NAME=CW_dev`, clockface `cw-cf-0x01`.

`boot_app0.bin` is not produced by this project; it is the stock Arduino OTA stub shipped with
the framework (`packages/framework-arduinoespressif32/tools/partitions/boot_app0.bin`) and is
included so the panel can be flashed in one shot from a clean checkout.

## Build environment

| Item | Value |
|:--|:--|
| Host | Windows 11, `PLATFORMIO_CORE_DIR=E:\platformio` |
| PlatformIO Core | `6.2.0` |
| Platform | `espressif32@6.9.0` |
| Framework | `framework-arduinoespressif32 3.20017.241212` (Arduino core 2.0.17) |
| Toolchain | `toolchain-xtensa-esp32s3` |
| Board | `esp32-s3-devkitc-1` → ESP32-S3FH4R2, 4 MB flash + 2 MB in-package PSRAM |
| Target | ESP32-S3 "SuperMini" module + GKGD M25-I P2.5 64x64 panel, 1/32 scan, HUB75E |
| Panel drivers | column `SM16259SJ`, row scan `TC7262K` |
| Flash layout | `min_spiffs.csv`, `board_upload.flash_size = 4MB`, `board_build.flash_mode = qio`, `board_build.f_flash = 80000000L` |
| Console | on-board USB-Serial-JTAG (`ARDUINO_USB_MODE=1`, `ARDUINO_USB_CDC_ON_BOOT=1`) |

## Build command

```bash
cd firmware
pio run -e esp32s3
```

The build needs `firmware/lib/cw-cf-0x01` linked to `firmware/clockfaces/cw-cf-0x01`
(`mklink /J` on Windows, `ln -s` on Linux/macOS) and a full
`git submodule update --init firmware/clockfaces`.

## Flash

Over the native USB port (no BOOT/RST dance required):

```bash
cd firmware
pio run -e esp32s3 -t upload
```

Or manually with esptool:

```bash
esptool.py --chip esp32s3 -p COM5 -b 460800 --before default_reset --after hard_reset \
  write_flash --flash_mode dio --flash_size 4MB --flash_freq 80m \
  0x0 bootloader.bin 0x8000 partitions.bin 0xE000 boot_app0.bin 0x10000 firmware.bin
```

## Required runtime settings after flashing

The binaries carry code, not settings — these live in NVS and must be set once
from the Settings page or via `POST /set?<key>=<value>`:

| Key | Value |
|:--|:--|
| `driver` | `2` (FM6126A) — `0` leaves the panel completely black |
| `swapBlueGreen` | `1` — this panel's HUB75E connector is RBG order |
| `i2cSpeed` | `8000000` |
| `E_pin` | `14` |
| `timeZone` | `Asia/Shanghai` |
| `ntpServer` | `ntp.aliyun.com` |
| `manualPosix` | `CST-8` |