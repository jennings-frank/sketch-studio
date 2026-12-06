# Pybox - Shrike-Fi Sketch Studio

A browser-based remote Python sketch runner and hardware/FPGA control IDE for **Shrike-Fi** (`ESP32-S3` + `FPGA`), served over Wi-Fi (`http://192.168.4.1`) from the board itself. Write, lint, save, and run pin-explicit Python sketches remotely without reflashing C++ for every experiment.

---

## Features

* **Remote Sketch Execution (Non-Blocking)**: Runs Python sketches inside a FreeRTOS task on the ESP32-S3 while keeping the WebSocket UI and **Stop** control responsive.
* **Multi-Sketch Tabs & LittleFS Storage**: Create multiple `.py` sketch tabs (`+ Sketch`), persist sketches to LittleFS flash (**Save** / `Ctrl+S`), reload saved files (**Load FS**), and download `.py` files (**Export Sketch**).
* **Pin-Explicit Hardware Control**: Configure `sda_pin`, `scl_pin`, GPIO pins, pull-ups, PWM, ADC, and FPGA registers directly inside Python sketches with clear `# CHANGE THIS` markers.
* **Interactive FPGA Register Strip**: Inspect live 8-bit registers `0x00..0x07` over SPI (with hex and binary hover tooltips), click a slot to select it, write values directly with **Poke**, refresh with **Read FPGA**, or stream updates with **Auto Poll**.
* **Live Editor & Debugging Aids**: Includes syntax highlighting, a symbol insertion bar, a resizable editor/console split, real-time lint feedback, line-highlighted runtime errors (`Line N`), an interactive `input()` prompt bar, and a **VARIABLES** state panel.
* **Built-in Sketch Library & Help Reference**: Includes ready-to-run sketches for GPIO, soft/hardware PWM, ADC, I2C scanning, OLED text/graphics/bar graphs, FPGA bitmasks/sequencers, and Wi-Fi/BLE, plus a built-in **Help** modal.

---

## Getting Started

### 1. Prepare Your Sketch Folder
Place your files in your sketch project folder:
* `pybox.ino` (main ESP32-S3 firmware and Python VM)
* `ui_html.h` (embedded Web UI)
* `bitstream.h` (your FPGA bitstream array, e.g. `shrike_picorv32_bin` and `shrike_picorv32_bin_len`)

### 2. Flash to Shrike-Fi (ArduinoDroid / ESP32-S3)
1. Connect your Shrike-Fi board via USB and open the project in **ArduinoDroid** (or your ESP32-S3 IDE).
2. Keep `#define ENABLE_BLE_STACK 0` at the top of `pybox.ino` for a compact firmware image that boots cleanly on standard partitions. *(If you switch to a **Huge APP** partition scheme and want BLE UART support, you can set `ENABLE_BLE_STACK` to `1`.)*
3. Compile and flash the firmware to the board.

### 3. Connect & Open the IDE
1. On your phone, tablet, or laptop, connect to the board's Wi-Fi hotspot:
   * **SSID**: `PYTHON-BOX`
   * **Password**: `12345678`
2. Open a web browser and go to:
   ```text
   [http://192.168.4.1](http://192.168.4.1)
