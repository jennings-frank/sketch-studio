#include <WiFi.h>
#include <WiFiClient.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Wire.h>
#include <LittleFS.h>
#include <Shrike.h>
#include <SPI.h>
#include <math.h>
#include <stdlib.h>
#include "ui_html.h"

SPIClass fpgaSpi(FSPI);

#define FPGA_CS    10
#define FPGA_SCK   12
#define FPGA_MOSI  11
#define FPGA_MISO  13

static const size_t FS_FREE_HEADROOM_BYTES = 65536; // Keep 64 KB free on LittleFS
static const size_t MAX_UPLOAD_BYTES       = 65536; // Max 64 KB per uploaded file

const char* AP_SSID = "PYTHON-BOX";
const char* AP_PASS = "12345678";

static int oledSdaPin = 7;
static int oledSclPin = 6;
static const uint8_t OLED_DEFAULT_ADDR = 0x3C;

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

ShrikeFlash fpga;
volatile bool bitstreamLoaded = false;
volatile size_t bitstreamBytes = 0;

volatile bool stopRequested = false;
volatile bool runRequested = false;
volatile bool isRunning = false;
volatile bool waitingInput = false;
volatile bool vmDonePending = false;
volatile bool inputPromptPending = false;

volatile bool sysStatusPending = false;
volatile bool fsListPending = false;
volatile bool rvSendPending = false;
String pendingRvHex = "";

String stdinLine = "";
String inputPromptStr = "> ";
String scriptToRun = "";
String wsBuffer = "";

portMUX_TYPE outMux = portMUX_INITIALIZER_UNLOCKED;
portMUX_TYPE ctrlMux = portMUX_INITIALIZER_UNLOCKED;
String pendingOut = "";
String pendingErr = "";
String pendingVars = "";

static uint8_t oledBuf[1024];
static uint8_t oledAddr = OLED_DEFAULT_ADDR;
static bool oledReady = false;

static String sanitizeFileName(String raw) {
  raw.trim();
  if (raw.startsWith("/")) raw = raw.substring(1);
  String clean = "";
  for (size_t i = 0; i < raw.length(); i++) {
    char c = raw[i];
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.') {
      clean += c;
    } else {
      clean += '_';
    }
  }
  return clean;
}

static bool isProtectedCoreFile(const String& fn) {
  String lower = sanitizeFileName(fn);
  lower.toLowerCase();
  return (lower == "main.py" || lower == "bitstream.bin" || lower == "index.html");
}

static String saveUserFileSafe(const String& rawName, const String& content) {
  String fn = sanitizeFileName(rawName);
  if (!fn.length()) return "ERR_FS:Invalid filename";
  if (isProtectedCoreFile(fn)) return "ERR_FS:" + fn + " is a protected system file and cannot be overwritten";
  if (content.length() > MAX_UPLOAD_BYTES) {
    return "ERR_FS:File exceeds max upload size (" + String((unsigned)MAX_UPLOAD_BYTES) + " B)";
  }

  String path = "/" + fn;
  size_t existingSize = LittleFS.exists(path) ? LittleFS.open(path, "r").size() : 0;
  size_t totalBytes = LittleFS.totalBytes();
  size_t usedBytes  = LittleFS.usedBytes();
  size_t freeAfterOp = (totalBytes > (usedBytes - existingSize + content.length()))
                         ? (totalBytes - (usedBytes - existingSize + content.length()))
                         : 0;

  if (freeAfterOp < FS_FREE_HEADROOM_BYTES) {
    return "ERR_FS:Insufficient flash space (must keep at least 64 KB free)";
  }

  File f = LittleFS.open(path, "w");
  if (!f) return "ERR_FS:Failed to open " + fn + " for writing";
  size_t written = f.print(content);
  f.close();
  if (written != content.length()) {
    LittleFS.remove(path);
    return "ERR_FS:Incomplete write; file removed to protect flash";
  }
  return "FS_OK:Saved " + fn + " (" + String((unsigned)written) + " B)";
}

static float readChipTempC() {
#if defined(ESP32)
  return temperatureRead();
#else
  return 28.5f;
#endif
}

static bool wifiConnectSta(const String& ssid, const String& pass, unsigned long timeoutMs) {
  if (!ssid.length()) return false;
  WiFi.mode(WIFI_AP_STA);
  WiFi.begin(ssid.c_str(), pass.c_str());
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - t0) < timeoutMs && !stopRequested) {
    delay(150);
    yield();
  }
  return WiFi.status() == WL_CONNECTED;
}

static String httpRequest(const String& url, const String& body, bool post) {
  if (WiFi.status() != WL_CONNECTED) return "";
  if (!url.startsWith("http://")) return "";
  String rest = url.substring(7);
  int slash = rest.indexOf('/');
  String hostPort = (slash < 0) ? rest : rest.substring(0, slash);
  String path = (slash < 0) ? String("/") : rest.substring(slash);
  int colon = hostPort.indexOf(':');
  String host = (colon < 0) ? hostPort : hostPort.substring(0, colon);
  uint16_t port = (colon < 0) ? 80 : (uint16_t)hostPort.substring(colon + 1).toInt();
  if (!host.length()) return "";

  WiFiClient cli;
  cli.setTimeout(8);
  if (!cli.connect(host.c_str(), port)) return "";

  String req = String(post ? "POST " : "GET ") + path + " HTTP/1.0\r\nHost: " + host +
               "\r\nUser-Agent: SketchStudio\r\nConnection: close\r\n";
  if (post) req += "Content-Type: application/json\r\nContent-Length: " + String(body.length()) + "\r\n";
  req += "\r\n";
  if (post) req += body;
  cli.print(req);

  String resp = "";
  unsigned long t0 = millis();
  while ((cli.connected() || cli.available()) && millis() - t0 < 10000 && resp.length() < 6144) {
    while (cli.available() && resp.length() < 6144) { resp += (char)cli.read(); t0 = millis(); }
    delay(1);
    yield();
  }
  cli.stop();

  int hdrEnd = resp.indexOf("\r\n\r\n");
  String out = (hdrEnd >= 0) ? resp.substring(hdrEnd + 4) : String("");
  if (out.length() > 4096) out = out.substring(0, 4096);
  return out;
}

static String jsonGet(const String& body, const String& key) {
  String pat = "\"" + key + "\"";
  int k = body.indexOf(pat);
  if (k < 0) return "";
  int c = body.indexOf(':', k + pat.length());
  if (c < 0) return "";
  int n = (int)body.length();
  int i = c + 1;
  while (i < n && (body[i] == ' ' || body[i] == '\n' || body[i] == '\t')) i++;
  if (i >= n) return "";
  if (body[i] == '"') {
    int e = i + 1;
    while (e < n && !(body[e] == '"' && body[e - 1] != '\\')) e++;
    return body.substring(i + 1, e);
  }
  int e = i, braceDepth = 0, brackDepth = 0;
  bool inStr = false;
  while (e < n) {
    char ch = body[e];
    if (ch == '"' && (e == i || body[e - 1] != '\\')) {
      inStr = !inStr;
    } else if (!inStr) {
      if (ch == '{') braceDepth++;
      else if (ch == '}') {
        if (braceDepth > 0) braceDepth--;
        else break;
      } else if (ch == '[') brackDepth++;
      else if (ch == ']') {
        if (brackDepth > 0) brackDepth--;
        else break;
      } else if (ch == ',' && braceDepth == 0 && brackDepth == 0) {
        break;
      }
    }
    e++;
  }
  String v = body.substring(i, e);
  v.trim();
  return v;
}

static void hwPwmWrite(int pin, int duty, int freqHz) {
  if (duty < 0) duty = 0;
  if (duty > 255) duty = 255;
  if (freqHz <= 0) freqHz = 1000;
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcDetach(pin);
  ledcAttach(pin, (uint32_t)freqHz, 8);
  ledcWrite(pin, (uint32_t)duty);
#else
  ledcSetup(0, (double)freqHz, 8);
  ledcAttachPin(pin, 0);
  ledcWrite(0, (uint32_t)duty);
#endif
}

static void oledCmd(uint8_t cmd) {
  Wire.beginTransmission(oledAddr);
  Wire.write(0x00);
  Wire.write(cmd);
  Wire.endTransmission();
}

static void oledInitBus(uint8_t addr, int sdaPin, int sclPin) {
  oledAddr = addr;
  if (sdaPin >= 0) oledSdaPin = sdaPin;
  if (sclPin >= 0) oledSclPin = sclPin;
  Wire.end();
  Wire.begin(oledSdaPin, oledSclPin);
  Wire.beginTransmission(oledAddr);
  if (Wire.endTransmission() != 0) { oledReady = false; return; }
  const uint8_t initSeq[] = {
    0xAE, 0x20, 0x00, 0xB0, 0xC8, 0x00, 0x10, 0x40,
    0x81, 0x7F, 0xA1, 0xA6, 0xA8, 0x3F, 0xA4, 0xD3,
    0x00, 0xD5, 0x80, 0xD9, 0xF1, 0xDA, 0x12, 0xDB,
    0x40, 0x8D, 0x14, 0xAF
  };
  for (size_t i = 0; i < sizeof(initSeq); i++) oledCmd(initSeq[i]);
  memset(oledBuf, 0, sizeof(oledBuf));
  oledReady = true;
}

static void oledClearBuf() { memset(oledBuf, 0, sizeof(oledBuf)); }

static void oledSetPixel(int x, int y, bool on) {
  if (x < 0 || x >= 128 || y < 0 || y >= 64) return;
  uint8_t& b = oledBuf[(y / 8) * 128 + x];
  uint8_t mask = (uint8_t)(1 << (y % 8));
  if (on) b |= mask; else b &= (uint8_t)(~mask);
}

static void oledDrawRect(int x, int y, int w, int h, bool on) {
  if (w <= 0 || h <= 0) return;
  for (int i = 0; i < w; i++) { oledSetPixel(x + i, y, on); oledSetPixel(x + i, y + h - 1, on); }
  for (int j = 0; j < h; j++) { oledSetPixel(x, y + j, on); oledSetPixel(x + w - 1, y + j, on); }
}

