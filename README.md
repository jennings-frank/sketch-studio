# Sketch Studio

A browser-based remote Python sketch runner and hardware/FPGA control IDE served over Wi-Fi (`http://192.168.4.1`) from an MCU + FPGA board (such as **Shrike-Fi** with `ESP32-S3` + `Renesas ForgeFPGA` / `PicoRV32`). Write, lint, save, upload, and run pin-explicit Python sketches remotely without reflashing C++ for every experiment.

![SS screenshot](ss1.png)
![SS screenshot](ss2.png)

---

## Features

* **Remote Sketch Execution (Non-Blocking)**: Runs Python sketches inside a FreeRTOS task on the MCU while keeping the WebSocket UI and **Stop** control responsive.
* **Maker Agent & Step Chaining**: Generate Python sketches from plain-English prompts (including `then` step chains), category preset dropdowns, and pin/parameter slots (`OUT`, `IN`, `AUX`, `SDA`, `SCL`, `DUTY`, `CNT`), with one-click **Build Sketch** or **Build & Run**.
* **Multi-Sketch Tabs & LittleFS File Manager**: Create multiple `.py` sketch tabs (`+ Sketch`), persist sketches to LittleFS flash (**Save** / `Ctrl+S`), reload saved files (**Load FS**), download `.py` files (**Export Sketch**), and upload small helper/data files (`max 64 KB` per file while enforcing a `64 KB` free flash headroom).
* **Protected Core Files**: Core system files (`main.py`, `bitstream.bin`, `index.html`) are protected from accidental deletion or overwrite in the UI and firmware.
* **Board Monitor & PicoRV32 SPI Word Loader**: Inspect live MCU and hardware telemetry (free heap, largest contiguous block, PSRAM status, CPU clock, chip temperature, last reset reason & SDK, firmware partition & flash speed, LittleFS usage, uptime & VM state, Wi-Fi mode/channel/RSSI/clients, FPGA bitstream status, and I2C OLED status) with threshold-based warning/critical card highlights, optional auto-polling, and a 32-bit RV32I hex word SPI streamer with instruction presets and explanations.
* **Resizable Workspace & Debugging Aids**: Includes syntax highlighting, a symbol insertion bar, draggable horizontal and vertical split resizers, real-time lint feedback, line-highlighted runtime errors (`Line N`), an interactive `input()` prompt bar, **Copy Code** / **Copy Output** actions, and a **VARIABLES** state panel.
* **Built-in Sketch Library**: Includes ready-to-run sketches for quick hardware checks, Wi-Fi STA/AP/scan, plain `http://` GET/POST + `json.get` / `json.post`, IR 38 kHz pulse frames, GPIO/PWM/buzzers, sensors/ADC/I2C/OLED bar graphs, and algorithms.

---

## Getting Started

### 1. Prepare Your Sketch Folder
Place your files in your sketch project folder:
* `pybox.ino` (main ESP32-S3 firmware, HTTP/WebSocket server, LittleFS manager, SPI loader, and Python VM)
* `ui_html.h` (embedded browser UI)
* Optional `/bitstream.bin` on LittleFS (or external/PicoRV32 bitstream)

### 2. Flash to Board (ArduinoDroid / ESP32-S3)
1. Connect your board via USB and open the project in **ArduinoDroid** (or your ESP32-S3 IDE).
2. Keep `#define ENABLE_BLE_STACK 0` at the top of `pybox.ino` (if defined in your build) for a compact firmware image that boots cleanly on standard partitions.
3. Compile and flash the firmware to the board.

### 3. Connect & Open the IDE
1. On your phone, tablet, or laptop, connect to the board's Wi-Fi hotspot:
   * **SSID**: `PYTHON-BOX`
   * **Password**: `12345678`
2. Open a web browser and go to:
   ```text
   [http://192.168.4.1](http://192.168.4.1)
