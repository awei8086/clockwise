![News GIF](https://github.com/jnthas/clockwise/raw/gh-pages/static/images/news.gif) **[Latest version 1.4.4 released!](https://github.com/jnthas/clockwise/releases/tag/v1.4.4)** | [See full change log](https://github.com/jnthas/clockwise/blob/main/CHANGELOG.md#144---2026-10-05)

![Clockwise Logo](https://github.com/jnthas/clockwise/blob/gh-pages/static/images/clockwise_logo.png "Clockwise Logo")

---

**Clockwise** is an open-source smart wall clock that you can easily build yourself.  
It only needs:

- 64x64 RGB LED Matrix (HUB75 or HUB75E)
- ESP32 dev board
- 5V 3A power supply
- Jumpers

To simplify assembly, you can also use the [**WiseShield-32 DIY PCB kit**](https://www.elecrow.com/clockwise-diy-kit.html) — created in partnership with Elecrow especially for Clockwise.

---

## Features

- Real-time clock with customizable themes ("Clockfaces")
- Web-based interface for configuration
- Open-source hardware and firmware
- Compatible with various PCBs or just simple wiring
- Community-driven

---

## Quick Start

### 1. Required Hardware

If you want to build it from scratch, you will need at least these components below. Follow the instructions on [Wiki]() to assemble it. 
- 64x64 RGB LED matrix (HUB75 or HUB75E)
- ESP32 Dev Board
- 5V 3A power supply
- Jumpers

Alternatively, we created a custom PCB that simplifies this process a lot. The kit includes not only the PCB but all components including sensors to make your clock smarter. Check the [WiseShield-32 PCB kit](https://www.elecrow.com/clockwise-diy-kit.html) out now!

### 2. Flash Firmware

- Go to: [https://clockwise.page](https://clockwise.page)
- Follow the on-screen steps to flash Clockwise and configure WiFi

For detailed instructions:  
👉 [See Wiki: Getting Started](https://github.com/jnthas/clockwise/wiki/%F0%9F%9A%80-Getting-Started)

---

## Clockfaces Gallery

You can choose from many creative Clockfaces — or make your own:

Mario Bros | Words | World Map | Castlevania | Pacman | Pokedex | Canvas
:--:|:--:|:--:|:--:|:--:|:--:|:--:
[![](https://github.com/jnthas/cw-cf-0x01/blob/main/cf_0x01_thumb.jpg)](https://github.com/jnthas/cw-cf-0x01) | [![](https://github.com/jnthas/cw-cf-0x02/blob/main/cf_0x02_thumb.jpg)](https://github.com/jnthas/cw-cf-0x02) | [![](https://github.com/jnthas/cw-cf-0x03/blob/main/cf_0x03_thumb.jpg)](https://github.com/jnthas/cw-cf-0x03) | [![](https://github.com/jnthas/cw-cf-0x04/blob/main/cf_0x04_thumb.jpg)](https://github.com/jnthas/cw-cf-0x04) | [![](https://github.com/jnthas/cw-cf-0x05/blob/main/cf_0x05_thumb.jpg)](https://github.com/jnthas/cw-cf-0x05) | [![](https://github.com/jnthas/cw-cf-0x06/blob/main/cf_0x06_thumb.jpg)](https://github.com/jnthas/cw-cf-0x06) | [![](https://github.com/jnthas/cw-cf-0x07/raw/main/cf_0x07_thumb.jpg)](https://github.com/jnthas/cw-cf-0x07)

> Canvas is a special type of Clockface that is capable of rendering different themes described in a JSON file. More about **Canvas Clockface**: [Wiki page](https://github.com/jnthas/clockwise/wiki/Canvas-Clockface)

---

## How to Build

You can start developing and customizing Clockwise in two different ways:

1. **PlatformIO** — advanced usage for developers  
2. **ESP-IDF** — for full control  

👉 [Both are described in the Flashing section of the Wiki](https://github.com/jnthas/clockwise/wiki/%F0%9F%92%BE-Flashing-the-Firmware)

---

## Advanced Configuration

Clockwise offers a flexible set of options that you can adjust through its built-in Settings page:

* **WiFi settings** — easily update your network details without reflashing
* **Timezone & NTP server** — sync the clock accurately with automated NVS POSIX caching
* **Display brightness** — manual or smoothed automatic control (with optional LDR sensor)
* **Display rotation** — adjust orientation (0°, 90°, 180°, 270°) to match your setup
* **Clockface selection** — switch between installed Clockfaces or use Canvas themes
* **RGB order correction** — swap Blue/Green or Blue/Red pins to fix color mismatches
* **Hardware settings** — configure matrix shift driver (FM6124, etc.), I2S clock speed, and E-line pin
* **POSIX timezone string** — fine-tune timezone behavior or use offline overrides

👉 See the full guide here: [Advanced Configuration Wiki](https://github.com/jnthas/clockwise/wiki/%E2%9A%99%EF%B8%8F-Configuring-Clockwise)

---

## Reference Build: ESP32-S3 SuperMini + 64x64 HUB75E

A low-cost build based on the **ESP32-S3FH4R2 "SuperMini"** (4 MB flash + 2 MB in-package PSRAM) and a 1/32-scan **GKGD P2.5 64x64** panel (column drivers `SM16259SJ`, row scan `TC7262K`). Everything below is verified on real hardware.

### Wiring (`[env:esp32s3]` pin map)

| Panel (HUB75E) | ESP32-S3 GPIO | | Panel (HUB75E) | ESP32-S3 GPIO |
|:--|:--:|:-:|:--|:--:|
| R1 | 1 | | B2 | 6 |
| G1 | 2 | | A | 7 |
| B1 | 3 | | B | 8 |
| R2 | 4 | | C | 9 |
| G2 | 5 | | D | 10 |
| CLK | 11 | | E | 14 |
| LAT | 12 | | OE | 13 |

### Firmware configuration

`firmware/platformio.ini` ships an `[env:esp32s3]` target with `board = esp32-s3-devkitc-1`, `platform = espressif32@6.9.0`, `board_upload.flash_size = 4MB`, `board_build.partitions = min_spiffs.csv` and the console routed to the on-board USB port (`ARDUINO_USB_MODE=1`, `ARDUINO_USB_CDC_ON_BOOT=1`) — so flashing *and* serial logs both work over the native USB-Serial-JTAG, with no need to hold BOOT/RST.

```bash
cd firmware
pio run -e esp32s3 -t upload
```

> `firmware/lib/cw-cf-0x01` must link to `firmware/clockfaces/cw-cf-0x01` (symlink on Linux/macOS, `mklink /J` on Windows) for PlatformIO to find the Clockface sources.

### Runtime settings

After flashing, set these from the Settings page (or `POST /set?<key>=<value>`):

| Key | Value | Why |
|:--|:--|:--|
| `driver` | `2` (FM6126A) | With the default `0` (SHIFTREG) the panel stays completely black; the FM6126A register init sequence works for `SM16259SJ` |
| `swapBlueGreen` | `1` | This panels HUB75E connector is RBG order (pin 3 = blue data, pin 2 = green data); without it the blue sky renders bright green |
| `i2cSpeed` | `8000000` | Safe value for a 64x64 1/32-scan panel with a short ribbon |
| `E_pin` | `14` | Matches the wiring table above |
| `timeZone` | `Asia/Shanghai` | |
| `ntpServer` | `ntp.aliyun.com` | |
| `manualPosix` | `CST-8` | Skips the remote timezone lookup, which often fails on restricted networks |

---

## Community & Contributions

- Join the [Clock Club](https://github.com/jnthas/clock-club) to create your own Clockfaces
- Contributions and pull requests are welcome!  
👉 [Contributing Guide](https://github.com/jnthas/clockwise/wiki/%F0%9F%A4%9D-Contributing)

---

## License

Clockwise is released under the MIT License.