static uint8_t glyphByte(char ch, uint8_t col) {
  if (col >= 5) return 0;
  if (ch >= 'a' && ch <= 'z') ch = (char)(ch - 'a' + 'A');
  switch (ch) {
    case '0': { static const uint8_t g[5] = {0x3E,0x51,0x49,0x45,0x3E}; return g[col]; }
    case '1': { static const uint8_t g[5] = {0,0x42,0x7F,0x40,0}; return g[col]; }
    case '2': { static const uint8_t g[5] = {0x42,0x61,0x51,0x49,0x46}; return g[col]; }
    case '3': { static const uint8_t g[5] = {0x21,0x41,0x45,0x4B,0x31}; return g[col]; }
    case '4': { static const uint8_t g[5] = {0x18,0x14,0x12,0x7F,0x10}; return g[col]; }
    case '5': { static const uint8_t g[5] = {0x27,0x45,0x45,0x45,0x39}; return g[col]; }
    case '6': { static const uint8_t g[5] = {0x3C,0x4A,0x49,0x49,0x30}; return g[col]; }
    case '7': { static const uint8_t g[5] = {0x01,0x71,0x09,0x05,0x03}; return g[col]; }
    case '8': { static const uint8_t g[5] = {0x36,0x49,0x49,0x49,0x36}; return g[col]; }
    case '9': { static const uint8_t g[5] = {0x06,0x49,0x49,0x29,0x1E}; return g[col]; }
    case 'A': { static const uint8_t g[5] = {0x7E,0x11,0x11,0x11,0x7E}; return g[col]; }
    case 'B': { static const uint8_t g[5] = {0x7F,0x49,0x49,0x49,0x36}; return g[col]; }
    case 'C': { static const uint8_t g[5] = {0x3E,0x41,0x41,0x41,0x22}; return g[col]; }
    case 'D': { static const uint8_t g[5] = {0x7F,0x41,0x41,0x22,0x1C}; return g[col]; }
    case 'E': { static const uint8_t g[5] = {0x7F,0x49,0x49,0x49,0x41}; return g[col]; }
    case 'F': { static const uint8_t g[5] = {0x7F,0x09,0x09,0x09,0x01}; return g[col]; }
    case 'G': { static const uint8_t g[5] = {0x3E,0x41,0x49,0x49,0x7A}; return g[col]; }
    case 'H': { static const uint8_t g[5] = {0x7F,0x08,0x08,0x08,0x7F}; return g[col]; }
    case 'I': { static const uint8_t g[5] = {0,0x41,0x7F,0x41,0}; return g[col]; }
    case 'L': { static const uint8_t g[5] = {0x7F,0x40,0x40,0x40,0x40}; return g[col]; }
    case 'N': { static const uint8_t g[5] = {0x7F,0x04,0x08,0x10,0x7F}; return g[col]; }
    case 'O': { static const uint8_t g[5] = {0x3E,0x41,0x41,0x41,0x3E}; return g[col]; }
    case 'P': { static const uint8_t g[5] = {0x7F,0x11,0x11,0x11,0x0E}; return g[col]; }
    case 'R': { static const uint8_t g[5] = {0x7F,0x11,0x11,0x19,0x66}; return g[col]; }
    case 'S': { static const uint8_t g[5] = {0x46,0x49,0x49,0x49,0x31}; return g[col]; }
    case 'T': { static const uint8_t g[5] = {0x01,0x01,0x7F,0x01,0x01}; return g[col]; }
    case ':': { static const uint8_t g[5] = {0,0x36,0x36,0,0}; return g[col]; }
    case '-': { static const uint8_t g[5] = {0x08,0x08,0x08,0x08,0x08}; return g[col]; }
    case '.': { static const uint8_t g[5] = {0,0x60,0x60,0,0}; return g[col]; }
    case ' ': { static const uint8_t g[5] = {0,0,0,0,0}; return g[col]; }
    default:  { static const uint8_t g[5] = {0x7F,0x41,0x41,0x41,0x7F}; return g[col]; }
  }
}

static void oledDrawText(const String& txt, int x, int y) {
  if (x < 0) x = 0;
  if (y < 0) y = 0;
  int curX = x;
  for (size_t i = 0; i < txt.length(); i++) {
    char c = txt[i];
    if (c == '\n') { curX = x; y += 9; continue; }
    for (uint8_t col = 0; col < 5; col++) {
      uint8_t bits = glyphByte(c, col);
      for (uint8_t row = 0; row < 7; row++) {
        if ((bits >> row) & 0x01) oledSetPixel(curX + col, y + row, true);
      }
    }
    curX += 6;
    if (curX + 6 > 128) { curX = x; y += 9; }
  }
}

static bool oledFlushDisplay() {
  if (!oledReady) oledInitBus(oledAddr, oledSdaPin, oledSclPin);
  if (!oledReady) return false;
  oledCmd(0x21); oledCmd(0); oledCmd(127);
  oledCmd(0x22); oledCmd(0); oledCmd(7);
  for (uint8_t page = 0; page < 8; page++) {
    for (int col = 0; col < 128; col += 16) {
      Wire.beginTransmission(oledAddr);
      Wire.write(0x40);
      Wire.write(&oledBuf[page * 128 + col], 16);
      Wire.endTransmission();
    }
    yield();
  }
  return true;
}

void pyPrint(const String& s) {
  if (!s.length()) return;
  portENTER_CRITICAL(&outMux); pendingOut += s; portEXIT_CRITICAL(&outMux);
}

void pyErr(const String& s) {
  if (!s.length()) return;
  portENTER_CRITICAL(&outMux); pendingErr += s; portEXIT_CRITICAL(&outMux);
}

void pySetVarsSnapshot(const String& snap) {
  portENTER_CRITICAL(&outMux); pendingVars = snap; portEXIT_CRITICAL(&outMux);
}

static void writeSingleRvWord(uint32_t word) {
  uint8_t le[4] = {
    (uint8_t)(word & 0xFF),
    (uint8_t)((word >> 8) & 0xFF),
    (uint8_t)((word >> 16) & 0xFF),
    (uint8_t)((word >> 24) & 0xFF)
  };
  fpgaSpi.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(FPGA_CS, LOW);
  for (int b = 0; b < 4; b++) fpgaSpi.transfer(le[b]);
  digitalWrite(FPGA_CS, HIGH);
  fpgaSpi.endTransaction();
}

static int sendRiscvHexWords(const String& rawHex) {
  String cleaned = "";
  int words = 0;
  for (size_t i = 0; i <= rawHex.length(); i++) {
    char c = (i < rawHex.length()) ? rawHex[i] : ' ';
    bool isHex = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
    if (isHex) {
      cleaned += c;
      if (cleaned.length() == 8) {
        writeSingleRvWord((uint32_t)strtoul(cleaned.c_str(), nullptr, 16));
        cleaned = "";
        words++;
      }
    } else if (cleaned.length() > 0) {
      while (cleaned.length() < 8) cleaned = '0' + cleaned;
      writeSingleRvWord((uint32_t)strtoul(cleaned.c_str(), nullptr, 16));
      cleaned = "";
      words++;
    }
  }
  return words;
}

static void sendSysTelemetry() {
  size_t fsTotal = LittleFS.totalBytes();
  size_t fsUsed  = LittleFS.usedBytes();
  size_t fsFree  = (fsTotal > fsUsed) ? (fsTotal - fsUsed) : 0;
  uint32_t freeHeap = ESP.getFreeHeap();
  uint32_t maxAlloc = ESP.getMaxAllocHeap();
  uint32_t freePsram = ESP.getFreePsram();
  uint32_t cpuMhz = ESP.getCpuFreqMHz();
  uint32_t upSec = millis() / 1000UL;
  float tempC = readChipTempC();

  String chipModel = String(ESP.getChipModel()) + " r" + String(ESP.getChipRevision());
  uint32_t flashMb = ESP.getFlashChipSize() / (1024UL * 1024UL);
  uint32_t flashMhz = ESP.getFlashChipSpeed() / 1000000UL;
  String macAddr = WiFi.macAddress();
  String apIp = WiFi.softAPIP().toString();
  String staIp = (WiFi.status() == WL_CONNECTED) ? WiFi.localIP().toString() : "disconnected";

  String bsState = bitstreamLoaded ? ("Loaded (" + String((unsigned)bitstreamBytes) + " B)") : "None on FS";
  String oledState = oledReady ? ("Ready @ 0x" + String(oledAddr, HEX)) : "Not detected";
  String staSsid = (WiFi.status() == WL_CONNECTED) ? WiFi.SSID() : "AP Only";
  String staRssi = (WiFi.status() == WL_CONNECTED) ? (String(WiFi.RSSI()) + " dBm") : "N/A";
  int apCh = WiFi.channel();
  int apCli = WiFi.softAPgetStationNum();

  String payload = "HEAP:" + String(freeHeap) +
                   "|MAX_ALLOC:" + String(maxAlloc) +
                   "|PSRAM:" + String(freePsram) +
                   "|CPU:" + String(cpuMhz) + " MHz" +
                   "|TEMP:" + String(tempC, 1) +
                   "|UP:" + String(upSec) + "s" +
                   "|FS:" + String((unsigned)fsUsed) + "/" + String((unsigned)fsTotal) +
                   "|FS_FREE:" + String((unsigned)fsFree) +
                   "|CHIP:" + chipModel +
                   "|FLASH:" + String(flashMb) + "MB @ " + String(flashMhz) + "MHz" +
                   "|MAC:" + macAddr +
                   "|IPS:" + apIp + " / " + staIp +
                   "|BIT:" + bsState +
                   "|OLED:" + oledState +
                   "|STA_SSID:" + staSsid +
                   "|RSSI:" + staRssi +
                   "|AP_CH:" + String(apCh) +
                   "|AP_CLI:" + String(apCli) +
                   "|RUN:" + String(isRunning ? "1" : "0");
  ws.textAll("SYS:" + payload);
}

static void sendFsFileList() {
  String out = "";
  File root = LittleFS.open("/");
  if (root) {
    File f = root.openNextFile();
    while (f) {
      String fn = String(f.name());
      if (fn.startsWith("/")) fn = fn.substring(1);
      if (!f.isDirectory() && fn.length() > 0) {
        if (out.length()) out += "|";
        int coreFlag = isProtectedCoreFile(fn) ? 1 : 0;
        out += fn + ":" + String((unsigned)f.size()) + ":" + String(coreFlag);
      }
      f = root.openNextFile();
    }
  }
  ws.textAll("FS_LIST:" + out);
}

