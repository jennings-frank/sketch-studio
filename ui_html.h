#pragma once
#include <pgmspace.h>

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
  <title>PYTHON-BOX IDE // Shrike-Fi</title>
  <style>
    :root {
      --bg: #0d1117;
      --panel: #161b22;
      --panel2: #21262d;
      --border: #30363d;
      --fg: #e6edf3;
      --muted: #8b949e;
      --accent: #58a6ff;
      --line-hl: rgba(88, 166, 255, 0.08);
      --err-bg: rgba(248, 81, 73, 0.24);
      --kw: #ff7b72;
      --bi: #79c0ff;
      --hw: #d2a8ff;
      --str: #a5d6ff;
      --num: #79c0ff;
      --com: #8b949e;
    }
    * { box-sizing: border-box; }
    body {
      margin: 0; height: 100dvh;
      background: var(--bg); color: var(--fg);
      font-family: 'JetBrains Mono', 'Fira Code', 'Cascadia Code', 'Courier New', monospace;
      -webkit-font-smoothing: antialiased;
      -moz-osx-font-smoothing: grayscale;
      display: flex; flex-direction: column; overflow: hidden;
    }
    #toolbar {
      flex-shrink: 0; background: var(--panel); border-bottom: 1px solid var(--border);
      padding: 6px 10px; display: flex; justify-content: space-between;
      align-items: center; gap: 6px; flex-wrap: wrap;
    }
    .brand { display: flex; align-items: center; gap: 6px; font-size: 13px; font-weight: 700; color: #f0f6fc; }
    .badge {
      font-size: 10px; padding: 2px 6px; border-radius: 999px;
      background: var(--panel2); color: var(--accent); border: 1px solid var(--border); font-weight: 700;
    }
    .btn {
      background: var(--panel2); color: var(--fg); border: 1px solid var(--border);
      border-radius: 5px; padding: 4px 8px; font-family: inherit;
      font-size: 11px; font-weight: 700; cursor: pointer;
    }
    .btn:hover { border-color: #58a6ff; background: #262c36; }
    .btn-run { background: #238636; color: #ffffff; border-color: #2ea043; }
    .btn-run:hover { background: #2ea043; }
    .btn-stop { background: #da3633; color: #ffffff; border-color: #f85149; }
    .btn-stop:hover { background: #f85149; }
    select {
      background: var(--bg); color: var(--fg); border: 1px solid var(--border);
      border-radius: 5px; padding: 4px 6px; font-family: inherit; font-size: 11px; font-weight: 700;
      max-width: 235px;
    }
    #tabbar {
      flex-shrink: 0; background: var(--panel); border-bottom: 1px solid var(--border);
      padding: 3px 10px; display: flex; align-items: center; gap: 4px; overflow-x: auto;
    }
    .tab {
      background: var(--bg); color: var(--muted); border: 1px solid var(--border);
      border-radius: 5px 5px 0 0; padding: 3px 9px; font-size: 11px; font-weight: 700;
      cursor: pointer; display: inline-flex; align-items: center; gap: 6px; white-space: nowrap;
    }
    .tab.active { background: var(--panel2); color: #f0f6fc; border-bottom-color: var(--panel2); }
    .tab-x { color: var(--muted); font-weight: 700; }
    .tab-x:hover { color: #f85149; }

    #workspace {
      flex: 1; min-height: 0; display: flex; flex-direction: column; gap: 4px; padding: 6px 8px;
    }
    #editor-card {
      height: 54%; min-height: 120px; display: flex; flex-direction: column;
      background: var(--bg); border: 1px solid var(--border); border-radius: 6px; overflow: hidden;
    }
    #split-resizer {
      flex-shrink: 0; height: 8px; cursor: row-resize;
      display: flex; align-items: center; justify-content: center;
      background: transparent; touch-action: none; user-select: none;
    }
    #split-resizer::before {
      content: ""; width: 56px; height: 3px; border-radius: 999px;
      background: var(--border); transition: background 0.15s;
    }
    #split-resizer:hover::before, #split-resizer.dragging::before {
      background: var(--accent);
    }

    #subbar {
      flex-shrink: 0; background: var(--panel); border-bottom: 1px solid var(--border);
      padding: 3px 10px; font-size: 11px; color: var(--muted); font-weight: 700;
      display: flex; justify-content: space-between; align-items: center; gap: 8px; flex-wrap: wrap;
    }
    #symbar {
      flex-shrink: 0; background: var(--panel); border-bottom: 1px solid var(--border);
      padding: 3px 8px; display: flex; gap: 4px; overflow-x: auto; align-items: center;
    }
    .sym-btn {
      background: var(--panel2); color: var(--fg); border: 1px solid var(--border);
      border-radius: 4px; padding: 2px 7px; font-family: inherit; font-size: 11px; font-weight: 700; cursor: pointer;
    }
    .sym-btn:hover { border-color: #58a6ff; }

    #editor-pane {
      flex: 1; min-height: 0; display: flex; position: relative; overflow: hidden;
    }
    #gutter {
      width: 48px; background: var(--panel); color: #6e7681;
      border-right: 1px solid var(--border); padding: 8px 6px 8px 2px;
      text-align: right; font-size: 14px; font-weight: 700; line-height: 1.48;
      overflow: hidden; white-space: pre; user-select: none;
    }
    #code-stack { flex: 1; position: relative; overflow: hidden; background: var(--bg); }
    #py-highlight, #py-code {
      position: absolute; inset: 0; margin: 0; padding: 8px 12px;
      font-family: 'JetBrains Mono', 'Fira Code', 'Cascadia Code', 'Courier New', monospace;
      font-size: 14px; font-weight: 700; line-height: 1.48; letter-spacing: 0.2px;
      white-space: pre; overflow: auto; border: none; outline: none;
      tab-size: 4; -webkit-font-smoothing: antialiased;
    }
    #py-highlight {
      color: var(--fg); pointer-events: none; z-index: 1;
      background: var(--bg);
    }
    #py-code {
      background: transparent; color: transparent; caret-color: var(--accent);
      resize: none; z-index: 2; user-select: text;
    }
    .line-box { display: inline-block; width: 100%; min-height: 1.48em; }
    .cur-line { background: var(--line-hl); }
    .lint-line { background: rgba(210, 153, 34, 0.16); outline: 1px solid #d29922; }
    .err-line { background: var(--err-bg); outline: 1px solid #f85149; }

    .tok-kw  { color: var(--kw); font-weight: 700; }
    .tok-bi  { color: var(--bi); font-weight: 700; }
    .tok-hw  { color: var(--hw); font-weight: 700; }
    .tok-str { color: var(--str); font-weight: 700; }
    .tok-num { color: var(--num); font-weight: 700; }
    .tok-com { color: var(--com); font-weight: 700; font-style: italic; }

    #lint-bar {
      flex-shrink: 0; background: var(--panel); border-top: 1px solid var(--border);
      padding: 4px 10px; font-size: 11px; font-weight: 700; color: #3fb950;
      max-height: 54px; overflow-y: auto; white-space: pre-wrap;
    }
    #lint-bar.has-issues { background: rgba(210, 153, 34, 0.12); color: #e3b341; border-top-color: #d29922; }

    #lower-pane {
      flex: 1; min-height: 110px; display: flex; flex-direction: column; gap: 6px; overflow: hidden;
    }
    #fpga-strip {
      flex-shrink: 0; background: var(--panel); border: 1px solid var(--border);
      border-radius: 6px; padding: 4px 10px; font-size: 11px; font-weight: 700;
      display: flex; justify-content: space-between; align-items: center; gap: 8px; flex-wrap: wrap;
    }
    .reg-grid { display: flex; gap: 6px; flex-wrap: wrap; align-items: center; }
    .reg-chip {
      background: var(--panel2); border: 1px solid var(--border);
      border-radius: 4px; padding: 1px 6px; font-size: 11px; font-weight: 700;
    }

    #bottom-split {
      flex: 1; min-height: 90px; display: flex; gap: 6px; overflow: hidden;
    }
    #console-card {
      flex: 1.6; min-width: 0; display: flex; flex-direction: column;
      background: var(--bg); border: 1px solid var(--border); border-radius: 6px; overflow: hidden;
    }
    #vars-card {
      flex: 0.85; min-width: 170px; max-width: 340px; display: flex; flex-direction: column;
      background: var(--bg); border: 1px solid var(--border); border-radius: 6px; overflow: hidden;
    }
    .pane-hdr {
      flex-shrink: 0; background: var(--panel); border-bottom: 1px solid var(--border);
      padding: 4px 10px; font-size: 11px; font-weight: 700;
      display: flex; justify-content: space-between; align-items: center;
    }
    #py-out, #vars-body {
      flex: 1; min-height: 0; overflow-y: auto; padding: 7px 10px;
      font-size: 12px; font-weight: 700; line-height: 1.42; white-space: pre-wrap; word-break: break-word;
    }
    #input-row {
      display: none; align-items: center; gap: 6px;
      border-top: 1px solid var(--border); padding: 5px 8px; background: var(--panel);
    }
    #py-stdin {
      flex: 1; background: var(--bg); color: var(--fg);
      border: 1px solid var(--border); border-radius: 5px;
      padding: 4px 8px; font-family: inherit; font-size: 12px; font-weight: 700; outline: none;
    }

    #modal-bg {
      display: none; position: fixed; inset: 0; background: rgba(0,0,0,0.72);
      z-index: 500; justify-content: center; align-items: center; padding: 12px;
    }
    #modal-box {
      background: var(--panel); color: var(--fg); border: 1px solid var(--border);
      border-radius: 8px; max-width: 540px; width: 100%; padding: 14px;
      box-shadow: 0 12px 32px rgba(0,0,0,0.65); max-height: 85dvh; overflow-y: auto;
    }
  </style>
