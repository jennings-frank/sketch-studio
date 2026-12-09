# FPGA Sketch Studio

A browser-based remote Python sketch runner and hardware/FPGA control IDE for **Shrike-Fi** (`ESP32-S3` + `FPGA`), served over Wi-Fi (`http://192.168.4.1`) from the board itself. Write, lint, save, and run pin-explicit Python sketches remotely without reflashing C++ for every experiment.

![SS screenshot](ss1.png)
![SS screenshot](ss2.png)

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
   ```
3. Select a sketch from **-- Shrike-Fi Sketch Library --**, update any pin variables marked `# CHANGE THIS` to match your wiring, and click **Run Sketch** (or press `Ctrl+Enter`).

---

## Supported Python Language & Built-ins

* **Control Flow & Functions**: `if` / `elif` / `else`, `for ... in range(...)`, `for ... in list/tuple/set/dict`, `while`, `break`, `continue`, `pass`, `def fn(a, b):`, and `return`.
* **Operators**:
  * Arithmetic: `+`, `-`, `*`, `/`, `//`, `%`, `**`
  * Bitwise: `&`, `|`, `^`, `<<`, `>>`, `~`
  * Compound assignment: `+=`, `-=`, `*=`, `/=`, `&=`, `|=`, `^=`
  * Comparison & logical: `==`, `!=`, `<`, `<=`, `>`, `>=`, `in`, `and`, `or`, `not`
* **Strings & Formatting**: Single/double quotes, escape sequences (`\n`, `\t`), f-strings (`f"...{expr}..."`), `.upper()`, `.lower()`, `.strip()`, `.split()`, `.replace()`, `.startswith()`, `.endswith()`.
* **Collections**: Lists (`.append()`, `.pop()`, `.insert()`, `.clear()`), dicts, and sets.
* **Built-in Functions**: `print()`, `input()`, `len()`, `int()`, `float()`, `str()`, `bool()`, `abs()`, `round()`, `sum()`, `hex()`, `bin()`, `min()`, `max()`, `range()`.

---

## Shrike-Fi Hardware & Wireless API Reference

| API Call | What It Does |
| :--- | :--- |
| `gpio.read(pin, pullup=0)` | Reads digital state (`0` or `1`) on `pin`. Pass `1` for `pullup` to enable the internal pull-up resistor. |
| `gpio.write(pin, val)` | Drives `pin` `HIGH` (`1`) or `LOW` (`0`). |
| `pwm.write(pin, duty, freq=1000)` | Outputs hardware LEDC PWM on `pin` with 8-bit duty (`0..255`) and frequency in Hz. |
| `adc.read(pin)` | Reads an analog input value from an ADC-capable GPIO pin. |
| `i2c.scan(sda, scl)` | Initializes I2C on explicit `sda` and `scl` pins and returns a list of detected device addresses (decimal). |
| `oled.init(addr, sda, scl)` | Initializes the I2C OLED display (e.g. `0x3C`) on explicit `sda` and `scl` pins. |
| `oled.clear()` / `oled.show()` | Clears the 128x64 display buffer / flushes the buffer to the OLED over I2C. |
| `oled.text(txt, x, y)` | Draws text at pixel position `(x, y)`. |
| `oled.pixel(x, y, on=1)` | Sets or clears a single pixel at `(x, y)` in the OLED buffer. |
| `oled.rect(x, y, w, h, on=1)` | Draws a rectangle outline starting at `(x, y)` with width `w` and height `h`. |
| `sensor.temp_c()` | Reads the ESP32-S3 internal temperature sensor in degrees Celsius. |
| `sensor.read_pin(pin, pullup=0)` | Reads a digital sensor pin (`0` or `1`) with optional pull-up. |
| `fpga.poke(reg, val)` / `fpga.peek(reg)` | Writes or reads an 8-bit FPGA register (`0..15`) over SPI. |
| `fpga.set_bits(reg, mask)` / `fpga.clear_bits(reg, mask)` | Sets or clears specific bits in an FPGA register without overwriting other bits. |
| `fpga.write_regs(list, start_reg=0)` | Writes a list of byte values to consecutive FPGA registers starting at `start_reg`. |
| `fpga.sweep()` | Writes a test sweep pattern across FPGA registers `0..7`. |
| `wifi.ip()` / `wifi.clients()` / `wifi.scan()` | Returns the SoftAP IP address, connected station count, or a list of scanned Wi-Fi SSIDs. |
| `ble.init(name)` / `ble.connected()` | Initializes the BLE UART bridge (when enabled in `pybox.ino`) and checks client connection status. |
| `ble.send(msg)` / `ble.poll()` | Sends a string over BLE TX notify or reads buffered incoming BLE RX text. |
| `time.sleep(s)` / `time.sleep_ms(ms)` / `time.ticks_ms()` | Interruptible delays (in seconds or milliseconds) and uptime in milliseconds. |
| `random.randint(lo, hi)` | Returns a random integer from `lo` to `hi` inclusive. |
| `math.sqrt(x)` / `math.sin(x)` / `math.cos(x)` | Square root and sine/cosine (in radians). |

---

## Building, Running & Debugging Workflow

1. **Configure Pins Explicitly**: Always set your wiring variables (`sda_pin`, `scl_pin`, `led_pin`, `btn_pin`, `adc_pin`, etc.) in Python rather than assuming default pins.
2. **Check Lint Before Running**: Watch the lint bar below the editor for 4-space indentation, colons after `if`/`elif`/`else`/`for`/`while`/`def`, and balanced quotes or brackets.
3. **Run & Inspect**: Click **Run Sketch**, watch live output in **SKETCH CONSOLE / OUTPUT**, provide responses in the input bar when `input()` is called, and inspect top-level values in **VARIABLES**.
4. **Stop Long Loops**: Click **Stop** to interrupt loops or delays cleanly.
5. **Trace Errors & Hardware States**:
   * Runtime errors print `Line N: ...` in red and highlight line `N` in the editor.
   * Use `print(f"...")`, `hex(val)`, and `bin(val)` to inspect variables and FPGA bitmasks.
   * Use **Read FPGA**, **Auto Poll**, and **Poke** in the FPGA strip to verify hardware register behavior directly.
   * If no hotspot appears after flashing, check serial output at `115200` baud for image/partition size or reset messages.