void sendNetStatus() {
  String ipStr = WiFi.softAPIP().toString();
  String staStr = (WiFi.status() == WL_CONNECTED) ? ("|STA:" + WiFi.localIP().toString()) : "";
  ws.textAll("NET:" + ipStr + staStr + "|CLI:" + String(WiFi.softAPgetStationNum()) + "|BLE:OFF");
}

void flushIoToWs() {
  String o = "", e = "", v = "";
  bool sendPrompt = false, sendDone = false;
  String pr = "";

  portENTER_CRITICAL(&outMux);
  if (pendingOut.length()) { o = pendingOut; pendingOut = ""; }
  if (pendingErr.length()) { e = pendingErr; pendingErr = ""; }
  if (pendingVars.length()) { v = pendingVars; pendingVars = ""; }
  if (inputPromptPending) { inputPromptPending = false; sendPrompt = true; pr = inputPromptStr; }
  if (vmDonePending) { vmDonePending = false; sendDone = true; }
  portEXIT_CRITICAL(&outMux);

  if (o.length()) {
    for (size_t i = 0; i < o.length(); i += 512) {
      size_t endIdx = (o.length() < i + 512) ? o.length() : (i + 512);
      ws.textAll("OUT:" + o.substring(i, endIdx));
      yield();
    }
  }
  if (e.length()) ws.textAll("ERR:" + e);
  if (v.length()) ws.textAll("VARS:" + v);
  if (sendPrompt) ws.textAll("INPUT:" + pr);
  if (sendDone) ws.textAll("DONE");
}

#define SEQ_MAX   24
#define DICT_MAX  16
#define SEQ_POOL  12
#define DICT_POOL 6
#define MAX_LINES 160

enum PyType { PY_NONE, PY_INT, PY_FLOAT, PY_STR, PY_BOOL, PY_LIST, PY_TUPLE, PY_SET, PY_DICT };
struct PySeqObj { String items[SEQ_MAX]; int count; };
struct PyDictObj { String keys[DICT_MAX]; String vals[DICT_MAX]; int count; };

class MicroPythonVM {
  PySeqObj seqPool[SEQ_POOL];
  int seqPoolUsed;
  PyDictObj dictPool[DICT_POOL];
  int dictPoolUsed;

public:
  struct PyVal {
    PyType type;
    long iVal;
    double fVal;
    String sVal;
    int refIdx;

    PyVal() : type(PY_NONE), iVal(0), fVal(0.0), sVal(""), refIdx(-1) {}
    static PyVal makeInt(long v)          { PyVal x; x.type = PY_INT;   x.iVal = v; x.fVal = (double)v; return x; }
    static PyVal makeFloat(double v)      { PyVal x; x.type = PY_FLOAT; x.fVal = v; x.iVal = (long)v; return x; }
    static PyVal makeStr(const String& s) { PyVal x; x.type = PY_STR;   x.sVal = s; return x; }
    static PyVal makeBool(bool b)         { PyVal x; x.type = PY_BOOL;  x.iVal = b ? 1 : 0; x.fVal = b ? 1.0 : 0.0; return x; }
    static PyVal makeSeqRef(PyType t, int idx) { PyVal x; x.type = t; x.refIdx = idx; return x; }
    static PyVal makeDictRef(int idx)     { PyVal x; x.type = PY_DICT;  x.refIdx = idx; return x; }
  };

private:
  struct PyVar { String name; PyVal val; int depth; };
  struct PyFunc { String name; String params[5]; int paramCount; int startLine; int endLine; };

  String lines[MAX_LINES];
  int lineCount;
  PyVar vars[36];
  int varCount;
  PyFunc funcs[8];
  int funcCount;
  bool hasError, returning, loopBreak, loopContinue;
  bool tooLong = false;
  int curLine = 0;
  String errMsg;
  int errLine, callDepth;
  PyVal retVal;