</head>
<body>
  <div id="toolbar">
    <div style="display:flex; gap:5px; align-items:center; flex-wrap:wrap;">
      <div class="brand">
        <span>PYTHON-BOX</span>
        <span class="badge">SHRIKE-FI</span>
      </div>
      <button id="btn-run" class="btn btn-run" type="button" title="Ctrl+Enter">Run</button>
      <button id="btn-stop" class="btn btn-stop" type="button">Stop</button>
      <button id="btn-save" class="btn" type="button" title="Ctrl+S">Save</button>
      <button id="btn-load" class="btn" type="button">Load FS</button>
      <button id="btn-export" class="btn" type="button">Export .py</button>
      <button id="btn-clear" class="btn" type="button">Clear</button>
      <select id="samples">
        <option value="">-- Hardware &amp; Code Samples --</option>
        <optgroup label="GPIO &amp; Control">
          <option value="gpio_control_all">GPIO &amp; Control All</option>
          <option value="led_blink">LED Blink (GPIO21)</option>
          <option value="led_sos">LED Morse SOS</option>
          <option value="buzzer_active">Active Buzzer Alert</option>
          <option value="buzzer_tone">Passive Buzzer Tone</option>
        </optgroup>
        <optgroup label="OLED &amp; Sensors">
          <option value="oled_hello">OLED Write Text (I2C)</option>
          <option value="temp_oled">Temp Sensor -&gt; OLED</option>
          <option value="sensor_alert">Sensor + Buzzer + LED</option>
          <option value="btn_oled">Button Read -&gt; OLED</option>
        </optgroup>
        <optgroup label="FPGA &amp; Python">
          <option value="fpga_sweep">FPGA Register Sweep</option>
          <option value="fib">Fibonacci Recursion</option>
          <option value="fizz">FizzBuzz &amp; Lists</option>
          <option value="dict">Dicts &amp; Strings</option>
        </optgroup>
      </select>
      <button id="btn-challenges" class="btn" type="button">Challenges</button>
    </div>
    <div style="font-size:11px; color:var(--muted); font-weight:700;">
      <span id="run-stats">0ms</span> | <strong id="ws-status" style="color:#f85149;">LINK: DOWN</strong>
    </div>
  </div>

  <div id="tabbar"></div>

  <div id="workspace">
    <div id="editor-card">
      <div id="subbar">
        <span id="active-file-label">main.py</span>
        <span id="cursor-info">Ln 1, Col 1</span>
      </div>
      <div id="symbar">
        <button class="sym-btn" type="button" data-ins="    ">+Indent</button>
        <button class="sym-btn" type="button" id="btn-outdent">-Indent</button>
        <button class="sym-btn" type="button" data-ins=":">:</button>
        <button class="sym-btn" type="button" data-ins=" = ">=</button>
        <button class="sym-btn" type="button" data-ins="[]">[]</button>
        <button class="sym-btn" type="button" data-ins="()">()</button>
        <button class="sym-btn" type="button" data-ins="{}">{}</button>
        <button class="sym-btn" type="button" data-ins='""'>""</button>
      </div>
      <div id="editor-pane">
        <div id="gutter">1</div>
        <div id="code-stack">
          <pre id="py-highlight" aria-hidden="true"></pre>
          <textarea id="py-code" spellcheck="false" autocomplete="off" autocapitalize="off"></textarea>
        </div>
      </div>
      <div id="lint-bar">Lint: OK (0 issues)</div>
    </div>

    <div id="split-resizer" title="Drag up/down to resize editor &amp; output"></div>

    <div id="lower-pane">
      <div id="fpga-strip">
        <div class="reg-grid" id="fpga-regs">
          <strong style="color:#58a6ff;">FPGA REGS:</strong>
          <span class="reg-chip">0x00:--</span>
          <span class="reg-chip">0x01:--</span>
          <span class="reg-chip">0x02:--</span>
          <span class="reg-chip">0x03:--</span>
          <span class="reg-chip">0x04:--</span>
          <span class="reg-chip">0x05:--</span>
          <span class="reg-chip">0x06:--</span>
          <span class="reg-chip">0x07:--</span>
        </div>
        <button id="btn-fpga-read" class="btn" type="button">Read FPGA</button>
      </div>

      <div id="bottom-split">
        <div id="console-card">
          <div class="pane-hdr">
            <span>TERMINAL / OUTPUT</span>
            <span id="run-state" style="color:#3fb950;">READY</span>
          </div>
          <div id="py-out"></div>
          <div id="input-row">
            <span id="prompt-txt" style="font-weight:700; color:var(--accent);">&gt;</span>
            <input id="py-stdin" type="text" autocomplete="off">
            <button id="btn-send" class="btn btn-run" type="button">Send</button>
          </div>
        </div>

        <div id="vars-card">
          <div class="pane-hdr">
            <span>VARIABLES</span>
            <span style="color:#8b949e;">STATE</span>
          </div>
          <div id="vars-body">(run code to inspect variables)</div>
        </div>
      </div>
    </div>
  </div>

  <div id="modal-bg">
    <div id="modal-box">
      <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:8px;">
        <strong id="modal-title">Practice Challenges</strong>
        <button id="btn-modal-close" class="btn" type="button">Close</button>
      </div>
      <div id="modal-content" style="font-size:12px; line-height:1.5;"></div>
    </div>
  </div>

  <script>
    (function() {
      const workspaceEl = document.getElementById('workspace');
      const editorCardEl = document.getElementById('editor-card');
      const resizerEl = document.getElementById('split-resizer');
      const codeEl = document.getElementById('py-code');
      const hlEl = document.getElementById('py-highlight');
      const gutterEl = document.getElementById('gutter');
      const cursorEl = document.getElementById('cursor-info');
      const outEl = document.getElementById('py-out');
      const varsEl = document.getElementById('vars-body');
      const lintEl = document.getElementById('lint-bar');
      const fpgaRegsEl = document.getElementById('fpga-regs');
      const inRow = document.getElementById('input-row');
      const stdinEl = document.getElementById('py-stdin');
      const promptTxt = document.getElementById('prompt-txt');
      const stateEl = document.getElementById('run-state');
      const statsEl = document.getElementById('run-stats');
      const linkEl = document.getElementById('ws-status');
      const tabbarEl = document.getElementById('tabbar');
      const activeLbl = document.getElementById('active-file-label');
      const sampleSel = document.getElementById('samples');
      const modalBg = document.getElementById('modal-bg');
      const modalTitle = document.getElementById('modal-title');
      const modalContent = document.getElementById('modal-content');

      let ws = null;
      let reconnectTimer = null;
      let runStartMs = 0;
      let outLineCount = 0;
      let errorLine = 0;
      let lintLines = new Set();
      let activeTab = 'main.py';

      // --- Draggable Horizontal Splitter Between Code Editor & Output Pane ---
      let draggingSplit = false;
      const startDrag = (e) => {
        draggingSplit = true;
        resizerEl.classList.add('dragging');
        e.preventDefault();
      };
      const moveDrag = (clientY) => {
        if (!draggingSplit) return;
        const rect = workspaceEl.getBoundingClientRect();
        const minTop = 110;
        const maxTop = Math.max(minTop + 40, rect.height - 130);
        const nextH = Math.min(maxTop, Math.max(minTop, clientY - rect.top));
        editorCardEl.style.height = nextH + 'px';
        editorCardEl.style.flex = 'none';
      };
      const stopDrag = () => {
        if (!draggingSplit) return;
        draggingSplit = false;
        resizerEl.classList.remove('dragging');
      };
      resizerEl.addEventListener('mousedown', startDrag);
      window.addEventListener('mousemove', (e) => moveDrag(e.clientY));
      window.addEventListener('mouseup', stopDrag);
      resizerEl.addEventListener('touchstart', startDrag, { passive: false });
      window.addEventListener('touchmove', (e) => {
        if (draggingSplit && e.touches.length > 0) moveDrag(e.touches[0].clientY);
      }, { passive: false });
      window.addEventListener('touchend', stopDrag);

      const tabs = {
        'main.py': [
          '# Write text to an I2C OLED display (default SSD1306 128x64)',
          '# Pins: Set OLED_SDA_PIN & OLED_SCL_PIN in pybox.ino to match your wiring',
          '# (e.g. Shrike-Fi Qwiic SDA=7, SCL=6 or custom SDA/SCL GPIOs)',
          '# I2C Address: Pass 0x3C (most common) or 0x3D to oled.init(addr)',
          '# Other OLEDs: 1.2"/1.3" OLEDs often use SH1106/SH1107 or 128x32/128x128;',
          '# if pixels shift or clip on SH1106, adjust column offset/page commands in pybox.ino',
          'i2c_addr = 0x3C  # Change to 0x3D if your module uses 0x3D',
          'x0 = 4           # Horizontal start pixel (0..127)',
          'y_line1 = 4      # Top row y pixel (0..56 for 5x7 font)',
          'y_line2 = 20     # Second row y pixel (~12-16px spacing)',
          'y_line3 = 36     # Third row y pixel',
          '',
          'ok = oled.init(i2c_addr)',
          'oled.clear()',
          'oled.text("SHRIKE-FI OLED", x0, y_line1)',
          'oled.text("PYTHON-BOX 1.0", x0, y_line2)',
          'oled.text("TEMP: " + str(sensor.temp_c()) + " C", x0, y_line3)',
          'oled.show()',
          'print("OLED ready:", ok, "Temp C:", sensor.temp_c())'
        ].join('\n'),
        'sensors_oled.py': [
          '# Poll temperature & digital sensor and update OLED',
          '# Adjust poll_count and poll_ms to change sampling rate/duration',
          '# Adjust dig_pin to whichever GPIO your button/sensor output is wired to',
          'dig_pin = 4      # Digital input pin (avoid flash/PSRAM/USB pins)',
          'poll_count = 5   # Number of readings to take',
          'poll_ms = 600    # Pause between readings in milliseconds',
          'oled_addr = 0x3C # 0x3C or 0x3D; for SH1106/128x32/128x128 tune pybox.ino',
          '',
          'for i in range(poll_count):',
          '    t = sensor.temp_c()',
          '    pin_val = sensor.read_pin(dig_pin)',
          '    oled.clear()',
          '    oled.text("SAMPLE #" + str(i), 2, 4)',
          '    oled.text("TEMP: " + str(t) + " C", 2, 20)',
          '    oled.text("PIN" + str(dig_pin) + ": " + str(pin_val), 2, 36)',
          '    oled.show()',
          '    print("Iter", i, "Temp:", t, "Pin", dig_pin, ":", pin_val)',
          '    time.sleep_ms(poll_ms)'
        ].join('\n'),
        'algos.py': [
          '# Recursive Fibonacci (tune max_n for more/fewer terms)',
          '# Note: Deep recursion uses call stack frames; keep max_n moderate',
          'max_n = 10',
          'def fib(n):',
          '    if n <= 1:',
          '        return n',
          '    return fib(n - 1) + fib(n - 2)',
          '',
          'for i in range(max_n):',
          '    print("fib(" + str(i) + ") =", fib(i))'
        ].join('\n')
      };

      const SAMPLES = {
        gpio_control_all: [
          '# Complete GPIO & Hardware Control Showcase on Shrike-Fi',
          '# 1. Pin assignments — update to match your wired peripherals',
          'led_pin = 21       # Onboard LED on Shrike-Fi is GPIO21',
          'aux_out_pin = 5    # Output pin for LED / relay / active buzzer',
          'ctrl_in_pin = 4    # Input pin for tactile switch / sensor',
          'active_low = 0     # Set to 1 if your switch/sensor pulls LOW when active',
          '',
          '# 2. Helper function to check logical active state of an input pin',
          'def is_active(pin):',
          '    raw = gpio.read(pin)',
          '    if active_low == 1:',
          '        return raw == 0',
          '    return raw == 1',
          '',
          '# 3. Helper function for soft PWM / duty-cycle output on any output pin',
          'def soft_pwm(pin, duty_0_to_10, cycles):',
          '    if duty_0_to_10 < 0: duty_0_to_10 = 0',
          '    if duty_0_to_10 > 10: duty_0_to_10 = 10',
          '    for _ in range(cycles):',
          '        if duty_0_to_10 > 0:',
          '            gpio.write(pin, 1)',
          '            time.sleep_ms(duty_0_to_10)',
          '        if duty_0_to_10 < 10:',
          '            gpio.write(pin, 0)',
          '            time.sleep_ms(10 - duty_0_to_10)',
          '',
          '# 4. Run control sequence: digital writes, soft PWM, conditional branching, FPGA reg',
          'for step in range(6):',
          '    active = is_active(ctrl_in_pin)',
          '    if active:',
          '        gpio.write(led_pin, 1)',
          '        gpio.write(aux_out_pin, 1)',
          '        fpga.poke(0, 0xFF)',
          '        print("Step", step, "-> ACTIVE (HIGH output + FPGA reg0=0xff)")',
          '    else:',
          '        soft_pwm(led_pin, 4, 8)',
          '        gpio.write(aux_out_pin, 0)',
          '        fpga.poke(0, step)',
          '        print("Step", step, "-> IDLE (PWM dim LED + FPGA reg0=", step, ")")',
          '    time.sleep_ms(150)',
          '',
          '# 5. Clean safe shutdown of driven pins',
          'gpio.write(led_pin, 0)',
          'gpio.write(aux_out_pin, 0)',
          'print("Done. Chip temp C:", sensor.temp_c())'
        ].join('\n'),
        oled_hello: tabs['main.py'],
        temp_oled: tabs['sensors_oled.py'],
        sensor_alert: [
          '# Sensor threshold alert with LED (GPIO21) & buzzer/indicator pin',
          '# Tune sensor_pin, alert_pin, ticks, and alert_ms for your hardware',
          '# Note: If your sensor/button is active-LOW, check trig == 0 instead of 1',
          'sensor_pin = 6   # Sensor/switch input GPIO',
          'alert_pin = 5    # Buzzer or external indicator GPIO',
          'led_pin = 21     # Shrike-Fi onboard user LED is GPIO21',
          'ticks = 12       # Total polling cycles',
          'alert_ms = 150   # Beep/alert pulse length in ms',
          'step_ms = 200    # Delay between sensor checks in ms',
          '',
          'for tick in range(ticks):',
          '    trig = sensor.read_pin(sensor_pin)',
          '    if trig == 1:',
          '        gpio.write(led_pin, 1)',
          '        gpio.write(alert_pin, 1)',
          '        print("ALARM at tick", tick)',
          '        time.sleep_ms(alert_ms)',
          '        gpio.write(alert_pin, 0)',
          '    else:',
          '        gpio.write(led_pin, 0)',
          '        gpio.write(alert_pin, 0)',
          '        print("Normal at tick", tick)',
          '    time.sleep_ms(step_ms)',
          'gpio.write(led_pin, 0)',
          'gpio.write(alert_pin, 0)'
        ].join('\n'),
        btn_oled: [
          '# Read button on pin 4 and display status on OLED',
          '# Change btn_pin if wired to another GPIO; adjust oled_addr (0x3C/0x3D)',
          '# For SH1106 / 128x32 / 128x128 panels, adjust y positions & pybox.ino driver',
          'btn_pin = 4      # Tactile button GPIO',
          'oled_addr = 0x3C # OLED I2C address',
          'samples = 15     # Number of button checks',
          'wait_ms = 150    # Polling interval in ms',
          '',
          'oled.init(oled_addr)',
          'for step in range(samples):',
          '    b = sensor.read_pin(btn_pin)',
          '    oled.clear()',
          '    oled.text("BUTTON MONITOR", 4, 6)',
          '    if b == 1:',
          '        oled.text("STATE: PRESSED", 4, 26)',
          '    else:',
          '        oled.text("STATE: RELEASED", 4, 26)',
          '    oled.show()',
          '    time.sleep_ms(wait_ms)'
        ].join('\n'),
        led_blink: [
          '# Blink Shrike-Fi onboard LED on GPIO21',
          '# Tune blinks, on_ms, and off_ms; or change led_pin for an external LED',
          'led_pin = 21     # Shrike-Fi onboard LED = GPIO21',
          'blinks = 6       # Number of blink cycles',
          'on_ms = 140      # LED ON duration in ms',
          'off_ms = 140     # LED OFF duration in ms',
          '',
          'for step in range(blinks):',
          '    gpio.write(led_pin, 1)',
          '    time.sleep_ms(on_ms)',
          '    gpio.write(led_pin, 0)',
          '    time.sleep_ms(off_ms)',
          '    print("Blink step:", step)'
        ].join('\n'),
        led_sos: [
          '# Morse SOS beacon on GPIO21: ... --- ...',
          '# Tune dot_ms (short pulse), dash_ms (long pulse), and gap_ms',
          'led_pin = 21',
          'dot_ms = 120',
          'dash_ms = 360',
          'gap_ms = 120',
          'word_gap_ms = 240',
          '',
          'def pulse(ms):',
          '    gpio.write(led_pin, 1)',
          '    time.sleep_ms(ms)',
          '    gpio.write(led_pin, 0)',
          '    time.sleep_ms(gap_ms)',
          '',
          'for _ in range(3): pulse(dot_ms)',
          'time.sleep_ms(word_gap_ms)',
          'for _ in range(3): pulse(dash_ms)',
          'time.sleep_ms(word_gap_ms)',
          'for _ in range(3): pulse(dot_ms)',
          'print("SOS sent")'
        ].join('\n'),
        buzzer_active: [
          '# Active buzzer (has built-in oscillator) beep pattern',
          '# Change buzz_pin to your buzzer GPIO; tune beeps, on_ms, and pause_ms',
          'buzz_pin = 5     # Active buzzer GPIO',
          'beeps = 4        # Number of beeps',
          'on_ms = 100      # Beep duration in ms',
          'pause_ms = 150   # Silence between beeps in ms',
          '',
          'for i in range(beeps):',
          '    gpio.write(buzz_pin, 1)',
          '    time.sleep_ms(on_ms)',
          '    gpio.write(buzz_pin, 0)',
          '    time.sleep_ms(pause_ms)',
          '    print("Beep", i + 1)'
        ].join('\n'),
        buzzer_tone: [
          '# Passive buzzer square-wave tone using sleep_ms half-periods',
          '# Smaller half_period_ms -> higher pitch; larger -> lower pitch',
          'buzz_pin = 5        # Passive buzzer GPIO',
          'half_period_ms = 2  # Half-wave delay in ms (1..10)',
          'cycles = 80         # Total square-wave cycles',
          '',
          'for _ in range(cycles):',
          '    gpio.write(buzz_pin, 1)',
          '    time.sleep_ms(half_period_ms)',
          '    gpio.write(buzz_pin, 0)',
          '    time.sleep_ms(half_period_ms)',
          'print("Tone finished")'
        ].join('\n'),
        fpga_sweep: [
          '# Sweep FPGA registers 0x00..0x07 over SPI and read back',
          'reg_count = 8',
          'fpga.sweep()',
          'for reg in range(reg_count):',
          '    val = fpga.peek(reg)',
          '    print("REG", reg, "=", val, "hex=", hex(val))'
        ].join('\n'),
        fib: tabs['algos.py'],
        fizz: [
          '# FizzBuzz & list mutation',
          'limit = 21',
          'nums = []',
          'for n in range(1, limit):',
          '    if n % 15 == 0: nums.append("FizzBuzz")',
          '    elif n % 3 == 0: nums.append("Fizz")',
          '    elif n % 5 == 0: nums.append("Buzz")',
          '    else: nums.append(n)',
          'print(nums)'
        ].join('\n'),
        dict: [
          '# Dictionary lookup & string methods',
          'scores = {"alice": 92, "bob": 85}',
          'scores["dana"] = 90',
          'for name in scores:',
          '    print(name.upper(), "->", scores[name])'
        ].join('\n')
      };

      const CHALLENGES = [
        {
          title: 'Challenge 1: Temperature Badge on OLED',
          goal: 'Read sensor.temp_c() and display "TEMP:" plus the value on the OLED at (0, 12).',
          hint: 'Call oled.clear(), oled.text("TEMP:" + str(sensor.temp_c()), 0, 12), and oled.show().',
          starter: [
            '# Adjust x/y coordinates or OLED address (0x3C/0x3D) if needed',
            't = sensor.temp_c()',
            'oled.clear()',
            'oled.text("TEMP:" + str(t), 0, 12)',
            'oled.show()',
            'print("Displayed:", t)'
          ].join('\n')
        },
        {
          title: 'Challenge 2: Sum of Multiples',
          goal: 'Compute the sum of numbers from 1 to 20 divisible by 3 or 5.',
          hint: 'Use a for loop with range(1, 21), check % 3 == 0 or % 5 == 0, and add to total.',
          starter: [
            'total = 0',
            'for n in range(1, 21):',
            '    if n % 3 == 0 or n % 5 == 0:',
            '        total += n',
            'print("Total:", total)'
          ].join('\n')
        },
        {
          title: 'Challenge 3: FPGA Register Write & Readback',
          goal: 'Write 60 to FPGA register 2 and read it back via fpga.peek(2).',
          hint: 'Call fpga.poke(2, 60) then print(fpga.peek(2)).',
          starter: [
            '# Change register index (0..7) or value (0..255) to experiment',
            'fpga.poke(2, 60)',
            'print("Readback:", fpga.peek(2))'
          ].join('\n')
        }
      ];

      const escHtml = (s) => String(s)
        .replace(/&/g, '&amp;')
        .replace(/</g, '&lt;')
        .replace(/>/g, '&gt;');

      const tokenRegex = /(#[^\n]*)|("(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')|\b(def|return|if|elif|else|for|while|in|not|and|or|break|continue|pass|True|False|None)\b|\b(print|input|len|int|float|str|bool|list|dict|tuple|set|abs|hex|min|max|range)\b|\b(oled\.init|oled\.clear|oled\.text|oled\.show|sensor\.temp_c|sensor\.read_pin|fpga\.poke|fpga\.peek|fpga\.sweep|gpio\.read|gpio\.write|time\.sleep|time\.sleep_ms|time\.ticks_ms|random\.randint|math\.sqrt|math\.sin|math\.cos)\b|\b(\d+(?:\.\d+)?)\b/g;

      const highlightLine = (line) => {
        let out = '';
        let last = 0;
        let m;
        tokenRegex.lastIndex = 0;
        while ((m = tokenRegex.exec(line)) !== null) {
          out += escHtml(line.slice(last, m.index));
          const tok = escHtml(m[0]);
          if (m[1])      out += '<span class="tok-com">' + tok + '</span>';
          else if (m[2]) out += '<span class="tok-str">' + tok + '</span>';
          else if (m[3]) out += '<span class="tok-kw">'  + tok + '</span>';
          else if (m[4]) out += '<span class="tok-bi">'  + tok + '</span>';
          else if (m[5]) out += '<span class="tok-hw">'  + tok + '</span>';
          else if (m[6]) out += '<span class="tok-num">' + tok + '</span>';
          last = tokenRegex.lastIndex;
        }
        out += escHtml(line.slice(last));
        return out || ' ';
      };

      // Quote-aware comment stripper so '#' inside strings is preserved
      const stripLineCommentQuoteSafe = (raw) => {
        let quote = '';
        let esc = false;
        for (let i = 0; i < raw.length; i++) {
          const ch = raw[i];
          if (esc) { esc = false; continue; }
          if (ch === '\\') { esc = true; continue; }
          if (quote) {
            if (ch === quote) quote = '';
            continue;
          }
          if (ch === '"' || ch === "'") {
            quote = ch;
          } else if (ch === '#') {
            return raw.slice(0, i);
          }
        }
        return raw;
      };

      const runLint = (text) => {
        const issues = [];
        const badLines = new Set();
        const lines = text.split('\n');
        let paren = 0, bracket = 0, brace = 0;
        let expectIndent = false;
        let prevIndent = 0;

        for (let i = 0; i < lines.length; i++) {
          const lnNo = i + 1;
          const raw = lines[i].replace(/\r$/, '');
          if (raw.indexOf('\t') >= 0) {
            issues.push('Ln ' + lnNo + ': Tab character found (use 4 spaces)');
            badLines.add(lnNo);
          }
          const stripped = stripLineCommentQuoteSafe(raw);
          const trimmed = stripped.trim();
          if (!trimmed) continue;

          const leadingSpaces = stripped.match(/^ */)[0].length;
          if (leadingSpaces % 4 !== 0) {
            issues.push('Ln ' + lnNo + ': Indentation is ' + leadingSpaces + ' spaces (expected multiple of 4)');
            badLines.add(lnNo);
          }
          if (expectIndent && leadingSpaces <= prevIndent) {
            issues.push('Ln ' + lnNo + ': Expected indented block after ":"');
            badLines.add(lnNo);
          }
          expectIndent = false;

          let inS = '', esc = false;
          for (let j = 0; j < stripped.length; j++) {
            const ch = stripped[j];
            if (esc) { esc = false; continue; }
            if (ch === '\\') { esc = true; continue; }
            if (inS) { if (ch === inS) inS = ''; continue; }
            if (ch === '"' || ch === "'") inS = ch;
            else if (ch === '(') paren++; else if (ch === ')') paren--;
            else if (ch === '[') bracket++; else if (ch === ']') bracket--;
            else if (ch === '{') brace++; else if (ch === '}') brace--;
          }
          if (inS) {
            issues.push('Ln ' + lnNo + ': Unterminated string literal');
            badLines.add(lnNo);
          }

          const colonIdx = trimmed.indexOf(':');
          if (/^(def |if |elif |else\b|for |while )/.test(trimmed)) {
            if (colonIdx < 0) {
              issues.push('Ln ' + lnNo + ': Missing ":" at end of block header');
              badLines.add(lnNo);
            } else {
              const afterColon = trimmed.slice(colonIdx + 1).trim();
              if (afterColon.length === 0) {
                expectIndent = true;
                prevIndent = leadingSpaces;
              }
            }
          }
            
        }

        if (paren !== 0) issues.push('Unbalanced parentheses "()"');
        if (bracket !== 0) issues.push('Unbalanced brackets "[]"');
        if (brace !== 0) issues.push('Unbalanced braces "{}"');

        lintLines = badLines;
        if (issues.length === 0) {
          lintEl.className = '';
          lintEl.textContent = 'Lint: OK (0 issues)';
        } else {
          lintEl.className = 'has-issues';
          lintEl.textContent = 'Lint (' + issues.length + '): ' + issues.slice(0, 3).join(' | ');
        }
      };

      const renderTabs = () => {
        tabbarEl.innerHTML = '';
        Object.keys(tabs).forEach((name) => {
          const btn = document.createElement('button');
          btn.type = 'button';
          btn.className = 'tab' + (name === activeTab ? ' active' : '');
          btn.textContent = name;
          if (Object.keys(tabs).length > 1) {
            const x = document.createElement('span');
            x.className = 'tab-x';
            x.textContent = ' ×';
            x.addEventListener('click', (ev) => {
              ev.stopPropagation();
              delete tabs[name];
              if (activeTab === name) activeTab = Object.keys(tabs)[0];
              codeEl.value = tabs[activeTab];
              activeLbl.textContent = activeTab;
              renderTabs();
              renderEditor();
            });
            btn.appendChild(x);
          }
          btn.addEventListener('click', () => {
            tabs[activeTab] = codeEl.value;
            activeTab = name;
            codeEl.value = tabs[activeTab];
            activeLbl.textContent = activeTab;
            errorLine = 0;
            renderTabs();
            renderEditor();
          });
          tabbarEl.appendChild(btn);
        });

        const addBtn = document.createElement('button');
        addBtn.type = 'button';
        addBtn.className = 'sym-btn';
        addBtn.textContent = '+ Tab';
        addBtn.addEventListener('click', () => {
          const n = prompt('New Python filename:', 'script' + (Object.keys(tabs).length + 1) + '.py');
          if (!n) return;
          const clean = n.trim().replace(/[^a-zA-Z0-9_.-]/g, '_') || 'new.py';
          tabs[activeTab] = codeEl.value;
          if (!(clean in tabs)) tabs[clean] = '# ' + clean + '\n';
          activeTab = clean;
          codeEl.value = tabs[activeTab];
          activeLbl.textContent = activeTab;
          renderTabs();
          renderEditor();
        });
        tabbarEl.appendChild(addBtn);
      };

      const getCurrentLineNumber = () => codeEl.value.slice(0, codeEl.selectionStart).split('\n').length;

      const updateCursor = () => {
        const before = codeEl.value.slice(0, codeEl.selectionStart);
        const parts = before.split('\n');
        cursorEl.textContent = 'Ln ' + parts.length + ', Col ' + (parts[parts.length - 1].length + 1);
      };

      const renderEditor = () => {
        tabs[activeTab] = codeEl.value;
        runLint(codeEl.value);
        const lines = codeEl.value.split('\n');
        const curLn = getCurrentLineNumber();
        let g = '', h = '';
        for (let i = 0; i < lines.length; i++) {
          const ln = i + 1;
          g += ln + '\n';
          let cls = 'line-box';
          if (ln === errorLine) cls += ' err-line';
          else if (lintLines.has(ln)) cls += ' lint-line';
          else if (ln === curLn) cls += ' cur-line';
          h += '<span class="' + cls + '">' + highlightLine(lines[i]) + '</span>\n';
        }
        gutterEl.textContent = g;
        hlEl.innerHTML = h;
        updateCursor();
      };

      const syncScroll = () => {
        hlEl.scrollTop = codeEl.scrollTop;
        hlEl.scrollLeft = codeEl.scrollLeft;
        gutterEl.scrollTop = codeEl.scrollTop;
      };

      const insertAtCursor = (txt) => {
        const s = codeEl.selectionStart, e = codeEl.selectionEnd;
        codeEl.value = codeEl.value.slice(0, s) + txt + codeEl.value.slice(e);
        codeEl.selectionStart = codeEl.selectionEnd = s + txt.length;
        renderEditor();
        codeEl.focus();
      };

      const outdentCurrentLine = () => {
        const s = codeEl.selectionStart;
        const before = codeEl.value.slice(0, s);
        const lineStart = before.lastIndexOf('\n') + 1;
        const curLine = codeEl.value.slice(lineStart);
        const match = curLine.match(/^( {1,4}|\t)/);
        if (!match) return;
        const rem = match[0].length;
        codeEl.value = codeEl.value.slice(0, lineStart) + codeEl.value.slice(lineStart + rem);
        codeEl.selectionStart = codeEl.selectionEnd = Math.max(lineStart, s - rem);
        renderEditor();
        codeEl.focus();
      };

      const appendOut = (txt) => {
        const str = String(txt);
        for (let i = 0; i < str.length; i++) if (str[i] === '\n') outLineCount++;
        outEl.appendChild(document.createTextNode(str));
        outEl.scrollTop = outEl.scrollHeight;
      };

      const appendErr = (txt) => {
        const str = String(txt);
        const m = str.match(/Line\s+(\d+):/);
        errorLine = m ? parseInt(m[1], 10) : 0;
        renderEditor();
        const span = document.createElement('span');
        span.style.color = '#f85149';
        span.style.fontWeight = '700';
        span.textContent = str;
        outEl.appendChild(span);
        outEl.scrollTop = outEl.scrollHeight;
      };

      const renderVars = (raw) => {
        const trimmed = String(raw || '').trim();
        varsEl.textContent = trimmed ? trimmed : '(no top-level variables)';
      };

      const renderFpgaRegs = (csv) => {
        const parts = String(csv || '').split(',');
        let html = '<strong style="color:#58a6ff;">FPGA REGS:</strong>';
        for (let i = 0; i < 8; i++) {
          const val = parts[i] ? parts[i].trim() : '--';
          html += '<span class="reg-chip">0x0' + i + ':' + escHtml(val) + '</span>';
        }
        fpgaRegsEl.innerHTML = html;
      };

      const setReadyState = () => {
        inRow.style.display = 'none';
        stateEl.textContent = 'READY (' + outLineCount + ' lines)';
        stateEl.style.color = '#3fb950';
        if (runStartMs > 0) {
          statsEl.textContent = (Date.now() - runStartMs) + 'ms';
          runStartMs = 0;
        }
      };

      const setRunningState = () => {
        outLineCount = 0;
        errorLine = 0;
        runStartMs = Date.now();
        stateEl.textContent = 'RUNNING';
        stateEl.style.color = '#d29922';
      };

      const clearOut = () => {
        outEl.textContent = '';
        errorLine = 0;
        renderEditor();
      };

      const runPy = () => {
        clearOut();
        inRow.style.display = 'none';
        if (!ws || ws.readyState !== WebSocket.OPEN) {
          setReadyState();
          appendErr('Not connected to Shrike-Fi WebSocket (192.168.4.1).\n');
          return;
        }
        setRunningState();
        ws.send('RUN::' + codeEl.value);
      };

      const stopPy = () => {
        inRow.style.display = 'none';
        if (ws && ws.readyState === WebSocket.OPEN) ws.send('STOP::');
        setTimeout(() => { if (stateEl.textContent.indexOf('RUNNING') === 0) setReadyState(); }, 400);
      };

      const saveToFs = () => {
        tabs[activeTab] = codeEl.value;
        if (ws && ws.readyState === WebSocket.OPEN) {
          ws.send('SAVE::' + activeTab + '::' + codeEl.value);
          appendOut('[Saved ' + activeTab + ' to LittleFS]\n');
        }
      };

      const listFs = () => {
        if (ws && ws.readyState === WebSocket.OPEN) ws.send('LIST::');
      };

      const exportPy = () => {
        const blob = new Blob([codeEl.value], { type: 'text/x-python;charset=utf-8' });
        const url = URL.createObjectURL(blob);
        const a = document.createElement('a');
        a.href = url;
        a.download = activeTab;
        document.body.appendChild(a);
        a.click();
        setTimeout(() => { URL.revokeObjectURL(url); a.remove(); }, 200);
      };

      const sendStdin = () => {
        const v = stdinEl.value;
        stdinEl.value = '';
        inRow.style.display = 'none';
        appendOut(v + '\n');
        if (ws && ws.readyState === WebSocket.OPEN) ws.send('STDIN::' + v);
      };

      const openChallengesModal = () => {
        modalTitle.textContent = 'Guided Python & Shrike-Fi Challenges';
        modalContent.innerHTML = '';
        CHALLENGES.forEach((ch) => {
          const card = document.createElement('div');
          card.style.cssText = 'border:1px solid #30363d;border-radius:6px;padding:8px;margin-bottom:8px;background:#0d1117;';
          const h = document.createElement('div');
          h.innerHTML = '<strong>' + escHtml(ch.title) + '</strong><br>' + escHtml(ch.goal);
          const hintBox = document.createElement('div');
          hintBox.style.cssText = 'display:none;color:#58a6ff;margin-top:6px;';
          hintBox.textContent = 'Hint: ' + ch.hint;

          const bHint = document.createElement('button');
          bHint.type = 'button';
          bHint.className = 'btn';
          bHint.style.margin = '6px 6px 0 0';
          bHint.textContent = 'Show Hint';
          bHint.addEventListener('click', () => { hintBox.style.display = 'block'; });

          const bLoad = document.createElement('button');
          bLoad.type = 'button';
          bLoad.className = 'btn btn-run';
          bLoad.style.marginTop = '6px';
          bLoad.textContent = 'Load Starter';
          bLoad.addEventListener('click', () => {
            codeEl.value = ch.starter;
            renderEditor();
            modalBg.style.display = 'none';
          });

          card.appendChild(h);
          card.appendChild(hintBox);
          card.appendChild(bHint);
          card.appendChild(bLoad);
          modalContent.appendChild(card);
        });
        modalBg.style.display = 'flex';
      };

      document.getElementById('btn-run').addEventListener('click', runPy);
      document.getElementById('btn-stop').addEventListener('click', stopPy);
      document.getElementById('btn-save').addEventListener('click', saveToFs);
      document.getElementById('btn-load').addEventListener('click', listFs);
      document.getElementById('btn-export').addEventListener('click', exportPy);
      document.getElementById('btn-clear').addEventListener('click', clearOut);
      document.getElementById('btn-send').addEventListener('click', sendStdin);
      document.getElementById('btn-challenges').addEventListener('click', openChallengesModal);
      document.getElementById('btn-modal-close').addEventListener('click', () => { modalBg.style.display = 'none'; });
      document.getElementById('btn-fpga-read').addEventListener('click', () => {
        if (ws && ws.readyState === WebSocket.OPEN) ws.send('FPGA::');
      });

      document.getElementById('btn-outdent').addEventListener('click', outdentCurrentLine);
      document.querySelectorAll('.sym-btn[data-ins]').forEach((b) => {
        b.addEventListener('click', () => insertAtCursor(b.getAttribute('data-ins')));
      });

      sampleSel.addEventListener('change', () => {
        const key = sampleSel.value;
        if (key && SAMPLES[key]) {
          codeEl.value = SAMPLES[key];
          renderEditor();
        }
        sampleSel.value = '';
      });

      codeEl.addEventListener('input', renderEditor);
      codeEl.addEventListener('click', () => { updateCursor(); renderEditor(); });
      codeEl.addEventListener('keyup', () => { updateCursor(); renderEditor(); });
      codeEl.addEventListener('scroll', syncScroll);

      const pairs = { '(': ')', '[': ']', '{': '}', '"': '"', "'": "'" };
      codeEl.addEventListener('keydown', (e) => {
        if ((e.ctrlKey || e.metaKey) && (e.key === 'Enter' || e.keyCode === 13)) {
          e.preventDefault(); runPy(); return;
        }
        if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 's') {
          e.preventDefault(); saveToFs(); return;
        }
        if (e.key === 'Tab') {
          e.preventDefault();
          if (e.shiftKey) { outdentCurrentLine(); return; }
          insertAtCursor('    ');
        } else if (e.key === 'Enter' || e.keyCode === 13) {
          e.preventDefault();
          const s = codeEl.selectionStart;
          const before = codeEl.value.slice(0, s);
          const lineStart = before.lastIndexOf('\n') + 1;
          const curLine = before.slice(lineStart);
          const indentMatch = curLine.match(/^\s*/);
          let indent = indentMatch ? indentMatch[0] : '';
          if (curLine.trimEnd().endsWith(':')) indent += '    ';
          insertAtCursor('\n' + indent);
        } else if (pairs[e.key]) {
          e.preventDefault();
          insertAtCursor(e.key + pairs[e.key]);
          codeEl.selectionStart = codeEl.selectionEnd = codeEl.selectionStart - 1;
          renderEditor();
        }
      });

      stdinEl.addEventListener('keydown', (e) => {
        if (e.key === 'Enter' || e.keyCode === 13) { e.preventDefault(); sendStdin(); }
      });

      const connectWS = () => {
        if (reconnectTimer) { clearTimeout(reconnectTimer); reconnectTimer = null; }
        try { ws = new WebSocket('ws://' + location.host + '/ws'); }
        catch (err) { reconnectTimer = setTimeout(connectWS, 1500); return; }

        ws.onopen = () => {
          linkEl.textContent = 'LINK: UP';
          linkEl.style.color = '#3fb950';
          ws.send('FPGA::');
        };
        ws.onclose = () => {
          linkEl.textContent = 'LINK: DOWN';
          linkEl.style.color = '#f85149';
          setReadyState();
          reconnectTimer = setTimeout(connectWS, 1500);
        };
        ws.onerror = () => {
          linkEl.textContent = 'LINK: DOWN';
          linkEl.style.color = '#f85149';
        };
        ws.onmessage = (e) => {
          const m = String(e.data || '');
          if (m.indexOf('OUT:') === 0) { appendOut(m.slice(4)); return; }
          if (m.indexOf('ERR:') === 0) { appendErr(m.slice(4)); return; }
          if (m.indexOf('VARS:') === 0) { renderVars(m.slice(5)); return; }
          if (m.indexOf('FPGA:') === 0) { renderFpgaRegs(m.slice(5)); return; }
          if (m.indexOf('FILES:') === 0) {
            const list = m.slice(6).split('|').filter(Boolean);
            modalTitle.textContent = 'LittleFS Saved Scripts';
            modalContent.innerHTML = list.length ? '' : 'No .py files saved on LittleFS yet.';
            list.forEach((fn) => {
              const b = document.createElement('button');
              b.type = 'button';
              b.className = 'btn';
              b.style.cssText = 'display:block;width:100%;text-align:left;margin:4px 0;';
              b.textContent = 'Load ' + fn;
              b.addEventListener('click', () => { ws.send('LOAD::' + fn); modalBg.style.display = 'none'; });
              modalContent.appendChild(b);
            });
            modalBg.style.display = 'flex';
            return;
          }
          if (m.indexOf('LOADED::') === 0) {
            const sep = m.indexOf('::', 8);
            if (sep > 8) {
              const fn = m.slice(8, sep), body = m.slice(sep + 2);
              activeTab = fn; tabs[activeTab] = body; codeEl.value = body; activeLbl.textContent = activeTab;
              renderTabs(); renderEditor();
            }
            return;
          }
          if (m.indexOf('INPUT:') === 0) {
            promptTxt.textContent = m.slice(6) || '>';
            inRow.style.display = 'flex';
            stdinEl.focus();
            return;
          }
          if (m === 'DONE') {
            setReadyState();
            if (ws && ws.readyState === WebSocket.OPEN) ws.send('FPGA::');
          }
        };
      };

      codeEl.value = tabs[activeTab];
      renderTabs();
      renderEditor();
      connectWS();
    })();
  </script>
</body>
</html>
)rawliteral";
