#pragma once
#include <pgmspace.h>

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
  <title>SHRIKE-FI SKETCH STUDIO // Python IDE</title>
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
    .btn.active-tog { border-color: #3fb950; color: #3fb950; }
    .btn-run { background: #238636; color: #ffffff; border-color: #2ea043; }
    .btn-run:hover { background: #2ea043; }
    .btn-stop { background: #da3633; color: #ffffff; border-color: #f85149; }
    .btn-stop:hover { background: #f85149; }
    select {
      background: var(--bg); color: var(--fg); border: 1px solid var(--border);
      border-radius: 5px; padding: 4px 6px; font-family: inherit; font-size: 11px; font-weight: 700;
      max-width: 260px;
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
      cursor: pointer;
    }
    .reg-chip:hover { border-color: var(--accent); }
    .poke-mini {
      display: inline-flex; align-items: center; gap: 4px;
    }
    .poke-mini input {
      width: 58px; background: var(--bg); color: var(--fg); border: 1px solid var(--border);
      border-radius: 4px; padding: 2px 5px; font-family: inherit; font-size: 11px; font-weight: 700;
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
      border-radius: 8px; max-width: 680px; width: 100%; padding: 14px;
      box-shadow: 0 12px 32px rgba(0,0,0,0.65); max-height: 85dvh; overflow-y: auto;
    }
    .fpga-help-line {
      width: 100%; font-size: 10px; color: var(--muted); font-weight: 600;
      margin-top: 2px; line-height: 1.35;
    }
    .help-sec {
      border: 1px solid var(--border); border-radius: 6px; padding: 10px 12px;
      margin-bottom: 10px; background: var(--bg);
    }
    .help-sec h4 {
      margin: 0 0 6px 0; font-size: 12px; color: var(--accent);
    }
    .help-sec ul {
      margin: 4px 0 0 0; padding-left: 18px;
    }
    .help-sec li {
      margin-bottom: 4px; color: var(--fg);
    }
    .kbd-pill {
      background: var(--panel2); border: 1px solid var(--border); border-radius: 4px;
      padding: 1px 5px; font-size: 10px; color: #f0f6fc;
    }
    .api-table {
      width: 100%; border-collapse: collapse; margin-top: 6px; font-size: 11px;
    }
    .api-table th, .api-table td {
      border: 1px solid var(--border); padding: 5px 7px; text-align: left; vertical-align: top;
    }
    .api-table th {
      background: var(--panel2); color: var(--accent); font-weight: 700;
    }
    .api-table code {
      color: #d2a8ff; font-weight: 700;
    }
  </style>
</head>
<body>
  <div id="toolbar">
    <div style="display:flex; gap:5px; align-items:center; flex-wrap:wrap;">
      <div class="brand">
        <span>SKETCH STUDIO</span>
        <span class="badge">SHRIKE-FI</span>
      </div>
      <button id="btn-run" class="btn btn-run" type="button" title="Execute active sketch on Shrike-Fi ESP32-S3 (Ctrl+Enter)">Run Sketch</button>
      <button id="btn-stop" class="btn btn-stop" type="button" title="Interrupt and stop a running sketch immediately">Stop</button>
      <button id="btn-save" class="btn" type="button" title="Save active sketch to Shrike-Fi LittleFS flash (Ctrl+S)">Save</button>
      <button id="btn-load" class="btn" type="button" title="List and load .py sketches stored on LittleFS">Load FS</button>
      <button id="btn-export" class="btn" type="button" title="Download active sketch as a .py file to your device">Export Sketch</button>
      <button id="btn-clear" class="btn" type="button" title="Clear the Sketch Console output and line error highlight">Clear</button>
      <button id="btn-help" class="btn" type="button" title="Open guide on FPGA registers, Studio features, API reference, and debugging">Help</button>
      <select id="samples" title="Load a pin-aware example sketch into the editor">
        <option value="">-- Shrike-Fi Sketch Library --</option>
        <optgroup label="GPIO, PWM &amp; Analog">
          <option value="gpio_control_all">GPIO, Pull-Up &amp; Soft PWM Sketch</option>
          <option value="led_blink">LED Blink Sketch (Custom Pin)</option>
          <option value="led_sos">Morse SOS Beacon Sketch</option>
          <option value="pwm_led_dimmer">Hardware PWM LED / Motor Sketch</option>
          <option value="adc_i2c_probe">ADC Analog &amp; I2C Bus Scanner</option>
          <option value="buzzer_active">Active Buzzer Alert Sketch</option>
          <option value="buzzer_tone">Passive Buzzer Tone Sketch</option>
          <option value="led_bar_chaser">Multi-Pin LED Bar Chaser Sketch</option>
        </optgroup>
        <optgroup label="OLED &amp; Sensors">
          <option value="oled_hello">OLED Telemetry (SDA=7, SCL=6)</option>
          <option value="temp_oled">Temp &amp; Pin Poll -&gt; OLED Sketch</option>
          <option value="sensor_alert">Sensor Trigger -&gt; LED &amp; Buzzer</option>
          <option value="btn_oled">Pull-Up Button -&gt; OLED Status</option>
          <option value="dual_button_counter">Two-Button Up/Down Counter</option>
          <option value="oled_bar_graph">OLED Live Bar Graph (ADC / Pin)</option>
        </optgroup>
        <optgroup label="FPGA, Wi-Fi &amp; BLE">
          <option value="fpga_sweep">FPGA Register Sweep Sketch</option>
          <option value="fpga_bits">FPGA Bitmask &amp; Block Write</option>
          <option value="fpga_gpio_bridge">Pin Input -&gt; FPGA Bits &amp; OLED</option>
          <option value="fpga_pattern_seq">FPGA Step Sequencer &amp; OLED</option>
          <option value="wifi_ble_bridge">Wi-Fi Scan &amp; BLE UART Sketch</option>
          <option value="ble_gpio_ctrl">BLE Command -&gt; GPIO &amp; FPGA</option>
          <option value="fib">Fibonacci Recursion Sketch</option>
          <option value="fizz">FizzBuzz &amp; Lists Sketch</option>
          <option value="dict">Dicts &amp; Strings Sketch</option>
        </optgroup>
      </select>
    </div>
    <div style="font-size:11px; color:var(--muted); font-weight:700;">
      <span id="net-info">IP: -- | BLE:OFF</span> | <span id="run-stats">0ms</span> | <strong id="ws-status" style="color:#f85149;">LINK: DOWN</strong>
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

    <div id="split-resizer" title="Drag up/down to resize sketch editor &amp; console"></div>

    <div id="lower-pane">
      <div id="fpga-strip">
        <div class="reg-grid" id="fpga-regs" title="8-bit SPI register slots (0x00..0x07) exposed by the FPGA bitstream. Click any slot to target it for Poke.">
          <strong style="color:#58a6ff;" title="SPI-mapped 8-bit registers between ESP32-S3 and FPGA">FPGA REGS:</strong>
          <span class="reg-chip" title="Register slot 0x00 (8-bit value) — click to select">0x00:--</span>
          <span class="reg-chip" title="Register slot 0x01 (8-bit value) — click to select">0x01:--</span>
          <span class="reg-chip" title="Register slot 0x02 (8-bit value) — click to select">0x02:--</span>
          <span class="reg-chip" title="Register slot 0x03 (8-bit value) — click to select">0x03:--</span>
          <span class="reg-chip" title="Register slot 0x04 (8-bit value) — click to select">0x04:--</span>
          <span class="reg-chip" title="Register slot 0x05 (8-bit value) — click to select">0x05:--</span>
          <span class="reg-chip" title="Register slot 0x06 (8-bit value) — click to select">0x06:--</span>
          <span class="reg-chip" title="Register slot 0x07 (8-bit value) — click to select">0x07:--</span>
        </div>
        <div style="display:flex; gap:6px; align-items:center; flex-wrap:wrap;">
          <span class="poke-mini">
            <input id="poke-reg" type="text" value="0" title="Target FPGA register index (0..7, or hex like 0x02)">
            <input id="poke-val" type="text" value="0xA5" title="8-bit byte to write (hex like 0xA5 or decimal 0..255)">
            <button id="btn-fpga-poke" class="btn" type="button" title="Write (Poke) the byte value into the selected FPGA register over SPI">Poke</button>
          </span>
          <button id="btn-fpga-poll" class="btn" type="button" title="Toggle automatic 600ms polling of FPGA registers and Wi-Fi/BLE status">Auto Poll</button>
          <button id="btn-fpga-read" class="btn" type="button" title="Fetch a one-time snapshot of FPGA registers 0x00..0x07 and network status">Read FPGA</button>
        </div>
        <div class="fpga-help-line">
          Slots <code>0x00..0x07</code> show live 8-bit FPGA registers over SPI (hover a slot for binary bits; click to select). <strong>Poke</strong> writes a byte (e.g. <code>0xA5</code> or <code>165</code>) to a slot, <strong>Read FPGA</strong> refreshes once, and <strong>Auto Poll</strong> streams updates every 600ms.
        </div>
      </div>

      <div id="bottom-split">
        <div id="console-card">
          <div class="pane-hdr">
            <span>SKETCH CONSOLE / OUTPUT</span>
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
          <div id="vars-body">(run a sketch to inspect variables)</div>
        </div>
      </div>
    </div>
  </div>

  <div id="modal-bg">
    <div id="modal-box">
      <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:8px;">
        <strong id="modal-title">LittleFS Saved Sketches</strong>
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
      const pokeRegEl = document.getElementById('poke-reg');
      const pokeValEl = document.getElementById('poke-val');
      const pollBtnEl = document.getElementById('btn-fpga-poll');
      const inRow = document.getElementById('input-row');
      const stdinEl = document.getElementById('py-stdin');
      const promptTxt = document.getElementById('prompt-txt');
      const stateEl = document.getElementById('run-state');
      const statsEl = document.getElementById('run-stats');
      const netEl = document.getElementById('net-info');
      const linkEl = document.getElementById('ws-status');
      const tabbarEl = document.getElementById('tabbar');
      const activeLbl = document.getElementById('active-file-label');
      const sampleSel = document.getElementById('samples');
      const modalBg = document.getElementById('modal-bg');
      const modalTitle = document.getElementById('modal-title');
      const modalContent = document.getElementById('modal-content');

      let ws = null;
      let reconnectTimer = null;
      let pollTimer = null;
      let runStartMs = 0;
      let outLineCount = 0;
      let errorLine = 0;
      let lintLines = new Set();
      let activeTab = 'main.py';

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
          '# Shrike-Fi OLED + FPGA telemetry sketch with explicit SDA/SCL pins',
          'i2c_addr = 0x3C       # CHANGE THIS to your OLED I2C address (often 0x3C or 0x3D)',
          'sda_pin = 7         # CHANGE THIS to the GPIO connected to OLED SDA',
          'scl_pin = 6         # CHANGE THIS to the GPIO connected to OLED SCL',
          'ok = oled.init(i2c_addr, sda_pin, scl_pin)  # Pass (addr, sda, scl) explicitly',
          'oled.clear()        # Clear framebuffer before drawing new graphics/text',
          'oled.rect(0, 0, 128, 64, 1)  # Draw border (x, y, width, height, pixel_on)',
          'oled.text("SHRIKE-FI FPGA", 8, 8)  # Header text at (8, 8)',
          'oled.text(f"TEMP: {round(sensor.temp_c(), 1)} C", 8, 24)  # Chip temperature',
          'oled.text(f"REG0: {hex(fpga.peek(0))}", 8, 40)  # FPGA register 0 readout',
          'oled.show()         # Flush framebuffer to OLED',
          'print("OLED ready:", ok, "SDA:", sda_pin, "SCL:", scl_pin, "Temp C:", sensor.temp_c())'
        ].join('\n'),
        'sensors_oled.py': [
          '# Poll temperature & digital sensor pin and update OLED continuously',
          'dig_pin = 4         # CHANGE THIS to your digital sensor/switch GPIO',
          'use_pullup = 0      # Set to 1 for internal pull-up on dig_pin, or 0 for plain input',
          'poll_count = 5      # CHANGE THIS to number of loop iterations',
          'poll_ms = 600       # CHANGE THIS to delay between readings (ms)',
          'oled_addr = 0x3C    # CHANGE THIS if OLED address is 0x3D',
          'sda_pin = 7         # CHANGE THIS to OLED SDA GPIO',
          'scl_pin = 6         # CHANGE THIS to OLED SCL GPIO',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'for i in range(poll_count):',
          '    t = sensor.temp_c()',
          '    pin_val = gpio.read(dig_pin, use_pullup)',
          '    oled.clear()',
          '    oled.text(f"SAMPLE #{i}", 2, 4)',
          '    oled.text(f"TEMP: {t} C", 2, 20)',
          '    oled.text(f"PIN{dig_pin}: {pin_val}", 2, 36)',
          '    oled.show()',
          '    print("Iter", i, "Temp:", t, "Pin", dig_pin, ":", pin_val)',
          '    time.sleep_ms(poll_ms)'
        ].join('\n'),
        'algos.py': [
          '# Recursive Fibonacci sketch running on ESP32-S3',
          'max_n = 10          # CHANGE THIS to compute more or fewer Fibonacci terms',
          'def fib(n):',
          '    if n <= 1:',
          '        return n',
          '    return fib(n - 1) + fib(n - 2)',
          'for i in range(max_n):',
          '    print(f"fib({i}) = {fib(i)}")'
        ].join('\n')
      };

      const SAMPLES = {
        gpio_control_all: [
          '# Pin-aware GPIO, pull-up & FPGA control sketch',
          'led_pin = 21        # CHANGE THIS to your LED output GPIO',
          'aux_out_pin = 5     # CHANGE THIS to your secondary output GPIO (LED/relay/buzzer)',
          'ctrl_in_pin = 4     # CHANGE THIS to your control input GPIO (button/sensor)',
          'use_pullup = 1      # Set to 1 if ctrl_in_pin uses internal pull-up (button to GND)',
          'active_low = 1      # Set to 1 when active state reads 0, or 0 when active reads 1',
          'def is_active(pin):',
          '    raw = gpio.read(pin, use_pullup)',
          '    if active_low == 1:',
          '        return raw == 0',
          '    return raw == 1',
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
          'for step in range(6):',
          '    active = is_active(ctrl_in_pin)',
          '    if active:',
          '        gpio.write(led_pin, 1)',
          '        gpio.write(aux_out_pin, 1)',
          '        fpga.poke(0, 0xFF)',
          '        print(f"Step {step} -> ACTIVE on pin {ctrl_in_pin}")',
          '    else:',
          '        soft_pwm(led_pin, 4, 8)',
          '        gpio.write(aux_out_pin, 0)',
          '        fpga.poke(0, step)',
          '        print(f"Step {step} -> IDLE reg0={step}")',
          '    time.sleep_ms(150)',
          'gpio.write(led_pin, 0)',
          'gpio.write(aux_out_pin, 0)',
          'print("Done. Chip temp C:", sensor.temp_c())'
        ].join('\n'),
        pwm_led_dimmer: [
          '# Hardware PWM (LEDC) sweep on a configurable GPIO pin',
          'pwm_pin = 21        # CHANGE THIS to your PWM-capable output GPIO',
          'freq_hz = 1000      # CHANGE THIS to PWM frequency in Hz (e.g. 50 for servo, 1000 for LED)',
          'step_ms = 80        # CHANGE THIS to delay between duty steps (ms)',
          'for duty in [0, 64, 128, 192, 255, 64, 0]:  # Duty cycle values (0..255)',
          '    pwm.write(pwm_pin, duty, freq_hz)',
          '    print(f"Pin {pwm_pin} PWM duty={duty} @ {freq_hz}Hz")',
          '    time.sleep_ms(step_ms)',
          'pwm.write(pwm_pin, 0, freq_hz)'
        ].join('\n'),
        adc_i2c_probe: [
          '# Probe an ADC pin and scan I2C addresses on explicit SDA/SCL pins',
          'adc_pin = 1         # CHANGE THIS to an ADC-capable GPIO pin',
          'sda_pin = 7         # CHANGE THIS to your I2C SDA GPIO',
          'scl_pin = 6         # CHANGE THIS to your I2C SCL GPIO',
          'raw_adc = adc.read(adc_pin)  # Read raw 12-bit analog value (0..4095)',
          'found = i2c.scan(sda_pin, scl_pin)  # Scan I2C bus and return decimal addresses',
          'print(f"ADC pin {adc_pin} reading: {raw_adc}")',
          'print("I2C devices found (dec):", found)'
        ].join('\n'),
        wifi_ble_bridge: [
          '# Wi-Fi network scan & BLE UART telemetry sketch on ESP32-S3',
          'ble_name = "ShrikeFi-PyBox"  # CHANGE THIS to your BLE peripheral name',
          'ble_ok = ble.init(ble_name)  # Initialize BLE UART service & advertising',
          'ssids = wifi.scan()          # Scan nearby Wi-Fi APs',
          'print("AP IP:", wifi.ip(), "BLE ready:", ble_ok, "Connected:", ble.connected())',
          'print("Nearby SSIDs:", ssids)',
          'ble.send(f"TEMP:{round(sensor.temp_c(), 1)} IP:{wifi.ip()}")',
          'rx_msg = ble.poll()          # Read any incoming BLE RX bytes',
          'if len(rx_msg) > 0:',
          '    print("BLE RX:", rx_msg)'
        ].join('\n'),
        oled_hello: tabs['main.py'],
        temp_oled: tabs['sensors_oled.py'],
        sensor_alert: [
          '# Pin-aware sensor alert driving an indicator LED and alarm output pin',
          'sensor_pin = 6      # CHANGE THIS to your sensor/switch input GPIO',
          'use_pullup = 0      # Set to 1 if sensor_pin needs internal pull-up',
          'trigger_val = 1     # CHANGE THIS to 0 if your sensor triggers by pulling LOW',
          'alert_pin = 5       # CHANGE THIS to your buzzer/alarm output GPIO',
          'led_pin = 21        # CHANGE THIS to your status LED GPIO',
          'ticks = 12          # CHANGE THIS to number of polling cycles',
          'alert_ms = 150      # CHANGE THIS to alarm pulse duration (ms)',
          'step_ms = 200       # CHANGE THIS to interval between checks (ms)',
          'for tick in range(ticks):',
          '    trig = gpio.read(sensor_pin, use_pullup)',
          '    if trig == trigger_val:',
          '        gpio.write(led_pin, 1)',
          '        gpio.write(alert_pin, 1)',
          '        print("ALARM at tick", tick, "on pin", sensor_pin)',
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
          '# Pin-aware button reader showing live state on OLED (SDA/SCL configurable)',
          'btn_pin = 4         # CHANGE THIS to your button input GPIO',
          'use_pullup = 1      # Set to 1 for button-to-GND, or 0 for external pull-up/down',
          'pressed_val = 0     # CHANGE THIS to 1 if button reads HIGH when pressed',
          'oled_addr = 0x3C    # CHANGE THIS to 0x3C or 0x3D',
          'sda_pin = 7         # CHANGE THIS to OLED SDA GPIO',
          'scl_pin = 6         # CHANGE THIS to OLED SCL GPIO',
          'samples = 15        # CHANGE THIS to number of button checks',
          'wait_ms = 150       # CHANGE THIS to poll interval (ms)',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'for step in range(samples):',
          '    b = gpio.read(btn_pin, use_pullup)',
          '    oled.clear()',
          '    oled.text(f"BTN PIN {btn_pin}", 4, 6)',
          '    if b == pressed_val:',
          '        oled.text("STATE: PRESSED", 4, 26)',
          '    else:',
          '        oled.text("STATE: RELEASED", 4, 26)',
          '    oled.show()',
          '    time.sleep_ms(wait_ms)'
        ].join('\n'),
        led_blink: [
          '# Blink a single LED on any pin you specify',
          'led_pin = 21        # CHANGE THIS to the GPIO connected to your LED',
          'blinks = 6          # CHANGE THIS to how many on/off cycles to run',
          'on_ms = 140         # CHANGE THIS to LED ON time in milliseconds',
          'off_ms = 140        # CHANGE THIS to LED OFF time in milliseconds',
          'for step in range(blinks):',
          '    gpio.write(led_pin, 1)',
          '    time.sleep_ms(on_ms)',
          '    gpio.write(led_pin, 0)',
          '    time.sleep_ms(off_ms)',
          '    print("Blink step:", step, "on pin", led_pin)'
        ].join('\n'),
        led_sos: [
          '# Send Morse code SOS (... --- ...) on a configurable LED pin',
          'led_pin = 21        # CHANGE THIS to your LED output GPIO',
          'dot_ms = 120        # CHANGE THIS to dot duration (ms)',
          'dash_ms = 360       # CHANGE THIS to dash duration (ms; typically 3x dot)',
          'gap_ms = 120        # CHANGE THIS to gap between pulses (ms)',
          'word_gap_ms = 240   # CHANGE THIS to gap between letters (ms)',
          'def pulse(ms):',
          '    gpio.write(led_pin, 1)',
          '    time.sleep_ms(ms)',
          '    gpio.write(led_pin, 0)',
          '    time.sleep_ms(gap_ms)',
          'for _ in range(3): pulse(dot_ms)',
          'time.sleep_ms(word_gap_ms)',
          'for _ in range(3): pulse(dash_ms)',
          'time.sleep_ms(word_gap_ms)',
          'for _ in range(3): pulse(dot_ms)',
          'print("SOS sent on pin", led_pin)'
        ].join('\n'),
        buzzer_active: [
          '# Active buzzer beep pattern on a configurable GPIO pin',
          'buzz_pin = 5        # CHANGE THIS to the GPIO connected to your active buzzer',
          'beeps = 4           # CHANGE THIS to total number of beeps',
          'on_ms = 100         # CHANGE THIS to beep ON duration (ms)',
          'pause_ms = 150      # CHANGE THIS to silence duration between beeps (ms)',
          'for i in range(beeps):',
          '    gpio.write(buzz_pin, 1)',
          '    time.sleep_ms(on_ms)',
          '    gpio.write(buzz_pin, 0)',
          '    time.sleep_ms(pause_ms)',
          '    print("Beep", i + 1, "on pin", buzz_pin)'
        ].join('\n'),
        buzzer_tone: [
          '# Passive buzzer square-wave tone on a configurable GPIO pin',
          'buzz_pin = 5        # CHANGE THIS to the GPIO connected to your passive buzzer',
          'half_period_ms = 2  # CHANGE THIS to tune pitch (1..10 ms; smaller = higher pitch)',
          'cycles = 80         # CHANGE THIS to number of square-wave cycles',
          'for _ in range(cycles):',
          '    gpio.write(buzz_pin, 1)',
          '    time.sleep_ms(half_period_ms)',
          '    gpio.write(buzz_pin, 0)',
          '    time.sleep_ms(half_period_ms)',
          'print("Tone finished on pin", buzz_pin)'
        ].join('\n'),
        led_bar_chaser: [
          '# Chase across a list of custom LED pins defined in Python',
          'led_pins = [21, 5, 4]  # CHANGE THIS list to the exact GPIOs wired to your LEDs',
          'step_ms = 160          # CHANGE THIS to delay between LED steps (ms)',
          'rounds = 3             # CHANGE THIS to number of full chase passes',
          'for r in range(rounds):',
          '    for p in led_pins:',
          '        gpio.write(p, 1)',
          '        time.sleep_ms(step_ms)',
          '        gpio.write(p, 0)',
          '    print("Completed chase round", r + 1)'
        ].join('\n'),
        dual_button_counter: [
          '# Two-button counter (Up pin & Down pin) displayed on OLED',
          'up_pin = 4          # CHANGE THIS to your Increment button GPIO',
          'down_pin = 5        # CHANGE THIS to your Decrement button GPIO',
          'use_pullup = 1      # Set to 1 if buttons connect pins to GND when pressed',
          'active_state = 0    # CHANGE THIS to 1 if active-HIGH buttons are used',
          'oled_addr = 0x3C    # CHANGE THIS if your OLED uses 0x3D',
          'sda_pin = 7         # CHANGE THIS to OLED SDA GPIO',
          'scl_pin = 6         # CHANGE THIS to OLED SCL GPIO',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'count = 0',
          'for _ in range(25):',
          '    if gpio.read(up_pin, use_pullup) == active_state:',
          '        count += 1',
          '    if gpio.read(down_pin, use_pullup) == active_state:',
          '        count -= 1',
          '    oled.clear()',
          '    oled.text(f"UP:{up_pin} DN:{down_pin}", 2, 6)',
          '    oled.text(f"COUNT: {count}", 2, 26)',
          '    oled.show()',
          '    time.sleep_ms(140)'
        ].join('\n'),
        fpga_sweep: [
          '# Sweep test values across FPGA registers 0..7 over SPI and print hex + binary',
          'reg_count = 8       # CHANGE THIS to number of FPGA registers to inspect (1..8)',
          'fpga.sweep()',
          'for reg in range(reg_count):',
          '    val = fpga.peek(reg)',
          '    print(f"REG {reg}: {hex(val)} ({bin(val)})")'
        ].join('\n'),
        fpga_bits: [
          '# Bulk-write FPGA registers and toggle individual bitmasks',
          'start_reg = 0       # CHANGE THIS to starting FPGA register index (0..7)',
          'vals = [0x01, 0x02, 0x04, 0x08]  # CHANGE THIS list of bytes to write sequentially',
          'fpga.write_regs(vals, start_reg)',
          'v = fpga.set_bits(start_reg, 0x80)',
          'print("After set_bits 0x80:", hex(v), bin(v))',
          'v = fpga.clear_bits(start_reg, 0x01)',
          'print("After clear_bits 0x01:", hex(v), bin(v))'
        ].join('\n'),
        fpga_gpio_bridge: [
          '# Bridge a physical input pin into FPGA register bit 0 and display on OLED',
          'in_pin = 4          # CHANGE THIS to your input pin GPIO',
          'use_pullup = 1      # Set to 1 if using internal pull-up',
          'fpga_reg = 1        # CHANGE THIS to target FPGA register (0..7)',
          'oled_addr = 0x3C    # CHANGE THIS if OLED uses 0x3D',
          'sda_pin = 7         # CHANGE THIS to OLED SDA GPIO',
          'scl_pin = 6         # CHANGE THIS to OLED SCL GPIO',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'for i in range(10):',
          '    bit = gpio.read(in_pin, use_pullup) & 1',
          '    if bit == 1:',
          '        reg_val = fpga.set_bits(fpga_reg, 0x01)',
          '    else:',
          '        reg_val = fpga.clear_bits(fpga_reg, 0x01)',
          '    oled.clear()',
          '    oled.text(f"PIN {in_pin} -> REG {fpga_reg}", 2, 8)',
          '    oled.text(f"VAL: {hex(reg_val)}", 2, 26)',
          '    oled.show()',
          '    time.sleep_ms(180)'
        ].join('\n'),
        fib: tabs['algos.py'],
        fizz: [
          '# FizzBuzz & list mutation sketch',
          'limit = 21          # CHANGE THIS to set upper bound (exclusive)',
          'nums = []',
          'for n in range(1, limit):',
          '    if n % 15 == 0: nums.append("FizzBuzz")',
          '    elif n % 3 == 0: nums.append("Fizz")',
          '    elif n % 5 == 0: nums.append("Buzz")',
          '    else: nums.append(n)',
          'print(nums)'
        ].join('\n'),
        dict: [
          '# Dictionary lookup & string methods sketch',
          'scores = {"alice": 92, "bob": 85}',
          'scores["dana"] = 90',
          'for name in scores:',
          '    print(name.upper(), "->", scores[name])'
        ].join('\n'),
        oled_bar_graph: [
          '# Draw a live bar graph on OLED from an ADC pin (pin-explicit)',
          'adc_pin = 1         # CHANGE THIS to your analog input GPIO',
          'oled_addr = 0x3C    # CHANGE THIS if OLED uses 0x3D',
          'sda_pin = 7         # CHANGE THIS to OLED SDA GPIO',
          'scl_pin = 6         # CHANGE THIS to OLED SCL GPIO',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'for step in range(12):',
          '    raw = adc.read(adc_pin)  # 0..4095 on ESP32-S3 ADC',
          '    bar_w = (raw * 112) // 4095  # Scale reading to fit inside 112px bar',
          '    oled.clear()',
          '    oled.text(f"ADC PIN {adc_pin}: {raw}", 4, 6)',
          '    oled.rect(4, 22, 120, 18, 1)  # Outer bar frame',
          '    for x in range(bar_w):  # Fill bar interior',
          '        for y in range(25, 37):',
          '            oled.pixel(8 + x, y, 1)',
          '    oled.text(f"STEP {step + 1}/12", 4, 48)',
          '    oled.show()',
          '    time.sleep_ms(150)'
        ].join('\n'),
        fpga_pattern_seq: [
          '# Step through a byte pattern list into FPGA reg 0 & mirror on OLED',
          'fpga_reg = 0        # CHANGE THIS to target FPGA register (0..7)',
          'pattern = [0x01, 0x03, 0x07, 0x0F, 0x1F, 0x3F, 0x7F, 0xFF]  # CHANGE THIS byte sequence',
          'oled_addr = 0x3C    # CHANGE THIS if OLED uses 0x3D',
          'sda_pin = 7         # CHANGE THIS to OLED SDA GPIO',
          'scl_pin = 6         # CHANGE THIS to OLED SCL GPIO',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'for b in pattern:',
          '    fpga.poke(fpga_reg, b)',
          '    rb = fpga.peek(fpga_reg)',
          '    oled.clear()',
          '    oled.text(f"FPGA REG {fpga_reg}", 4, 8)',
          '    oled.text(f"HEX: {hex(rb)}", 4, 24)',
          '    oled.text(f"BIN: {bin(rb)}", 4, 40)',
          '    oled.show()',
          '    print(f"Wrote {hex(b)} -> Read {hex(rb)} ({bin(rb)})")',
          '    time.sleep_ms(220)'
        ].join('\n'),
        ble_gpio_ctrl: [
          '# Poll BLE RX messages and toggle an output GPIO + FPGA bitmask',
          'out_pin = 21        # CHANGE THIS to your output LED/relay GPIO',
          'fpga_reg = 1        # CHANGE THIS to target FPGA register (0..7)',
          'ble_name = "ShrikeFi-PyBox"  # CHANGE THIS to your BLE device name',
          'ble.init(ble_name)',
          'print("BLE ready:", ble_name, "Connected:", ble.connected())',
          'for i in range(15):',
          '    rx = ble.poll().strip()',
          '    if rx == "ON" or rx == "1":',
          '        gpio.write(out_pin, 1)',
          '        fpga.set_bits(fpga_reg, 0x01)',
          '        ble.send("ACK:ON")',
          '        print("BLE CMD ON -> pin", out_pin)',
          '    elif rx == "OFF" or rx == "0":',
          '        gpio.write(out_pin, 0)',
          '        fpga.clear_bits(fpga_reg, 0x01)',
          '        ble.send("ACK:OFF")',
          '        print("BLE CMD OFF -> pin", out_pin)',
          '    time.sleep_ms(250)'
        ].join('\n')
      };

      const escHtml = (s) => String(s)
        .replace(/&/g, '&amp;')
        .replace(/</g, '&lt;')
        .replace(/>/g, '&gt;');

      const tokenRegex = /(#[^\n]*)|(f?"(?:\\.|[^"\\])*"|f?'(?:\\.|[^'\\])*')|\b(def|return|if|elif|else|for|while|in|not|and|or|break|continue|pass|True|False|None)\b|\b(print|input|len|int|float|str|bool|list|dict|tuple|set|abs|round|sum|hex|bin|min|max|range)\b|\b(oled\.init|oled\.clear|oled\.text|oled\.pixel|oled\.rect|oled\.show|i2c\.scan|sensor\.temp_c|sensor\.read_pin|adc\.read|pwm\.write|fpga\.poke|fpga\.peek|fpga\.set_bits|fpga\.clear_bits|fpga\.write_regs|fpga\.sweep|gpio\.read|gpio\.write|wifi\.ip|wifi\.clients|wifi\.scan|ble\.init|ble\.connected|ble\.send|ble\.poll|time\.sleep|time\.sleep_ms|time\.ticks_ms|random\.randint|math\.sqrt|math\.sin|math\.cos)\b|\b(0x[0-9a-fA-F]+|0b[01]+|\d+(?:\.\d+)?)\b/g;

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
        addBtn.textContent = '+ Sketch';
        addBtn.addEventListener('click', () => {
          const n = prompt('New Python sketch filename:', 'sketch' + (Object.keys(tabs).length + 1) + '.py');
          if (!n) return;
          const clean = n.trim().replace(/[^a-zA-Z0-9_.-]/g, '_') || 'sketch.py';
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
          const rawVal = parts[i] ? parts[i].trim() : '--';
          const num = parseInt(rawVal, 16);
          const bin8 = Number.isNaN(num) ? '--------' : num.toString(2).padStart(8, '0');
          html += '<span class="reg-chip" data-reg="' + i + '" title="FPGA Register 0x0' + i + ' | Hex: ' + escHtml(rawVal) + ' | Bin: ' + bin8 + ' — Click to load into Poke reg">0x0' + i + ':' + escHtml(rawVal) + '</span>';
        }
        fpgaRegsEl.innerHTML = html;
        fpgaRegsEl.querySelectorAll('.reg-chip[data-reg]').forEach((chip) => {
          chip.addEventListener('click', () => {
            pokeRegEl.value = chip.getAttribute('data-reg');
          });
        });
      };

      const renderNetStatus = (payload) => {
        const parts = String(payload || '').split('|');
        const ip = parts[0] || '--';
        const cli = parts[1] || 'CLI:0';
        const ble = parts[2] || 'BLE:OFF';
        netEl.textContent = 'IP:' + ip + ' (' + cli + ') | ' + ble;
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
          appendOut('[Saved sketch ' + activeTab + ' to LittleFS]\n');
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

      const openHelpModal = () => {
        modalTitle.textContent = 'Shrike-Fi Sketch Studio — Guide, API & Debugging';
        modalContent.innerHTML = [
          '<div class="help-sec">',
          '  <h4>1. FPGA Register Strip &amp; Controls</h4>',
          '  <ul>',
          '    <li><strong>0x00..0x07 Slots</strong>: Read-only/readback view of eight 8-bit registers over SPI. Hover any slot to inspect its 8-bit binary pattern; click it to select that register number in the Poke box.</li>',
          '    <li><strong>Poke (Reg + Val)</strong>: Sends a single 8-bit write (<code>POKE::reg::val</code>) to the FPGA. Accepts decimal (<code>0..255</code>) or hex (<code>0x00..0xFF</code>). Useful for testing FPGA control/status bits interactively.</li>',
          '    <li><strong>Read FPGA</strong>: Triggers an immediate snapshot of registers <code>0x00..0x07</code> and updates Wi-Fi/BLE status in the top bar.</li>',
          '    <li><strong>Auto Poll</strong>: Toggles periodic polling every 600ms so you can watch FPGA registers change while a sketch runs.</li>',
          '  </ul>',
          '</div>',
          '<div class="help-sec">',
          '  <h4>2. Sketch Studio Features</h4>',
          '  <ul>',
          '    <li><strong>Multi-Sketch Tabs &amp; LittleFS</strong>: Use <span class="kbd-pill">+ Sketch</span> to open tabs, <strong>Save</strong> (<span class="kbd-pill">Ctrl+S</span>) to store <code>.py</code> sketches on LittleFS flash, <strong>Load FS</strong> to browse saved sketches, and <strong>Export Sketch</strong> to download a <code>.py</code> file.</li>',
          '    <li><strong>Sketch Library</strong>: Pick pin-aware templates for GPIO, soft/hardware PWM, ADC, I2C scan, OLED graphics, FPGA bitmasks, and Wi-Fi/BLE. Always check <code># CHANGE THIS</code> pin comments first.</li>',
          '    <li><strong>Live Lint &amp; Symbol Bar</strong>: Checks 4-space indentation, colons, quotes, and brackets as you type. Use the symbol bar for quick indentation, brackets, and quotes.</li>',
          '    <li><strong>Console, Stdin &amp; Variables</strong>: Prints sketch output in real time, supports interactive <code>input()</code> prompts, and shows top-level variable values after a run.</li>',
          '  </ul>',
          '</div>',
          '<div class="help-sec">',
          '  <h4>3. How to Build, Run &amp; Debug Sketches</h4>',
          '  <ul>',
          '    <li><strong>Build / Configure</strong>: Choose a sketch, set explicit pin numbers (e.g., <code>sda_pin = 7</code>, <code>scl_pin = 6</code>, <code>led_pin = 21</code>), and verify the lint bar shows <code>Lint: OK</code>.</li>',
          '    <li><strong>Run &amp; Stop</strong>: Click <strong>Run Sketch</strong> (<span class="kbd-pill">Ctrl+Enter</span>) to execute on Core 1 over WebSocket. Click <strong>Stop</strong> to interrupt loops or sleeps cleanly.</li>',
          '    <li><strong>Debug Errors</strong>: Runtime errors print <code>Line N: ...</code> in red and highlight line <code>N</code> in the editor. Check <strong>VARIABLES</strong> for final state, verify physical pin wiring and pull-ups (<code>gpio.read(pin, 1)</code> for active-low buttons), and use <code>print(f"...")</code> or <code>hex(...)</code> / <code>bin(...)</code> to trace values.</li>',
          '  </ul>',
          '</div>',
          '<div class="help-sec">',
          '  <h4>4. Supported Python Language &amp; Built-ins</h4>',
          '  <ul>',
          '    <li><strong>Control Flow &amp; Functions</strong>: <code>if</code> / <code>elif</code> / <code>else</code>, <code>for ... in range(...)</code> / sequences / dicts, <code>while</code>, <code>break</code>, <code>continue</code>, <code>pass</code>, <code>def fn(a, b):</code>, and <code>return</code>.</li>',
          '    <li><strong>Operators &amp; Strings</strong>: <code>+</code>, <code>-</code>, <code>*</code>, <code>/</code>, <code>//</code>, <code>%</code>, <code>**</code>, bitwise <code>&amp;</code>, <code>|</code>, <code>^</code>, <code>&lt;&lt;</code>, <code>&gt;&gt;</code>, <code>~</code>, <code>+=</code>/<code>-=</code>/<code>*=</code>/<code>/=</code>/<code>&amp;=</code>/<code>|=</code>/<code>^=</code>, <code>in</code>, <code>and</code>/<code>or</code>/<code>not</code>, f-strings <code>f"...{expr}..."</code>, <code>.upper()</code>, <code>.lower()</code>, <code>.strip()</code>, <code>.split()</code>, <code>.replace()</code>, <code>.startswith()</code>, <code>.endswith()</code>.</li>',
          '    <li><strong>Collections &amp; Built-ins</strong>: lists (<code>.append()</code>, <code>.pop()</code>, <code>.insert()</code>, <code>.clear()</code>), dicts, sets, <code>print()</code>, <code>input()</code>, <code>len()</code>, <code>int()</code>, <code>float()</code>, <code>str()</code>, <code>bool()</code>, <code>abs()</code>, <code>round()</code>, <code>sum()</code>, <code>hex()</code>, <code>bin()</code>, <code>min()</code>, <code>max()</code>, <code>range()</code>.</li>',
          '  </ul>',
          '</div>',
          '<div class="help-sec">',
          '  <h4>5. Shrike-Fi Hardware &amp; Wireless API Reference</h4>',
          '  <table class="api-table">',
          '    <thead><tr><th>Call</th><th>Description</th></tr></thead>',
          '    <tbody>',
          '      <tr><td><code>gpio.read(pin, pullup=0)</code></td><td>Read digital GPIO (<code>0</code>/<code>1</code>). Set <code>pullup=1</code> for internal pull-up.</td></tr>',
          '      <tr><td><code>gpio.write(pin, val)</code></td><td>Set GPIO output <code>HIGH</code> (<code>1</code>) or <code>LOW</code> (<code>0</code>).</td></tr>',
          '      <tr><td><code>pwm.write(pin, duty, freq=1000)</code></td><td>Hardware LEDC PWM output with 8-bit duty (<code>0..255</code>) and frequency in Hz.</td></tr>',
          '      <tr><td><code>adc.read(pin)</code></td><td>Read raw analog input value from an ADC-capable pin.</td></tr>',
          '      <tr><td><code>i2c.scan(sda, scl)</code></td><td>Scan I2C bus on explicit <code>sda</code>/<code>scl</code> pins and return found decimal addresses.</td></tr>',
          '      <tr><td><code>oled.init(addr, sda, scl)</code></td><td>Initialize I2C OLED (e.g. <code>0x3C</code>) with explicit <code>sda</code> and <code>scl</code> GPIOs.</td></tr>',
          '      <tr><td><code>oled.clear()</code> / <code>oled.show()</code></td><td>Clear local 128x64 buffer / flush buffer to OLED screen.</td></tr>',
          '      <tr><td><code>oled.text(txt, x, y)</code></td><td>Draw text at pixel coordinates <code>(x, y)</code>.</td></tr>',
          '      <tr><td><code>oled.pixel(x, y, on=1)</code> / <code>oled.rect(x, y, w, h, on=1)</code></td><td>Draw a single pixel or rectangular outline on the OLED buffer.</td></tr>',
          '      <tr><td><code>sensor.temp_c()</code> / <code>sensor.read_pin(pin, pullup=0)</code></td><td>Read ESP32-S3 internal temperature (°C) or read a digital sensor pin.</td></tr>',
          '      <tr><td><code>fpga.poke(reg, val)</code> / <code>fpga.peek(reg)</code></td><td>Write or read an 8-bit FPGA register (<code>0..15</code>) over SPI.</td></tr>',
          '      <tr><td><code>fpga.set_bits(reg, mask)</code> / <code>fpga.clear_bits(reg, mask)</code></td><td>Set or clear bitmask bits in an FPGA register without losing other bits.</td></tr>',
          '      <tr><td><code>fpga.write_regs(list, start_reg=0)</code> / <code>fpga.sweep()</code></td><td>Write a list of bytes to consecutive FPGA registers or sweep registers <code>0..7</code>.</td></tr>',
          '      <tr><td><code>wifi.ip()</code> / <code>wifi.clients()</code> / <code>wifi.scan()</code></td><td>Get SoftAP IP string, connected client count, or scan nearby Wi-Fi SSIDs.</td></tr>',
          '      <tr><td><code>ble.init(name)</code> / <code>ble.connected()</code></td><td>Initialize BLE UART peripheral (when enabled in sketch) and check connection state.</td></tr>',
          '      <tr><td><code>ble.send(msg)</code> / <code>ble.poll()</code></td><td>Transmit a BLE string or poll incoming BLE RX data.</td></tr>',
          '      <tr><td><code>time.sleep(s)</code> / <code>time.sleep_ms(ms)</code> / <code>time.ticks_ms()</code></td><td>Interruptible delays (seconds or ms) and millisecond uptime clock.</td></tr>',
          '      <tr><td><code>random.randint(lo, hi)</code></td><td>Return a random integer between <code>lo</code> and <code>hi</code> inclusive.</td></tr>',
          '      <tr><td><code>math.sqrt(x)</code> / <code>math.sin(x)</code> / <code>math.cos(x)</code></td><td>Square root and trigonometric math functions (radians).</td></tr>',
          '    </tbody>',
          '  </table>',
          '</div>'
        ].join('');
        modalBg.style.display = 'flex';
      };

      document.getElementById('btn-run').addEventListener('click', runPy);
      document.getElementById('btn-stop').addEventListener('click', stopPy);
      document.getElementById('btn-save').addEventListener('click', saveToFs);
      document.getElementById('btn-load').addEventListener('click', listFs);
      document.getElementById('btn-export').addEventListener('click', exportPy);
      document.getElementById('btn-clear').addEventListener('click', clearOut);
      document.getElementById('btn-send').addEventListener('click', sendStdin);
      document.getElementById('btn-help').addEventListener('click', openHelpModal);
      document.getElementById('btn-modal-close').addEventListener('click', () => { modalBg.style.display = 'none'; });
      document.getElementById('btn-fpga-read').addEventListener('click', () => {
        if (ws && ws.readyState === WebSocket.OPEN) {
          ws.send('FPGA::');
          ws.send('NET::');
        }
      });
      document.getElementById('btn-fpga-poke').addEventListener('click', () => {
        if (ws && ws.readyState === WebSocket.OPEN) {
          ws.send('POKE::' + pokeRegEl.value.trim() + '::' + pokeValEl.value.trim());
        }
      });
      pollBtnEl.addEventListener('click', () => {
        if (pollTimer) {
          clearInterval(pollTimer);
          pollTimer = null;
          pollBtnEl.classList.remove('active-tog');
        } else {
          pollTimer = setInterval(() => {
            if (ws && ws.readyState === WebSocket.OPEN) {
              ws.send('FPGA::');
              ws.send('NET::');
            }
          }, 600);
          pollBtnEl.classList.add('active-tog');
        }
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
          ws.send('NET::');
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
          if (m.indexOf('NET:') === 0) { renderNetStatus(m.slice(4)); return; }
          if (m.indexOf('FILES:') === 0) {
            const list = m.slice(6).split('|').filter(Boolean);
            modalTitle.textContent = 'LittleFS Saved Sketches';
            modalContent.innerHTML = list.length ? '' : 'No .py sketches saved on LittleFS yet.';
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
            if (ws && ws.readyState === WebSocket.OPEN) {
              ws.send('FPGA::');
              ws.send('NET::');
            }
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