  bool isSeqType(PyType t) const { return t == PY_LIST || t == PY_TUPLE || t == PY_SET; }
  static bool isIdentChar(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'; }

  static bool splitTernary(const String& s, String& outTrue, String& outCond, String& outFalse) {
    int pDepth = 0, bDepth = 0, cDepth = 0; bool inS = false, inD = false;
    int ifStart = -1, ifEnd = -1, elseStart = -1, elseEnd = -1;
    for (int i = 0; i < (int)s.length(); i++) {
      char c = s[i];
      if (c == '\'' && !inD) { inS = !inS; continue; }
      if (c == '"' && !inS)  { inD = !inD; continue; }
      if (inS || inD) continue;
      if (c == '(') pDepth++; else if (c == ')') pDepth--;
      else if (c == '[') bDepth++; else if (c == ']') bDepth--;
      else if (c == '{') cDepth++; else if (c == '}') cDepth--;
      if (pDepth == 0 && bDepth == 0 && cDepth == 0) {
        if (ifStart < 0 && i + 2 <= (int)s.length() && s[i] == 'i' && s[i + 1] == 'f') {
          if ((i == 0 || !isIdentChar(s[i - 1])) && (i + 2 >= (int)s.length() || !isIdentChar(s[i + 2]))) {
            ifStart = i; ifEnd = i + 2; i += 1; continue;
          }
        }
        if (ifStart >= 0 && elseStart < 0 && i + 4 <= (int)s.length() &&
            s[i] == 'e' && s[i + 1] == 'l' && s[i + 2] == 's' && s[i + 3] == 'e') {
          if ((i == 0 || !isIdentChar(s[i - 1])) && (i + 4 >= (int)s.length() || !isIdentChar(s[i + 4]))) {
            elseStart = i; elseEnd = i + 4; i += 3; continue;
          }
        }
      }
    }
    if (ifStart > 0 && elseStart > ifEnd && elseEnd < (int)s.length()) {
      outTrue = s.substring(0, ifStart); outTrue.trim();
      outCond = s.substring(ifEnd, elseStart); outCond.trim();
      outFalse = s.substring(elseEnd); outFalse.trim();
      return outTrue.length() && outCond.length() && outFalse.length();
    }
    return false;
  }

  int findMatchingBracket(const String& s, int openIdx) {
    int depth = 0; bool inS = false, inD = false;
    for (int i = openIdx; i < (int)s.length(); i++) {
      char c = s[i];
      if (c == '\'' && !inD) { inS = !inS; continue; }
      if (c == '"' && !inS)  { inD = !inD; continue; }
      if (inS || inD) continue;
      if (c == '[') depth++;
      else if (c == ']' && --depth == 0) return i;
    }
    return -1;
  }

  int allocSeq() {
    if (seqPoolUsed >= SEQ_POOL) { fail(String("MemoryError: too many lists (limit ") + String(SEQ_POOL) + " per run)", curLine); return -1; }
    int idx = seqPoolUsed++; seqPool[idx].count = 0; return idx;
  }
  int allocDict() {
    if (dictPoolUsed >= DICT_POOL) { fail(String("MemoryError: too many dicts (limit ") + String(DICT_POOL) + " per run)", curLine); return -1; }
    int idx = dictPoolUsed++; dictPool[idx].count = 0; return idx;
  }

  bool truthy(const PyVal& v) const {
    if (v.type == PY_NONE) return false;
    if (v.type == PY_BOOL || v.type == PY_INT) return v.iVal != 0;
    if (v.type == PY_FLOAT) return v.fVal != 0.0;
    if (v.type == PY_STR) return v.sVal.length() > 0;
    if (isSeqType(v.type) && v.refIdx >= 0 && v.refIdx < seqPoolUsed) return seqPool[v.refIdx].count > 0;
    if (v.type == PY_DICT && v.refIdx >= 0 && v.refIdx < dictPoolUsed) return dictPool[v.refIdx].count > 0;
    return false;
  }

  double asNum(const PyVal& v) const {
    if (v.type == PY_FLOAT) return v.fVal;
    if (v.type == PY_INT || v.type == PY_BOOL) return (double)v.iVal;
    return v.sVal.toDouble();
  }

  long asInt(const PyVal& v) const {
    if (v.type == PY_FLOAT) return (long)v.fVal;
    if (v.type == PY_INT || v.type == PY_BOOL) return v.iVal;
    return v.sVal.toInt();
  }

  String toBinStr(long val) const {
    uint32_t u = (uint32_t)val;
    if (u == 0) return "0b0";
    String b = "";
    while (u > 0) { b = String((u & 1) ? '1' : '0') + b; u >>= 1; }
    return "0b" + b;
  }

  String repr(const PyVal& v) const {
    if (v.type == PY_NONE) return "None";
    if (v.type == PY_BOOL) return v.iVal ? "True" : "False";
    if (v.type == PY_INT)  return String(v.iVal);
    if (v.type == PY_FLOAT) return String(v.fVal, 2);
    if (v.type == PY_STR)  return v.sVal;
    if (isSeqType(v.type) && v.refIdx >= 0 && v.refIdx < seqPoolUsed) {
      const PySeqObj& lo = seqPool[v.refIdx];
      String r = (v.type == PY_TUPLE) ? "(" : "[";
      for (int i = 0; i < lo.count; i++) { if (i) r += ", "; r += lo.items[i]; }
      return r + ((v.type == PY_TUPLE) ? ")" : "]");
    }
    if (v.type == PY_DICT && v.refIdx >= 0 && v.refIdx < dictPoolUsed) {
      const PyDictObj& d = dictPool[v.refIdx];
      String r = "{";
      for (int i = 0; i < d.count; i++) { if (i) r += ", "; r += "'" + d.keys[i] + "': " + d.vals[i]; }
      return r + "}";
    }
    return "None";
  }

  String serialized(const PyVal& v) const { return (v.type == PY_STR) ? ("'" + v.sVal + "'") : repr(v); }

  PyVal fromSerialized(const String& raw) {
    String t = raw; t.trim();
    if (t == "None" || t == "") return PyVal::makeInt(0);
    if (t == "True") return PyVal::makeBool(true);
    if (t == "False") return PyVal::makeBool(false);
    if (t.length() >= 2 && ((t.startsWith("'") && t.endsWith("'")) || (t.startsWith("\"") && t.endsWith("\""))))
      return PyVal::makeStr(t.substring(1, t.length() - 1));
    if (t.startsWith("0x") || t.startsWith("0X")) return PyVal::makeInt(strtol(t.c_str(), nullptr, 16));
    if (t.startsWith("0b") || t.startsWith("0B")) return PyVal::makeInt(strtol(t.c_str() + 2, nullptr, 2));
    if (t.indexOf('.') >= 0) return PyVal::makeFloat(t.toDouble());
    return PyVal::makeInt(t.toInt());
  }

  void fail(const String& msg, int ln) { if (!hasError) { hasError = true; errMsg = msg; errLine = ln; } }

  int indentOf(const String& s) {
    int sp = 0;
    while (sp < (int)s.length() && (s[sp] == ' ' || s[sp] == '\t')) sp += (s[sp] == '\t') ? 4 : 1;
    return sp;
  }

  String stripComment(const String& s) {
    bool inS = false, inD = false;
    for (size_t i = 0; i < s.length(); i++) {
      char c = s[i];
      if (c == '\'' && !inD) inS = !inS;
      else if (c == '"' && !inS) inD = !inD;
      else if (c == '#' && !inS && !inD) return s.substring(0, i);
    }
    return s;
  }

  PyVal* findVar(const String& name) {
    for (int i = varCount - 1; i >= 0; i--) if (vars[i].name == name) return &vars[i].val;
    return nullptr;
  }

  void setVar(const String& name, const PyVal& v, int depth) {
    for (int i = varCount - 1; i >= 0; i--) {
      if (vars[i].name == name && vars[i].depth >= depth) { vars[i].val = v; return; }
    }
    if (varCount < 36) vars[varCount++] = {name, v, depth};
  }

  void popDepth(int depth) { while (varCount > 0 && vars[varCount - 1].depth > depth) varCount--; }

  int splitTopLevel(const String& expr, char sep, String out[], int maxOut) {
    int cnt = 0, pDepth = 0, bDepth = 0, cDepth = 0, sStart = 0; bool inS = false, inD = false;
    for (int i = 0; i <= (int)expr.length(); i++) {
      char c = (i < (int)expr.length()) ? expr[i] : sep;
      if (i < (int)expr.length()) {
        if (c == '\'' && !inD) { inS = !inS; continue; }
        if (c == '"' && !inS)  { inD = !inD; continue; }
        if (inS || inD) continue;
        if (c == '(') pDepth++; else if (c == ')') pDepth--;
        else if (c == '[') bDepth++; else if (c == ']') bDepth--;
        else if (c == '{') cDepth++; else if (c == '}') cDepth--;
      }
      if (c == sep && pDepth == 0 && bDepth == 0 && cDepth == 0) {
        if (cnt < maxOut) out[cnt++] = expr.substring(sStart, i);
        sStart = i + 1;
      }
    }
    return cnt;
  }

  String expandBraces(const String& raw, int ln) {
    String res = ""; int i = 0;
    while (i < (int)raw.length() && !hasError) {
      if (raw[i] == '{') {
        int depth = 1, j = i + 1;
        while (j < (int)raw.length() && depth > 0) { if (raw[j] == '{') depth++; else if (raw[j] == '}') depth--; j++; }
        if (depth == 0) {
          String inner = raw.substring(i + 1, j - 1); inner.trim();
          res += repr(evalExpr(inner, ln)); i = j; continue;
        }
      }
      res += raw[i++];
    }
    return res;
  }

  PyVal callBuiltinOrFunc(const String& fn, const String& argStr, int ln) {
    if (callDepth > 24) { fail("RecursionError", ln); return PyVal::makeInt(0); }
    String args[5]; int argc = argStr.length() ? splitTopLevel(argStr, ',', args, 5) : 0;

    if (fn == "len" && argc >= 1) {
      PyVal v0 = evalExpr(args[0], ln);
      if (v0.type == PY_STR) return PyVal::makeInt(v0.sVal.length());
      if (isSeqType(v0.type) && v0.refIdx >= 0) return PyVal::makeInt(seqPool[v0.refIdx].count);
      if (v0.type == PY_DICT && v0.refIdx >= 0) return PyVal::makeInt(dictPool[v0.refIdx].count);
      return PyVal::makeInt(0);
    }
    if (fn == "int" && argc >= 1)   return PyVal::makeInt(asInt(evalExpr(args[0], ln)));
    if (fn == "float" && argc >= 1) return PyVal::makeFloat(asNum(evalExpr(args[0], ln)));
    if (fn == "str" && argc >= 1)   return PyVal::makeStr(repr(evalExpr(args[0], ln)));
    if (fn == "bool" && argc >= 1)  return PyVal::makeBool(truthy(evalExpr(args[0], ln)));
    if (fn == "abs" && argc >= 1)   { PyVal v0 = evalExpr(args[0], ln); return (v0.type == PY_FLOAT) ? PyVal::makeFloat(fabs(v0.fVal)) : PyVal::makeInt(labs(asInt(v0))); }
    if (fn == "round" && argc >= 1) {
      double d = asNum(evalExpr(args[0], ln)); int nd = (argc >= 2) ? (int)asInt(evalExpr(args[1], ln)) : 0;
      if (nd <= 0) return PyVal::makeInt(lround(d));
      double p = pow(10.0, nd); return PyVal::makeFloat(round(d * p) / p);
    }
    if (fn == "hex" && argc >= 1) return PyVal::makeStr("0x" + String((uint32_t)asInt(evalExpr(args[0], ln)), HEX));
    if (fn == "bin" && argc >= 1) return PyVal::makeStr(toBinStr(asInt(evalExpr(args[0], ln))));
    if (fn == "input") {
      String pr = (argc >= 1) ? repr(evalExpr(args[0], ln)) : "> ";
      waitingInput = true;
      portENTER_CRITICAL(&outMux); inputPromptStr = pr; inputPromptPending = true; portEXIT_CRITICAL(&outMux);
      while (waitingInput && !stopRequested) { delay(10); yield(); }
      return PyVal::makeStr(stdinLine);
    }
    if (fn == "oled.init") {
      oledInitBus((argc >= 1) ? (uint8_t)asInt(evalExpr(args[0], ln)) : OLED_DEFAULT_ADDR,
                  (argc >= 2) ? (int)asInt(evalExpr(args[1], ln)) : oledSdaPin,
                  (argc >= 3) ? (int)asInt(evalExpr(args[2], ln)) : oledSclPin);
      return PyVal::makeBool(oledReady);
    }
    if (fn == "oled.clear") { if (!oledReady) oledInitBus(oledAddr, oledSdaPin, oledSclPin); oledClearBuf(); return PyVal::makeInt(0); }
    if (fn == "oled.text" && argc >= 1) {
      String txt = repr(evalExpr(args[0], ln));
      if (!oledReady) oledInitBus(oledAddr, oledSdaPin, oledSclPin);
      oledDrawText(txt, (argc >= 2) ? (int)asInt(evalExpr(args[1], ln)) : 0, (argc >= 3) ? (int)asInt(evalExpr(args[2], ln)) : 0);
      return PyVal::makeInt(0);
    }
    if (fn == "oled.pixel" && argc >= 2) {
      if (!oledReady) oledInitBus(oledAddr, oledSdaPin, oledSclPin);
      oledSetPixel((int)asInt(evalExpr(args[0], ln)), (int)asInt(evalExpr(args[1], ln)), (argc >= 3) ? truthy(evalExpr(args[2], ln)) : true);
      return PyVal::makeInt(0);
    }
    if (fn == "oled.rect" && argc >= 4) {
      if (!oledReady) oledInitBus(oledAddr, oledSdaPin, oledSclPin);
      oledDrawRect((int)asInt(evalExpr(args[0], ln)), (int)asInt(evalExpr(args[1], ln)), (int)asInt(evalExpr(args[2], ln)), (int)asInt(evalExpr(args[3], ln)), (argc >= 5) ? truthy(evalExpr(args[4], ln)) : true);
      return PyVal::makeInt(0);
    }
    if (fn == "oled.show") return PyVal::makeBool(oledFlushDisplay());
    if (fn == "i2c.scan") {
      Wire.end(); Wire.begin((argc >= 1) ? (int)asInt(evalExpr(args[0], ln)) : oledSdaPin, (argc >= 2) ? (int)asInt(evalExpr(args[1], ln)) : oledSclPin);
      int lIdx = allocSeq(); if (lIdx < 0) return PyVal::makeInt(0);
      for (uint8_t addr = 1; addr < 127 && seqPool[lIdx].count < SEQ_MAX; addr++) {
        Wire.beginTransmission(addr); if (Wire.endTransmission() == 0) seqPool[lIdx].items[seqPool[lIdx].count++] = String((int)addr);
      }
      return PyVal::makeSeqRef(PY_LIST, lIdx);
    }
    if (fn == "sensor.temp_c") return PyVal::makeFloat(readChipTempC());
    if (fn == "adc.read" && argc >= 1) return PyVal::makeInt(analogRead((int)asInt(evalExpr(args[0], ln))));
    if (fn == "pwm.write" && argc >= 2) {
      hwPwmWrite((int)asInt(evalExpr(args[0], ln)), (int)asInt(evalExpr(args[1], ln)), (argc >= 3) ? (int)asInt(evalExpr(args[2], ln)) : 1000);
      return PyVal::makeInt(0);
    }
    if (fn == "fpga.poke" && argc >= 2) return PyVal::makeInt(asInt(evalExpr(args[1], ln)) & 0xFF);
    if (fn == "fpga.peek" || fn == "fpga.sweep" || fn == "fpga.set_bits" || fn == "fpga.clear_bits" || fn == "fpga.write_regs") return PyVal::makeInt(0);

    if (fn == "gpio.read" && argc >= 1) {
      int pin = (int)asInt(evalExpr(args[0], ln)); pinMode(pin, (argc >= 2 && truthy(evalExpr(args[1], ln))) ? INPUT_PULLUP : INPUT);
      return PyVal::makeInt(digitalRead(pin));
    }
    if (fn == "gpio.write" && argc >= 2) {
      int pin = (int)asInt(evalExpr(args[0], ln)); bool hi = truthy(evalExpr(args[1], ln));
      pinMode(pin, OUTPUT); digitalWrite(pin, hi ? HIGH : LOW); return PyVal::makeInt(hi ? 1 : 0);
    }
    if (fn == "wifi.ip") return PyVal::makeStr(WiFi.softAPIP().toString());
    if (fn == "wifi.sta_ip") return PyVal::makeStr((WiFi.status() == WL_CONNECTED) ? WiFi.localIP().toString() : String(""));
    if (fn == "wifi.clients") return PyVal::makeInt(WiFi.softAPgetStationNum());
    if (fn == "wifi.connect" && argc >= 1) {
      unsigned long tmo = (argc >= 3) ? (unsigned long)asInt(evalExpr(args[2], ln)) : 8000UL;
      return PyVal::makeBool(wifiConnectSta(repr(evalExpr(args[0], ln)), (argc >= 2) ? repr(evalExpr(args[1], ln)) : String(""), tmo));
    }
    if (fn == "wifi.scan") {
      int n = WiFi.scanNetworks(); int lIdx = allocSeq(); if (lIdx < 0) return PyVal::makeInt(0);
      for (int i = 0; i < n && seqPool[lIdx].count < SEQ_MAX; i++) seqPool[lIdx].items[seqPool[lIdx].count++] = serialized(PyVal::makeStr(WiFi.SSID(i)));
      WiFi.scanDelete(); return PyVal::makeSeqRef(PY_LIST, lIdx);
    }
    if ((fn == "http.get" || fn == "http.post") && argc >= 1) {
      String url = repr(evalExpr(args[0], ln));
      if (!url.startsWith("http://")) { fail("ValueError: only http:// URLs are supported (no HTTPS)", ln); return PyVal::makeStr(""); }
      bool isPost = (fn == "http.post");
      String body = (isPost && argc >= 2) ? repr(evalExpr(args[1], ln)) : String("");
      return PyVal::makeStr(httpRequest(url, body, isPost));
    }
    if (fn == "json.get" && argc >= 2) {
      return PyVal::makeStr(jsonGet(repr(evalExpr(args[0], ln)), repr(evalExpr(args[1], ln))));
    }
    if (fn == "time.sleep" && argc >= 1) {
      unsigned long ms = (unsigned long)(asNum(evalExpr(args[0], ln)) * 1000.0), t0 = millis();
      while (millis() - t0 < ms && !stopRequested) { delay(10); yield(); }
      return PyVal::makeInt(0);
    }
    if (fn == "time.sleep_ms" && argc >= 1) {
      unsigned long ms = (unsigned long)asInt(evalExpr(args[0], ln)), t0 = millis();
      while (millis() - t0 < ms && !stopRequested) { delay(5); yield(); }
      return PyVal::makeInt(0);
    }
    if (fn == "time.ticks_ms") return PyVal::makeInt((long)millis());

    for (int i = 0; i < funcCount; i++) {
      if (funcs[i].name == fn) {
        int savedVars = varCount, fDepth = 50 + callDepth; callDepth++;
        for (int p = 0; p < funcs[i].paramCount; p++) {
          PyVal pv = (p < argc) ? evalExpr(args[p], ln) : PyVal::makeInt(0);
          if (hasError) { callDepth--; varCount = savedVars; return PyVal::makeInt(0); }
          setVar(funcs[i].params[p], pv, fDepth);
        }
        bool prevRet = returning; PyVal prevRetVal = retVal; returning = false; retVal = PyVal::makeInt(0);
        execRange(funcs[i].startLine, funcs[i].endLine, fDepth);
        PyVal out = returning ? retVal : PyVal::makeInt(0);
        returning = prevRet; retVal = prevRetVal; popDepth(fDepth - 1); varCount = savedVars; callDepth--; return out;
      }
    }
    fail("NameError: '" + fn + "' is not defined", ln);
    return PyVal::makeInt(0);
  }

  static bool isModuleName(const String& n) {
    return n == "oled" || n == "i2c" || n == "sensor" || n == "adc" || n == "pwm" || n == "fpga" ||
           n == "gpio" || n == "wifi" || n == "time" || n == "http" || n == "json" || n == "ble" ||
           n == "math" || n == "random";
  }

  PyVal keyToVal(const String& k) {
    bool num = k.length() > 0;
    int st = (num && k[0] == '-') ? 1 : 0;
    if (st >= (int)k.length()) num = false;
    for (int i = st; i < (int)k.length() && num; i++) if (k[i] < '0' || k[i] > '9') num = false;
    return num ? PyVal::makeInt(k.toInt()) : PyVal::makeStr(k);
  }

  int findOpenParenOfLast(const String& s) {
    int depth = 0; bool inS = false, inD = false;
    for (int i = (int)s.length() - 1; i >= 0; i--) {
      char c = s[i];
      if (c == '\'' && !inD) { inS = !inS; continue; }
      if (c == '"' && !inS)  { inD = !inD; continue; }
      if (inS || inD) continue;
      if (c == ')') depth++;
      else if (c == '(') { if (--depth == 0) return i; }
    }
    return -1;
  }

  PyVal callMethod(const String& recvStr, const String& meth, const String& argStr, int ln) {
    PyVal r = evalExpr(recvStr, ln);
    if (hasError) return PyVal::makeInt(0);
    String a[3]; int ac = argStr.length() ? splitTopLevel(argStr, ',', a, 3) : 0;

    if (r.type == PY_STR) {
      String sv = r.sVal;
      if (meth == "upper") { sv.toUpperCase(); return PyVal::makeStr(sv); }
      if (meth == "lower") { sv.toLowerCase(); return PyVal::makeStr(sv); }
      if (meth == "strip") { sv.trim(); return PyVal::makeStr(sv); }
      if (meth == "replace" && ac >= 2) { sv.replace(repr(evalExpr(a[0], ln)), repr(evalExpr(a[1], ln))); return PyVal::makeStr(sv); }
      if (meth == "startswith" && ac >= 1) return PyVal::makeBool(sv.startsWith(repr(evalExpr(a[0], ln))));
      if (meth == "endswith" && ac >= 1)   return PyVal::makeBool(sv.endsWith(repr(evalExpr(a[0], ln))));
      if (meth == "find" && ac >= 1)       return PyVal::makeInt(sv.indexOf(repr(evalExpr(a[0], ln))));
      if (meth == "split") {
        String delim = (ac >= 1) ? repr(evalExpr(a[0], ln)) : String(" ");
        if (!delim.length()) { fail("ValueError: empty separator", ln); return PyVal::makeInt(0); }
        int lIdx = allocSeq(); if (lIdx < 0) return PyVal::makeInt(0);
        int pos = 0;
        while (seqPool[lIdx].count < SEQ_MAX) {
          int idx = sv.indexOf(delim, pos);
          if (idx < 0) { seqPool[lIdx].items[seqPool[lIdx].count++] = serialized(PyVal::makeStr(sv.substring(pos))); break; }
          seqPool[lIdx].items[seqPool[lIdx].count++] = serialized(PyVal::makeStr(sv.substring(pos, idx)));
          pos = idx + delim.length();
        }
        return PyVal::makeSeqRef(PY_LIST, lIdx);
      }
      if (meth == "join" && ac >= 1) {
        PyVal l = evalExpr(a[0], ln); String out = "";
        if (isSeqType(l.type) && l.refIdx >= 0) {
          PySeqObj& lo = seqPool[l.refIdx];
          for (int k = 0; k < lo.count; k++) { if (k) out += sv; out += repr(fromSerialized(lo.items[k])); }
        }
        return PyVal::makeStr(out);
      }
    }

    if (r.type == PY_LIST && r.refIdx >= 0) {
      PySeqObj& lo = seqPool[r.refIdx];
      if (meth == "append" && ac >= 1) {
        PyVal v = evalExpr(a[0], ln); if (hasError) return PyVal::makeInt(0);
        if (lo.count >= SEQ_MAX) { fail(String("MemoryError: list full (max ") + String(SEQ_MAX) + " items)", ln); return PyVal::makeInt(0); }
        lo.items[lo.count++] = serialized(v); return PyVal::makeInt(0);
      }
      if (meth == "pop") {
        if (lo.count <= 0) { fail("IndexError: pop from empty list", ln); return PyVal::makeInt(0); }
        return fromSerialized(lo.items[--lo.count]);
      }
      if (meth == "clear") { lo.count = 0; return PyVal::makeInt(0); }
    }

    if (r.type == PY_DICT && r.refIdx >= 0) {
      PyDictObj& d = dictPool[r.refIdx];
      if (meth == "keys" || meth == "values") {
        int lIdx = allocSeq(); if (lIdx < 0) return PyVal::makeInt(0);
        for (int i = 0; i < d.count && seqPool[lIdx].count < SEQ_MAX; i++)
          seqPool[lIdx].items[seqPool[lIdx].count++] = (meth == "keys") ? serialized(keyToVal(d.keys[i])) : d.vals[i];
        return PyVal::makeSeqRef(PY_LIST, lIdx);
      }
      if (meth == "get" && ac >= 1) {
        String key = repr(evalExpr(a[0], ln));
        for (int i = 0; i < d.count; i++) if (d.keys[i] == key) return fromSerialized(d.vals[i]);
        return (ac >= 2) ? evalExpr(a[1], ln) : PyVal::makeInt(0);
      }
    }

    fail("AttributeError: no method '" + meth + "' for this value", ln);
    return PyVal::makeInt(0);
  }

  static int headerColon(const String& s) {
    int p = 0, b = 0, c = 0; bool inS = false, inD = false;
    for (int i = 0; i < (int)s.length(); i++) {
      char ch = s[i];
      if (ch == '\'' && !inD) { inS = !inS; continue; }
      if (ch == '"' && !inS)  { inD = !inD; continue; }
      if (inS || inD) continue;
      if (ch == '(') p++; else if (ch == ')') p--;
      else if (ch == '[') b++; else if (ch == ']') b--;
      else if (ch == '{') c++; else if (ch == '}') c--;
      else if (ch == ':' && p == 0 && b == 0 && c == 0) return i;
    }
    return -1;
  }

  void pushLine(const String& s) {
    if (lineCount >= MAX_LINES) { tooLong = true; return; }
    lines[lineCount++] = s;
  }

  void addSourceLine(const String& rawLine) {
    String code = stripComment(rawLine);
    String t = code; t.trim();
    if (t.length()) {
      int ind = indentOf(code);
      String pad = ""; for (int k = 0; k < ind; k++) pad += ' ';
      bool kw = t.startsWith("if ") || t.startsWith("elif ") || t.startsWith("while ") ||
                t.startsWith("for ") || t.startsWith("def ") || t.startsWith("else:");
      if (kw) {
        int c = headerColon(t);
        if (c > 0 && c < (int)t.length() - 1) {
          String rest = t.substring(c + 1); rest.trim();
          if (rest.length()) {
            pushLine(pad + t.substring(0, c + 1));
            String parts[8]; int n = splitTopLevel(rest, ';', parts, 8);
            for (int k = 0; k < n; k++) {
              String part = parts[k]; part.trim();
              if (part.length()) addSourceLine(pad + "    " + part);
            }
            return;
          }
        }
      } else {
        String parts[8]; int n = splitTopLevel(t, ';', parts, 8);
        if (n > 1) {
          for (int k = 0; k < n; k++) {
            String part = parts[k]; part.trim();
            if (part.length()) pushLine(pad + part);
          }
          return;
        }
      }
    }
    pushLine(rawLine);
  }

  PyVal evalAtom(const String& raw, int ln) {
    if (hasError) return PyVal::makeInt(0);
    String s = raw; s.trim();
    if (!s.length()) return PyVal::makeInt(0);
    if (s == "True") return PyVal::makeBool(true);
    if (s == "False") return PyVal::makeBool(false);
    if (s == "None") return PyVal::makeInt(0);
    if (s.startsWith("not ")) return PyVal::makeBool(!truthy(evalExpr(s.substring(4), ln)));

    bool isFStr = false;
    if ((s.startsWith("f\"") && s.endsWith("\"")) || (s.startsWith("f'") && s.endsWith("'"))) { isFStr = true; s = s.substring(1); }
    if (s.length() >= 2 && ((s.startsWith("\"") && s.endsWith("\"")) || (s.startsWith("'") && s.endsWith("'")))) {
      String body = s.substring(1, s.length() - 1); body.replace("\\n", "\n"); body.replace("\\t", "\t");
      if (isFStr) body = expandBraces(body, ln);
      return PyVal::makeStr(body);
    }

    if (s.startsWith("[") && s.endsWith("]") && findMatchingBracket(s, 0) == (int)s.length() - 1) {
      int lIdx = allocSeq(); if (lIdx < 0) return PyVal::makeInt(0);
      String inner = s.substring(1, s.length() - 1); inner.trim();
      if (inner.length()) {
        String els[SEQ_MAX]; int n = splitTopLevel(inner, ',', els, SEQ_MAX);
        for (int i = 0; i < n && !hasError && seqPool[lIdx].count < SEQ_MAX; i++)
          seqPool[lIdx].items[seqPool[lIdx].count++] = serialized(evalExpr(els[i], ln));
      }
      return PyVal::makeSeqRef(PY_LIST, lIdx);
    }

    if (s.startsWith("{") && s.endsWith("}")) {
      String inner = s.substring(1, s.length() - 1); inner.trim();
      int dIdx = allocDict(); if (dIdx < 0) return PyVal::makeInt(0);
      if (inner.length()) {
        String parts[DICT_MAX]; int n = splitTopLevel(inner, ',', parts, DICT_MAX);
        for (int i = 0; i < n && !hasError && dictPool[dIdx].count < DICT_MAX; i++) {
          int col = parts[i].indexOf(':');
          if (col > 0) {
            int c = dictPool[dIdx].count++;
            dictPool[dIdx].keys[c] = repr(evalExpr(parts[i].substring(0, col), ln));
            dictPool[dIdx].vals[c] = serialized(evalExpr(parts[i].substring(col + 1), ln));
          }
        }
      }
      return PyVal::makeDictRef(dIdx);
    }

    int lp = s.indexOf('(');
    if (s.endsWith(")")) {
      int op = findOpenParenOfLast(s);
      if (op > 0) {
        String head = s.substring(0, op); head.trim();
        int d = head.lastIndexOf('.');
        if (d > 0) {
          String meth = head.substring(d + 1); meth.trim();
          String recv = head.substring(0, d); recv.trim();
          bool ident = meth.length() > 0;
          for (int k = 0; k < (int)meth.length() && ident; k++) if (!isIdentChar(meth[k])) ident = false;
          if (ident && recv.length() && !isModuleName(recv))
            return callMethod(recv, meth, s.substring(op + 1, s.length() - 1), ln);
        }
      }
    }

    if (lp > 0 && s.endsWith(")")) {
      String fn = s.substring(0, lp); fn.trim();
      return callBuiltinOrFunc(fn, s.substring(lp + 1, s.length() - 1), ln);
    }

    int lb = s.indexOf('[');
    if (lb > 0 && s.endsWith("]") && findMatchingBracket(s, lb) == (int)s.length() - 1) {
      String name = s.substring(0, lb); name.trim();
      String sub = s.substring(lb + 1, s.length() - 1);
      PyVal* pv = findVar(name);
      if (!pv) { fail("NameError: '" + name + "' is not defined", ln); return PyVal::makeInt(0); }
      PyVal idxVal = evalExpr(sub, ln);
      if (isSeqType(pv->type) && pv->refIdx >= 0) {
        PySeqObj& lo = seqPool[pv->refIdx]; int idx = (int)asInt(idxVal);
        if (idx < 0) idx += lo.count;
        if (idx >= 0 && idx < lo.count) return fromSerialized(lo.items[idx]);
        fail("IndexError", ln); return PyVal::makeInt(0);
      }
      if (pv->type == PY_DICT && pv->refIdx >= 0) {
        PyDictObj& d = dictPool[pv->refIdx]; String key = repr(idxVal);
        for (int i = 0; i < d.count; i++) if (d.keys[i] == key) return fromSerialized(d.vals[i]);
        fail("KeyError: '" + key + "'", ln); return PyVal::makeInt(0);
      }
    }

    if (s.startsWith("(") && s.endsWith(")")) return evalExpr(s.substring(1, s.length() - 1), ln);
    if (s.startsWith("0x") || s.startsWith("0X")) return PyVal::makeInt(strtol(s.c_str(), nullptr, 16));
    if (s.startsWith("0b") || s.startsWith("0B")) return PyVal::makeInt(strtol(s.c_str() + 2, nullptr, 2));
    if (isdigit(s[0]) || (s[0] == '-' && s.length() > 1 && isdigit(s[1]))) {
      return (s.indexOf('.') >= 0) ? PyVal::makeFloat(s.toDouble()) : PyVal::makeInt(s.toInt());
    }
    PyVal* pv = findVar(s);
    if (pv) return *pv;
    fail("NameError: '" + s + "' is not defined", ln);
    return PyVal::makeInt(0);
  }

  int findTopBinaryOp(const String& s, const char* ops[], int opCount) {
    int pDepth = 0, bDepth = 0, cDepth = 0; bool inS = false, inD = false;
    for (int i = (int)s.length() - 1; i >= 0; i--) {
      char c = s[i];
      if (c == '\'' && !inD) { inS = !inS; continue; }
      if (c == '"' && !inS)  { inD = !inD; continue; }
      if (inS || inD) continue;
      if (c == ')') pDepth++; else if (c == '(') pDepth--;
      else if (c == ']') bDepth++; else if (c == '[') bDepth--;
      else if (c == '}') cDepth++; else if (c == '{') cDepth--;
      if (pDepth != 0 || bDepth != 0 || cDepth != 0) continue;
      for (int k = 0; k < opCount; k++) {
        int olen = strlen(ops[k]);
        if (i + olen <= (int)s.length() && s.substring(i, i + olen) == ops[k]) {
          if (strcmp(ops[k], "=") == 0 && ((i > 0 && (s[i - 1] == '=' || s[i - 1] == '!' || s[i - 1] == '<' || s[i - 1] == '>' || s[i - 1] == '+' || s[i - 1] == '-')) || (i + 1 < (int)s.length() && s[i + 1] == '='))) continue;
          if (strcmp(ops[k], "-") == 0 && i == 0) continue;
          return i;
        }
      }
    }
    return -1;
  }

  PyVal evalExpr(const String& raw, int ln) {
    if (hasError) return PyVal::makeInt(0);
    String s = raw; s.trim();
    if (!s.length()) return PyVal::makeInt(0);

    String tE, cE, fE;
    if (splitTernary(s, tE, cE, fE)) {
      bool ok = truthy(evalExpr(cE, ln));
      return hasError ? PyVal::makeInt(0) : (ok ? evalExpr(tE, ln) : evalExpr(fE, ln));
    }

    const char* logOps[] = {" or ", " and "};
    int idx = findTopBinaryOp(s, logOps, 2);
    if (idx > 0) {
      PyVal L = evalExpr(s.substring(0, idx), ln);
      if (s.startsWith(" or ", idx)) return PyVal::makeBool(truthy(L) || truthy(evalExpr(s.substring(idx + 4), ln)));
      return PyVal::makeBool(truthy(L) && truthy(evalExpr(s.substring(idx + 5), ln)));
    }

    const char* cmpOps[] = {"==", "!=", "<=", ">=", "<", ">", " in "};
    idx = findTopBinaryOp(s, cmpOps, 7);
    if (idx > 0) {
      String op = s.startsWith(" in ", idx) ? String(" in ") :
        ((s.startsWith("==", idx) || s.startsWith("!=", idx) || s.startsWith("<=", idx) || s.startsWith(">=", idx)) ? s.substring(idx, idx + 2) : s.substring(idx, idx + 1));
      PyVal L = evalExpr(s.substring(0, idx), ln), R = evalExpr(s.substring(idx + op.length()), ln);
      bool res = false;
      if (op == " in ") {
        if (R.type == PY_STR) res = (R.sVal.indexOf(repr(L)) >= 0);
        else if (isSeqType(R.type) && R.refIdx >= 0) {
          String needle = serialized(L); const PySeqObj& lo = seqPool[R.refIdx];
          for (int k = 0; k < lo.count; k++) if (lo.items[k] == needle) { res = true; break; }
        } else if (R.type == PY_DICT && R.refIdx >= 0) {
          String needle = repr(L); const PyDictObj& dd = dictPool[R.refIdx];
          for (int k = 0; k < dd.count; k++) if (dd.keys[k] == needle) { res = true; break; }
        }
      } else if (L.type == PY_STR || R.type == PY_STR) {
        if (op == "==") res = (repr(L) == repr(R)); else if (op == "!=") res = (repr(L) != repr(R));
      } else {
        double lv = asNum(L), rv = asNum(R);
        if (op == "==") res = (lv == rv); else if (op == "!=") res = (lv != rv);
        else if (op == "<=") res = (lv <= rv); else if (op == ">=") res = (lv >= rv);
        else if (op == "<") res = (lv < rv); else if (op == ">") res = (lv > rv);
      }
      return PyVal::makeBool(res);
    }

    const char* bitOps[] = {"&", "|", "^"};
    idx = findTopBinaryOp(s, bitOps, 3);
    if (idx > 0) {
      long lv = asInt(evalExpr(s.substring(0, idx), ln)), rv = asInt(evalExpr(s.substring(idx + 1), ln));
      return PyVal::makeInt(s[idx] == '&' ? (lv & rv) : (s[idx] == '|' ? (lv | rv) : (lv ^ rv)));
    }

    const char* addOps[] = {"+", "-"};
    idx = findTopBinaryOp(s, addOps, 2);
    if (idx > 0) {
      char op = s[idx]; PyVal L = evalExpr(s.substring(0, idx), ln), R = evalExpr(s.substring(idx + 1), ln);
      if (op == '+' && L.type == PY_STR) return PyVal::makeStr(L.sVal + repr(R));
      if (op == '+' && R.type == PY_STR) return PyVal::makeStr(repr(L) + R.sVal);
      if (L.type == PY_FLOAT || R.type == PY_FLOAT) return PyVal::makeFloat(op == '+' ? (asNum(L) + asNum(R)) : (asNum(L) - asNum(R)));
      return PyVal::makeInt(op == '+' ? (asInt(L) + asInt(R)) : (asInt(L) - asInt(R)));
    }

    const char* mulOps[] = {"//", "*", "/", "%"};
    idx = findTopBinaryOp(s, mulOps, 4);
    if (idx > 0) {
      String op = s.startsWith("//", idx) ? String("//") : s.substring(idx, idx + 1);
      PyVal L = evalExpr(s.substring(0, idx), ln), R = evalExpr(s.substring(idx + op.length()), ln);
      if (op == "//") { long d = asInt(R); if (d == 0) { fail("ZeroDivisionError", ln); return PyVal::makeInt(0); } return PyVal::makeInt(asInt(L) / d); }
      if (op == "%")  { long d = asInt(R); return PyVal::makeInt(d != 0 ? (asInt(L) % d) : 0); }
      if (op == "/")  { double d = asNum(R); if (d == 0.0) { fail("ZeroDivisionError", ln); return PyVal::makeInt(0); } return PyVal::makeFloat(asNum(L) / d); }
      return (L.type == PY_FLOAT || R.type == PY_FLOAT) ? PyVal::makeFloat(asNum(L) * asNum(R)) : PyVal::makeInt(asInt(L) * asInt(R));
    }
    return evalAtom(s, ln);
  }

  void handlePrint(const String& argStr, int ln) {
    if (!argStr.length()) { pyPrint("\n"); return; }
    String args[8]; int argc = splitTopLevel(argStr, ',', args, 8); String out = "";
    for (int i = 0; i < argc && !hasError; i++) { if (i > 0) out += " "; out += repr(evalExpr(args[i], ln)); }
    if (!hasError) pyPrint(out + "\n");
  }

  int blockEnd(int headerLine, int baseIndent) {
    int i = headerLine + 1;
    while (i < lineCount) {
      String clean = stripComment(lines[i]), trim = clean; trim.trim();
      if (trim.length() > 0 && indentOf(clean) <= baseIndent) break;
      i++;
    }
    return i;
  }

  void execRange(int startLn, int endLn, int depth) {
    int i = startLn;
    while (i < endLn && !hasError && !returning && !loopBreak && !loopContinue && !stopRequested) {
      delay(1); yield();
      String clean = stripComment(lines[i]), trim = clean; trim.trim();
      if (!trim.length()) { i++; continue; }
      int ind = indentOf(clean);
      curLine = i + 1;

      if (trim.startsWith("def ") && trim.endsWith(":")) {
        String sig = trim.substring(4, trim.length() - 1); sig.trim(); int lp = sig.indexOf('(');
        if (lp > 0 && sig.endsWith(")") && funcCount < 8) {
          PyFunc& fn = funcs[funcCount++]; fn.name = sig.substring(0, lp); fn.name.trim(); fn.paramCount = 0;
          String pStr = sig.substring(lp + 1, sig.length() - 1); pStr.trim();
          if (pStr.length()) { String ps[5]; int pc = splitTopLevel(pStr, ',', ps, 5); for (int k = 0; k < pc && fn.paramCount < 5; k++) { ps[k].trim(); fn.params[fn.paramCount++] = ps[k]; } }
          int bEnd = blockEnd(i, ind); fn.startLine = i + 1; fn.endLine = bEnd; i = bEnd; continue;
        }
      }
      if (trim == "pass") { i++; continue; }
      if (trim == "break") { loopBreak = true; return; }
      if (trim == "continue") { loopContinue = true; return; }
      if (trim.startsWith("return")) { String rE = trim.substring(6); rE.trim(); retVal = rE.length() ? evalExpr(rE, i + 1) : PyVal::makeInt(0); returning = true; return; }
      if (trim.startsWith("print(") && trim.endsWith(")")) { handlePrint(trim.substring(6, trim.length() - 1), i + 1); i++; continue; }

      if (trim.startsWith("if ") && trim.endsWith(":")) {
        bool matched = false; int cur = i;
        while (cur < endLn && !hasError && !returning && !loopBreak && !loopContinue && !stopRequested) {
          String cTrim = stripComment(lines[cur]); cTrim.trim(); int bEnd = blockEnd(cur, ind);
          if (!matched) {
            if (cTrim.startsWith("if ") && cTrim.endsWith(":")) { if (truthy(evalExpr(cTrim.substring(3, cTrim.length() - 1), cur + 1))) { matched = true; execRange(cur + 1, bEnd, depth + 1); } }
            else if (cTrim.startsWith("elif ") && cTrim.endsWith(":")) { if (truthy(evalExpr(cTrim.substring(5, cTrim.length() - 1), cur + 1))) { matched = true; execRange(cur + 1, bEnd, depth + 1); } }
            else if (cTrim == "else:") { matched = true; execRange(cur + 1, bEnd, depth + 1); }
          }
          cur = bEnd;
          if (cur >= endLn) break;
          String nextTrim = stripComment(lines[cur]); nextTrim.trim();
          if (indentOf(stripComment(lines[cur])) != ind || (!nextTrim.startsWith("elif ") && nextTrim != "else:")) break;
        }
        i = cur; continue;
      }

      if (trim.startsWith("while ") && trim.endsWith(":")) {
        String condExpr = trim.substring(6, trim.length() - 1); int bEnd = blockEnd(i, ind);
        while (!hasError && !returning && !stopRequested && truthy(evalExpr(condExpr, i + 1))) {
          loopContinue = false; execRange(i + 1, bEnd, depth + 1);
          if (loopBreak) { loopBreak = false; break; }
          loopContinue = false; delay(1); yield();
        }
        i = bEnd; continue;
      }

      if (trim.startsWith("for ") && trim.endsWith(":")) {
        String hdr = trim.substring(4, trim.length() - 1); int inPos = hdr.indexOf(" in ");
        if (inPos > 0) {
          String loopVar = hdr.substring(0, inPos); loopVar.trim();
          String iterExpr = hdr.substring(inPos + 4); iterExpr.trim(); int bEnd = blockEnd(i, ind);
          if (iterExpr.startsWith("range(") && iterExpr.endsWith(")")) {
            String rArgs[3]; int rc = splitTopLevel(iterExpr.substring(6, iterExpr.length() - 1), ',', rArgs, 3);
            long startV = 0, stopV = 0, stepV = 1;
            if (rc == 1) stopV = asInt(evalExpr(rArgs[0], i + 1));
            else if (rc >= 2) { startV = asInt(evalExpr(rArgs[0], i + 1)); stopV = asInt(evalExpr(rArgs[1], i + 1)); }
            if (rc >= 3) stepV = asInt(evalExpr(rArgs[2], i + 1));
            if (stepV == 0) stepV = 1;
            for (long v = startV; (stepV > 0 ? (v < stopV) : (v > stopV)) && !hasError && !returning && !stopRequested; v += stepV) {
              setVar(loopVar, PyVal::makeInt(v), depth); loopContinue = false; execRange(i + 1, bEnd, depth + 1);
              if (loopBreak) { loopBreak = false; break; }
              loopContinue = false; delay(1); yield();
            }
          } else {
            PyVal col = evalExpr(iterExpr, i + 1);
            if (isSeqType(col.type) && col.refIdx >= 0) {
              PySeqObj& lo = seqPool[col.refIdx];
              for (int k = 0; k < lo.count && !hasError && !returning && !stopRequested; k++) {
                setVar(loopVar, fromSerialized(lo.items[k]), depth); loopContinue = false; execRange(i + 1, bEnd, depth + 1);
                if (loopBreak) { loopBreak = false; break; }
                loopContinue = false; delay(1); yield();
              }
            } else if (col.type == PY_DICT && col.refIdx >= 0) {
              PyDictObj& dd = dictPool[col.refIdx];
              for (int k = 0; k < dd.count && !hasError && !returning && !stopRequested; k++) {
                setVar(loopVar, keyToVal(dd.keys[k]), depth); loopContinue = false; execRange(i + 1, bEnd, depth + 1);
                if (loopBreak) { loopBreak = false; break; }
                loopContinue = false; delay(1); yield();
              }
            } else if (col.type == PY_STR) {
              String src = col.sVal;
              for (int k = 0; k < (int)src.length() && !hasError && !returning && !stopRequested; k++) {
                setVar(loopVar, PyVal::makeStr(String(src[k])), depth); loopContinue = false; execRange(i + 1, bEnd, depth + 1);
                if (loopBreak) { loopBreak = false; break; }
                loopContinue = false; delay(1); yield();
              }
            } else if (!hasError) {
              fail("TypeError: object is not iterable", i + 1);
            }
          }
          i = bEnd; continue;
        }
      }

      const char* compOps[] = {" += ", " -= "};
      int cIdx = findTopBinaryOp(trim, compOps, 2);
      if (cIdx > 0) {
        char op = trim[cIdx + 1]; String lhs = trim.substring(0, cIdx); lhs.trim();
        PyVal rhs = evalExpr(trim.substring(cIdx + 4), i + 1); PyVal* pv = findVar(lhs);
        if (!pv) { fail("NameError: '" + lhs + "' is not defined", i + 1); i++; continue; }
        if (op == '+' && pv->type == PY_STR) pv->sVal += repr(rhs);
        else if (pv->type == PY_FLOAT || rhs.type == PY_FLOAT) *pv = PyVal::makeFloat(op == '+' ? (asNum(*pv) + asNum(rhs)) : (asNum(*pv) - asNum(rhs)));
        else *pv = PyVal::makeInt(op == '+' ? (asInt(*pv) + asInt(rhs)) : (asInt(*pv) - asInt(rhs)));
        i++; continue;
      }

      int lb = trim.indexOf('['), rb = (lb > 0) ? findMatchingBracket(trim, lb) : -1;
      int eqSub = (rb > lb) ? trim.indexOf('=', rb + 1) : -1;
      if (lb > 0 && rb > lb && eqSub > rb && trim[eqSub - 1] != '=' && trim[eqSub + 1] != '=') {
        String name = trim.substring(0, lb); name.trim();
        PyVal idxV = evalExpr(trim.substring(lb + 1, rb), i + 1), rhsV = evalExpr(trim.substring(eqSub + 1), i + 1);
        PyVal* pv = findVar(name);
        if (pv && pv->type == PY_DICT && pv->refIdx >= 0) {
          PyDictObj& d = dictPool[pv->refIdx]; String k = repr(idxV), sv = serialized(rhsV);
          bool found = false; for (int m = 0; m < d.count; m++) if (d.keys[m] == k) { d.vals[m] = sv; found = true; break; }
          if (!found && d.count < DICT_MAX) { int c = d.count++; d.keys[c] = k; d.vals[c] = sv; }
        }
        i++; continue;
      }

      static const char* eqOps[] = {"="};
      int eqPos = findTopBinaryOp(trim, eqOps, 1);
      if (eqPos > 0) {
        String lhs = trim.substring(0, eqPos); lhs.trim();
        PyVal rhs = evalExpr(trim.substring(eqPos + 1), i + 1);
        if (!hasError) setVar(lhs, rhs, depth);
        i++; continue;
      }

      evalExpr(trim, i + 1);
      i++;
    }
  }

public:
  void run(const String& code) {
    lineCount = 0; varCount = 0; funcCount = 0; callDepth = 0;
    seqPoolUsed = 0; dictPoolUsed = 0;
    hasError = false; errMsg = ""; errLine = 0; returning = false; loopBreak = false; loopContinue = false;

    tooLong = false; curLine = 0;
    int idx = 0;
    while (idx < (int)code.length() && !tooLong) {
      int nl = code.indexOf('\n', idx);
      String ln = (nl < 0) ? code.substring(idx) : code.substring(idx, nl);
      ln.replace("\r", "");
      addSourceLine(ln);
      if (nl < 0) break;
      idx = nl + 1;
    }
    if (tooLong) fail(String("SyntaxError: program too long (max ") + String(MAX_LINES) + " lines)", lineCount);

    execRange(0, lineCount, 0);
    if (hasError) pyErr("Line " + String(errLine) + ": " + errMsg + "\n");
    else if (stopRequested) pyErr("KeyboardInterrupt\n");

    String snap = "";
    for (int i = 0; i < varCount; i++) if (vars[i].depth == 0) snap += vars[i].name + " = " + repr(vars[i].val) + "\n";
    pySetVarsSnapshot(snap.length() ? snap : String(" "));
  }
};

MicroPythonVM pyVM;

void pyRunnerTask(void* param) {
  pyVM.run(scriptToRun);
  isRunning = false; stopRequested = false; waitingInput = false; vmDonePending = true;
  vTaskDelete(nullptr);
}

void onWsEvent(AsyncWebSocket* s, AsyncWebSocketClient* c, AwsEventType t, void* arg, uint8_t* data, size_t len) {
  if (t != WS_EVT_DATA) return;
  AwsFrameInfo* info = (AwsFrameInfo*)arg;
  if (info->opcode != WS_TEXT) return;
  if (info->index == 0) wsBuffer = "";
  for (size_t i = 0; i < len; i++) wsBuffer += (char)data[i];
  if ((info->index + len) < info->len || !info->final) return;

  String msg = wsBuffer; wsBuffer = "";
  if (msg.startsWith("STOP::")) { stopRequested = true; waitingInput = false; }
  else if (msg.startsWith("STDIN::")) { stdinLine = msg.substring(7); waitingInput = false; }
  else if (msg.startsWith("RUN::")) { if (!isRunning) { scriptToRun = msg.substring(5); runRequested = true; } }
  else if (msg.startsWith("SYS::")) {
    portENTER_CRITICAL(&ctrlMux);
    sysStatusPending = true;
    portEXIT_CRITICAL(&ctrlMux);
  }
  else if (msg.startsWith("FS_LIST::")) {
    portENTER_CRITICAL(&ctrlMux);
    fsListPending = true;
    portEXIT_CRITICAL(&ctrlMux);
  }
  else if (msg.startsWith("UPLOAD::")) {
    int sep = msg.indexOf("::", 8);
    if (sep > 8) {
      String fn = msg.substring(8, sep);
      String body = msg.substring(sep + 2);
      String res = saveUserFileSafe(fn, body);
      ws.textAll(res);
      portENTER_CRITICAL(&ctrlMux);
      fsListPending = true;
      sysStatusPending = true;
      portEXIT_CRITICAL(&ctrlMux);
    }
  }
  else if (msg.startsWith("DEL::")) {
    String fn = sanitizeFileName(msg.substring(5));
    if (fn.length()) {
      if (isProtectedCoreFile(fn)) {
        ws.textAll("ERR_FS:" + fn + " is a protected system file and cannot be deleted");
      } else {
        LittleFS.remove("/" + fn);
        ws.textAll("FS_OK:Deleted " + fn);
        portENTER_CRITICAL(&ctrlMux);
        fsListPending = true;
        sysStatusPending = true;
        portEXIT_CRITICAL(&ctrlMux);
      }
    }
  }
  else if (msg.startsWith("RV32::")) {
    portENTER_CRITICAL(&ctrlMux);
    pendingRvHex = msg.substring(6);
    rvSendPending = true;
    sysStatusPending = true;
    portEXIT_CRITICAL(&ctrlMux);
  }
  else if (msg.startsWith("NET::")) { sendNetStatus(); }
  else if (msg.startsWith("SAVE::")) {
    int sep = msg.indexOf("::", 6);
    if (sep > 6) {
      String fn = sanitizeFileName(msg.substring(6, sep));
      if (isProtectedCoreFile(fn)) {
        ws.textAll("ERR_FS:" + fn + " is protected and cannot be overwritten");
      } else {
        String res = saveUserFileSafe(fn, msg.substring(sep + 2));
        ws.textAll(res);
        portENTER_CRITICAL(&ctrlMux);
        fsListPending = true;
        sysStatusPending = true;
        portEXIT_CRITICAL(&ctrlMux);
      }
    }
  } else if (msg.startsWith("LIST::")) {
    String list = ""; File root = LittleFS.open("/"), f = root.openNextFile();
    while (f) { String fn = String(f.name()); if (fn.endsWith(".py")) list += (fn.startsWith("/") ? fn.substring(1) : fn) + "|"; f = root.openNextFile(); }
    ws.textAll("FILES:" + list);
  } else if (msg.startsWith("LOAD::")) {
    String fn = sanitizeFileName(msg.substring(6));
    if (fn.length() && LittleFS.exists("/" + fn)) {
      File f = LittleFS.open("/" + fn, "r");
      if (f) { String body = f.readString(); f.close(); ws.textAll("LOADED::" + fn + "::" + body); }
    }
  }
}

void processBoardRequests() {
  bool needSys = false;
  bool needFs = false;
  bool needRv = false;
  String rvHex = "";

  portENTER_CRITICAL(&ctrlMux);
  needSys = sysStatusPending;
  sysStatusPending = false;
  needFs = fsListPending;
  fsListPending = false;
  needRv = rvSendPending;
  rvSendPending = false;
  if (needRv) {
    rvHex = pendingRvHex;
    pendingRvHex = "";
  }
  portEXIT_CRITICAL(&ctrlMux);

  if (needRv) {
    int count = sendRiscvHexWords(rvHex);
    ws.textAll("RV_DONE:Sent " + String(count) + " x 32-bit word(s) over SPI to PicoRV32");
  }
  if (needFs) {
    sendFsFileList();
  }
  if (needSys) {
    sendSysTelemetry();
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println();
  Serial.println("[boot] Sketch Studio starting");

  WiFi.mode(WIFI_AP);
  bool apOk = WiFi.softAP(AP_SSID, AP_PASS);
  Serial.printf("[boot] softAP %s, IP %s\n", apOk ? "OK" : "FAILED", WiFi.softAPIP().toString().c_str());

  if (!LittleFS.begin(true)) Serial.println("[boot] LittleFS mount FAILED");

  ws.onEvent(onWsEvent);
  server.addHandler(&ws);
  server.on("/ping", HTTP_GET, [](AsyncWebServerRequest* r) {
    r->send(200, "text/plain", "ok");
  });
  server.on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest* r) { r->send(204); });
  uiAttach(server);
  server.begin();
  Serial.printf("[boot] HTTP server up, UI size %u bytes\n", (unsigned)strlen_P(index_html));

  oledInitBus(OLED_DEFAULT_ADDR, oledSdaPin, oledSclPin);
  Serial.printf("[boot] OLED %s\n", oledReady ? "ready" : "not found");

  Serial.println("[boot] Initializing FPGA...");
  fpga.begin();

  if (LittleFS.exists("/bitstream.bin")) {
    File f = LittleFS.open("/bitstream.bin", "r");
    size_t bLen = f ? f.size() : 0;
    if (f) f.close();

    if (bLen > 0) {
      Serial.printf("[boot] Flashing FPGA bitstream (%u bytes)...\n", (unsigned)bLen);
      fpga.flash("/bitstream.bin", bLen);
      bitstreamLoaded = true;
      bitstreamBytes = bLen;
      Serial.println("[boot] FPGA flash done");
    }
  } else {
    Serial.println("[boot] No /bitstream.bin on LittleFS (external/PicoRV32 bitstream mode)");
  }

  fpgaSpi.begin(FPGA_SCK, FPGA_MISO, FPGA_MOSI, FPGA_CS);
  pinMode(FPGA_CS, OUTPUT);
  digitalWrite(FPGA_CS, HIGH);

  sysStatusPending = true;
  fsListPending = true;
  Serial.println("[boot] ready");
}

void loop() {
  ws.cleanupClients();
  processBoardRequests();
  flushIoToWs();

  if (runRequested && !isRunning) {
    runRequested = false;
    isRunning = true;
    stopRequested = false;
    waitingInput = false;
    vmDonePending = false;

    xTaskCreatePinnedToCore(
      pyRunnerTask, "py_vm",
      24576, nullptr, 1, nullptr, 1
    );
  }

  delay(1);
}
            
