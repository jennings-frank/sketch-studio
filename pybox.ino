/*
 * ============================================================================
 * SHRIKE-FI SKETCH STUDIO (ESP32-S3 + FPGA)
 * ============================================================================
 * QUICK START FOR NEW USERS:
 * 1. Connect your phone/tablet to Wi-Fi hotspot:
 *      SSID: PYTHON-BOX   |   Password: 12345678
 * 2. Open browser to: http://192.168.4.1
 * 3. Write or pick a Sketch, set your pin numbers in Python, and tap "Run Sketch".
 *
 * IF YOU GET A PARTITION / IMAGE SIZE ERROR IN ARDUINODROID:
 * - Keep ENABLE_BLE_STACK as 0 below (smaller firmware size, fits standard partitions).
 * - Or in ArduinoDroid Settings, choose a "Huge APP" / larger app partition scheme.
 * ============================================================================
 */

// Set to 1 ONLY if you select a large/Huge-APP partition scheme in ArduinoDroid.
// Keeping it 0 ensures a compact build that boots cleanly on standard partitions.
#define ENABLE_BLE_STACK 0

#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <SPI.h>
#include <Wire.h>
#include <LittleFS.h>
#include <Shrike.h>
#include <math.h>
#include "bitstream.h"
#include "ui_html.h"

#if defined(ESP_PLATFORM)
#include "driver/temperature_sensor.h"
#endif

#if ENABLE_BLE_STACK && defined(__has_include)
#if __has_include(<BLEDevice.h>)
#define HAS_ESP_BLE 1
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#else
#define HAS_ESP_BLE 0
#endif
#else
#define HAS_ESP_BLE 0
#endif

// Wi-Fi SoftAP credentials (change if you want your own hotspot name/password)
const char* AP_SSID = "PYTHON-BOX";
const char* AP_PASS = "12345678";

// Default OLED I2C pins & address (users can also pass addr, sda, scl in oled.init())
static int oledSdaPin = 7;
static int oledSclPin = 6;
static const uint8_t OLED_DEFAULT_ADDR = 0x3C;

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");
ShrikeFlash fpga;

uint8_t fpgaRegs[16] = {0};
volatile bool stopRequested = false;
volatile bool runRequested = false;
volatile bool isRunning = false;
volatile bool waitingInput = false;
volatile bool vmDonePending = false;
volatile bool inputPromptPending = false;

String stdinLine = "";
String inputPromptStr = "> ";
String scriptToRun = "";
String wsBuffer = "";

portMUX_TYPE outMux = portMUX_INITIALIZER_UNLOCKED;
portMUX_TYPE fpgaMux = portMUX_INITIALIZER_UNLOCKED;
portMUX_TYPE bleMux = portMUX_INITIALIZER_UNLOCKED;
String pendingOut = "";
String pendingErr = "";
String pendingVars = "";

static uint8_t oledBuf[1024];
static uint8_t oledAddr = OLED_DEFAULT_ADDR;
static bool oledReady = false;

// --- Optional BLE UART Bridge ---
#define NUS_SERVICE_UUID        "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define NUS_CHARACTERISTIC_RX   "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define NUS_CHARACTERISTIC_TX   "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

static bool bleInitialized = false;
static volatile bool bleConnected = false;
static String bleDeviceName = "ShrikeFi-PyBox";
static String bleRxQueue = "";

#if HAS_ESP_BLE
static BLEServer* pBleServer = nullptr;
static BLECharacteristic* pBleTxChar = nullptr;

class PyBoxBleServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) override { bleConnected = true; }
  void onDisconnect(BLEServer* pServer) override {
    bleConnected = false;
    if (pServer) pServer->startAdvertising();
  }
};

class PyBoxBleRxCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pChar) override {
    String rxVal = String(pChar->getValue().c_str());
    if (rxVal.length() > 0) {
      portENTER_CRITICAL(&bleMux);
      bleRxQueue += rxVal;
      if (bleRxQueue.length() > 512) bleRxQueue = bleRxQueue.substring(bleRxQueue.length() - 512);
      portEXIT_CRITICAL(&bleMux);
    }
  }
};

static void bleInitBridge(const String& name) {
  bleDeviceName = name.length() ? name : String("ShrikeFi-PyBox");
  if (!bleInitialized) {
    BLEDevice::init(bleDeviceName.c_str());
    pBleServer = BLEDevice::createServer();
    pBleServer->setCallbacks(new PyBoxBleServerCallbacks());
    BLEService* pService = pBleServer->createService(NUS_SERVICE_UUID);
    pBleTxChar = pService->createCharacteristic(
      NUS_CHARACTERISTIC_TX,
      BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
    );
    pBleTxChar->addDescriptor(new BLE2902());
    BLECharacteristic* pRxChar = pService->createCharacteristic(
      NUS_CHARACTERISTIC_RX,
      BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR
    );
    pRxChar->setCallbacks(new PyBoxBleRxCallbacks());
    pService->start();
    BLEAdvertising* pAdv = BLEDevice::getAdvertising();
    pAdv->addServiceUUID(NUS_SERVICE_UUID);
    pAdv->setScanResponse(true);
    BLEDevice::startAdvertising();
    bleInitialized = true;
  } else {
    BLEDevice::startAdvertising();
  }
}

static bool bleSendMsg(const String& msg) {
  if (!bleInitialized || !pBleTxChar) return false;
  pBleTxChar->setValue(msg.c_str());
  if (bleConnected) pBleTxChar->notify();
  return true;
}

static String blePollMsg() {
  String out = "";
  portENTER_CRITICAL(&bleMux);
  out = bleRxQueue;
  bleRxQueue = "";
  portEXIT_CRITICAL(&bleMux);
  return out;
}
#else
static void bleInitBridge(const String& name) {
  bleDeviceName = name.length() ? name : String("ShrikeFi-PyBox");
  bleInitialized = false;
}
static bool bleSendMsg(const String& msg) { (void)msg; return false; }
static String blePollMsg() { return ""; }
#endif

// --- Hardware PWM (LEDC) Helper ---
static void hwPwmWrite(int pin, int duty0to255, int freqHz) {
  if (duty0to255 < 0) duty0to255 = 0;
  if (duty0to255 > 255) duty0to255 = 255;
  if (freqHz <= 0) freqHz = 1000;
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcDetach(pin);
  ledcAttach(pin, (uint32_t)freqHz, 8);
  ledcWrite(pin, (uint32_t)duty0to255);
#else
  const int ch = 0;
  ledcSetup(ch, (double)freqHz, 8);
  ledcAttachPin(pin, ch);
  ledcWrite(ch, (uint32_t)duty0to255);
#endif
}

static void oledCmd(uint8_t cmd) {
  Wire.beginTransmission(oledAddr);
  Wire.write(0x00);
  Wire.write(cmd);
  Wire.endTransmission();
}

// Re-initializes I2C on explicit SDA/SCL pins (default arguments live in declaration only)
static void oledInitBus(uint8_t addr, int sdaPin, int sclPin) {
  oledAddr = addr;
  if (sdaPin >= 0) oledSdaPin = sdaPin;
  if (sclPin >= 0) oledSclPin = sclPin;
  Wire.end();
  Wire.begin(oledSdaPin, oledSclPin);
  Wire.beginTransmission(oledAddr);
  if (Wire.endTransmission() != 0) {
    oledReady = false;
    return;
  }
  const uint8_t initSeq[] = {
    0xAE, 0x20, 0x00, 0xB0, 0xC8, 0x00, 0x10, 0x40,
    0x81, 0x7F, 0xA1, 0xA6, 0xA8, 0x3F, 0xA4, 0xD3,
    0x00, 0xD5, 0x80, 0xD9, 0xF1, 0xDA, 0x12, 0xDB,
    0x40, 0x8D, 0x14, 0xAF
  };
  for (size_t i = 0; i < sizeof(initSeq); i++) {
    oledCmd(initSeq[i]);
  }
  memset(oledBuf, 0, sizeof(oledBuf));
  oledReady = true;
}

static void oledClearBuf() {
  memset(oledBuf, 0, sizeof(oledBuf));
}

static void oledSetPixel(int x, int y, bool on) {
  if (x < 0 || x >= 128 || y < 0 || y >= 64) return;
  uint8_t& b = oledBuf[(y / 8) * 128 + x];
  uint8_t mask = (uint8_t)(1 << (y % 8));
  if (on) b |= mask;
  else b &= (uint8_t)(~mask);
}

static void oledDrawRect(int x, int y, int w, int h, bool on) {
  if (w <= 0 || h <= 0) return;
  for (int i = 0; i < w; i++) {
    oledSetPixel(x + i, y, on);
    oledSetPixel(x + i, y + h - 1, on);
  }
  for (int j = 0; j < h; j++) {
    oledSetPixel(x, y + j, on);
    oledSetPixel(x + w - 1, y + j, on);
  }
}

static uint8_t glyphByte(char ch, uint8_t col) {
  if (col >= 5) return 0;
  switch (ch) {
    case ' ': { static const uint8_t g[5] = {0,0,0,0,0}; return g[col]; }
    case '!': { static const uint8_t g[5] = {0,0,0x5F,0,0}; return g[col]; }
    case ':': { static const uint8_t g[5] = {0,0x36,0x36,0,0}; return g[col]; }
    case '-': { static const uint8_t g[5] = {0x08,0x08,0x08,0x08,0x08}; return g[col]; }
    case '.': { static const uint8_t g[5] = {0,0x60,0x60,0,0}; return g[col]; }
    case '/': { static const uint8_t g[5] = {0x20,0x10,0x08,0x04,0x02}; return g[col]; }
    case '=': { static const uint8_t g[5] = {0x14,0x14,0x14,0x14,0x14}; return g[col]; }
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
    case 'A': case 'a': { static const uint8_t g[5] = {0x7E,0x11,0x11,0x11,0x7E}; return g[col]; }
    case 'B': case 'b': { static const uint8_t g[5] = {0x7F,0x49,0x49,0x49,0x36}; return g[col]; }
    case 'C': case 'c': { static const uint8_t g[5] = {0x3E,0x41,0x41,0x41,0x22}; return g[col]; }
    case 'D': case 'd': { static const uint8_t g[5] = {0x7F,0x41,0x41,0x22,0x1C}; return g[col]; }
    case 'E': case 'e': { static const uint8_t g[5] = {0x7F,0x49,0x49,0x49,0x41}; return g[col]; }
    case 'F': case 'f': { static const uint8_t g[5] = {0x7F,0x09,0x09,0x09,0x01}; return g[col]; }
    case 'G': case 'g': { static const uint8_t g[5] = {0x3E,0x41,0x49,0x49,0x7A}; return g[col]; }
    case 'H': case 'h': { static const uint8_t g[5] = {0x7F,0x08,0x08,0x08,0x7F}; return g[col]; }
    case 'I': case 'i': { static const uint8_t g[5] = {0,0x41,0x7F,0x41,0}; return g[col]; }
    case 'J': case 'j': { static const uint8_t g[5] = {0x20,0x40,0x41,0x3F,0x01}; return g[col]; }
    case 'K': case 'k': { static const uint8_t g[5] = {0x7F,0x08,0x14,0x22,0x41}; return g[col]; }
    case 'L': case 'l': { static const uint8_t g[5] = {0x7F,0x40,0x40,0x40,0x40}; return g[col]; }
    case 'M': case 'm': { static const uint8_t g[5] = {0x7F,0x02,0x0C,0x02,0x7F}; return g[col]; }
    case 'N': case 'n': { static const uint8_t g[5] = {0x7F,0x04,0x08,0x10,0x7F}; return g[col]; }
    case 'O': case 'o': { static const uint8_t g[5] = {0x3E,0x41,0x41,0x41,0x3E}; return g[col]; }
    case 'P': case 'p': { static const uint8_t g[5] = {0x7F,0x11,0x11,0x11,0x0E}; return g[col]; }
    case 'Q': case 'q': { static const uint8_t g[5] = {0x3E,0x41,0x51,0x21,0x5E}; return g[col]; }
    case 'R': case 'r': { static const uint8_t g[5] = {0x7F,0x11,0x11,0x19,0x66}; return g[col]; }
    case 'S': case 's': { static const uint8_t g[5] = {0x46,0x49,0x49,0x49,0x31}; return g[col]; }
    case 'T': case 't': { static const uint8_t g[5] = {0x01,0x01,0x7F,0x01,0x01}; return g[col]; }
    case 'U': case 'u': { static const uint8_t g[5] = {0x3F,0x40,0x40,0x40,0x3F}; return g[col]; }
    case 'V': case 'v': { static const uint8_t g[5] = {0x1F,0x20,0x40,0x20,0x1F}; return g[col]; }
    case 'W': case 'w': { static const uint8_t g[5] = {0x3F,0x40,0x38,0x40,0x3F}; return g[col]; }
    case 'X': case 'x': { static const uint8_t g[5] = {0x63,0x14,0x08,0x14,0x63}; return g[col]; }
    case 'Y': case 'y': { static const uint8_t g[5] = {0x07,0x08,0x70,0x08,0x07}; return g[col]; }
    case 'Z': case 'z': { static const uint8_t g[5] = {0x61,0x51,0x49,0x45,0x43}; return g[col]; }
    default:            { static const uint8_t g[5] = {0x7F,0x41,0x41,0x41,0x7F}; return g[col]; }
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
        if ((bits >> row) & 0x01) {
          oledSetPixel(curX + col, y + row, true);
        }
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

static float readChipTempC() {
#if defined(ESP_PLATFORM)
  float outC = 28.5f;
  temperature_sensor_handle_t tempHandle = NULL;
  temperature_sensor_config_t cfg = TEMPERATURE_SENSOR_CONFIG_DEFAULT(-10, 80);
  if (temperature_sensor_install(&cfg, &tempHandle) == ESP_OK) {
    temperature_sensor_enable(tempHandle);
    temperature_sensor_get_celsius(tempHandle, &outC);
    temperature_sensor_disable(tempHandle);
    temperature_sensor_uninstall(tempHandle);
  }
  return outC;
#else
  return 28.5f;
#endif
}

void pyPrint(const String& s) {
  if (!s.length()) return;
  portENTER_CRITICAL(&outMux);
  pendingOut += s;
  portEXIT_CRITICAL(&outMux);
}

void pyErr(const String& s) {
  if (!s.length()) return;
  portENTER_CRITICAL(&outMux);
  pendingErr += s;
  portEXIT_CRITICAL(&outMux);
}

void pySetVarsSnapshot(const String& snap) {
  portENTER_CRITICAL(&outMux);
  pendingVars = snap;
  portEXIT_CRITICAL(&outMux);
}

uint8_t fpgaXferReg(uint8_t addr, uint8_t val, bool isWrite) {
  portENTER_CRITICAL(&fpgaMux);
  uint16_t frame = ((isWrite ? 1 : 0) << 15) | ((addr & 0x7F) << 8) | val;
  uint16_t resp = SPI.transfer16(frame);
  portEXIT_CRITICAL(&fpgaMux);
  return (uint8_t)(resp & 0xFF);
}

void sendFpgaSnapshot() {
  String csv = "";
  for (int i = 0; i < 8; i++) {
    fpgaRegs[i] = fpgaXferReg(i, 0, false);
    char b[8];
    snprintf(b, sizeof(b), "0x%02X%s", fpgaRegs[i], (i < 7) ? "," : "");
    csv += b;
  }
  ws.textAll("FPGA:" + csv);
}

void sendNetStatus() {
  String ipStr = WiFi.softAPIP().toString();
  int staCount = WiFi.softAPgetStationNum();
  String bleState = bleInitialized ? (bleConnected ? "BLE:CONN" : "BLE:ADV") : "BLE:OFF";
  ws.textAll("NET:" + ipStr + "|CLI:" + String(staCount) + "|" + bleState);
}

void flushIoToWs() {
  String o = "", e = "", v = "";
  bool sendPrompt = false;
  String pr = "";
  bool sendDone = false;

  portENTER_CRITICAL(&outMux);
  if (pendingOut.length()) { o = pendingOut; pendingOut = ""; }
  if (pendingErr.length()) { e = pendingErr; pendingErr = ""; }
  if (pendingVars.length()) { v = pendingVars; pendingVars = ""; }
  if (inputPromptPending) { inputPromptPending = false; sendPrompt = true; pr = inputPromptStr; }
  if (vmDonePending) { vmDonePending = false; sendDone = true; }
  portEXIT_CRITICAL(&outMux);

  if (o.length()) {
    const size_t CHUNK = 512;
    for (size_t i = 0; i < o.length(); i += CHUNK) {
      size_t endIdx = (o.length() < i + CHUNK) ? o.length() : (i + CHUNK);
      ws.textAll("OUT:" + o.substring(i, endIdx));
      yield();
    }
  }
  if (e.length()) ws.textAll("ERR:" + e);
  if (v.length()) ws.textAll("VARS:" + v);
  if (sendPrompt) ws.textAll("INPUT:" + pr);
  if (sendDone) ws.textAll("DONE");
}

enum PyType { PY_NONE, PY_INT, PY_FLOAT, PY_STR, PY_BOOL, PY_LIST, PY_TUPLE, PY_SET, PY_DICT };

struct PySeqObj { String items[16]; int count; };
struct PyDictObj { String keys[16]; String vals[16]; int count; };

class MicroPythonVM {
  PySeqObj seqPool[12];
  int seqPoolUsed;
  PyDictObj dictPool[8];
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
  struct PyFunc { String name; String params[6]; int paramCount; int startLine; int endLine; };

  String lines[180];
  int lineCount;
  PyVar vars[48];
  int varCount;
  PyFunc funcs[12];
  int funcCount;
  bool hasError;
  String errMsg;
  int errLine;
  bool returning;
  bool loopBreak;
  bool loopContinue;
  PyVal retVal;
  int callDepth;

  bool isSeqType(PyType t) const { return t == PY_LIST || t == PY_TUPLE || t == PY_SET; }

  int allocSeq() {
    if (seqPoolUsed >= 12) return -1;
    int idx = seqPoolUsed++;
    seqPool[idx].count = 0;
    return idx;
  }

  int allocDict() {
    if (dictPoolUsed >= 8) return -1;
    int idx = dictPoolUsed++;
    dictPool[idx].count = 0;
    return idx;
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
    while (u > 0) {
      b = String((u & 1) ? '1' : '0') + b;
      u >>= 1;
    }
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
      char openC = (v.type == PY_TUPLE) ? '(' : (v.type == PY_SET ? '{' : '[');
      char closeC = (v.type == PY_TUPLE) ? ')' : (v.type == PY_SET ? '}' : ']');
      String r = String(openC);
      for (int i = 0; i < lo.count; i++) { if (i) r += ", "; r += lo.items[i]; }
      return r + String(closeC);
    }
    if (v.type == PY_DICT && v.refIdx >= 0 && v.refIdx < dictPoolUsed) {
      const PyDictObj& d = dictPool[v.refIdx];
      String r = "{";
      for (int i = 0; i < d.count; i++) { if (i) r += ", "; r += "'" + d.keys[i] + "': " + d.vals[i]; }
      return r + "}";
    }
    return "None";
  }

  String serialized(const PyVal& v) const {
    if (v.type == PY_STR) return "'" + v.sVal + "'";
    return repr(v);
  }

  PyVal fromSerialized(const String& raw) {
    String t = raw; t.trim();
    if (t == "None" || t == "") return PyVal::makeInt(0);
    if (t == "True") return PyVal::makeBool(true);
    if (t == "False") return PyVal::makeBool(false);
    if (t.length() >= 2 && ((t.startsWith("'") && t.endsWith("'")) || (t.startsWith("\"") && t.endsWith("\"")))) {
      return PyVal::makeStr(t.substring(1, t.length() - 1));
    }
    if (t.startsWith("0x") || t.startsWith("0X")) return PyVal::makeInt(strtol(t.c_str(), nullptr, 16));
    if (t.startsWith("0b") || t.startsWith("0B")) return PyVal::makeInt(strtol(t.c_str() + 2, nullptr, 2));
    if (t.indexOf('.') >= 0) return PyVal::makeFloat(t.toDouble());
    return PyVal::makeInt(t.toInt());
  }

  void fail(const String& msg, int ln) {
    if (!hasError) { hasError = true; errMsg = msg; errLine = ln; }
  }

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
    if (varCount < 48) vars[varCount++] = {name, v, depth};
  }

  void popDepth(int depth) {
    while (varCount > 0 && vars[varCount - 1].depth > depth) varCount--;
  }

  int splitTopLevel(const String& expr, char sep, String out[], int maxOut) {
    int cnt = 0, pDepth = 0, bDepth = 0, cDepth = 0, sStart = 0;
    bool inS = false, inD = false;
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
    String res = "";
    int i = 0;
    while (i < (int)raw.length() && !hasError) {
      if (raw[i] == '{') {
        int depth = 1, j = i + 1;
        while (j < (int)raw.length() && depth > 0) {
          if (raw[j] == '{') depth++;
          else if (raw[j] == '}') depth--;
          j++;
        }
        if (depth == 0) {
          String inner = raw.substring(i + 1, j - 1);
          inner.trim();
          res += repr(evalExpr(inner, ln));
          i = j;
          continue;
        }
      }
      res += raw[i++];
    }
    return res;
  }

  PyVal callBuiltinOrFunc(const String& fn, const String& argStr, int ln) {
    if (callDepth > 32) { fail("RecursionError: max recursion depth exceeded", ln); return PyVal::makeInt(0); }
    String args[6];
    int argc = argStr.length() ? splitTopLevel(argStr, ',', args, 6) : 0;

    if (fn == "len" && argc >= 1) {
      PyVal v0 = evalExpr(args[0], ln);
      if (v0.type == PY_STR)  return PyVal::makeInt(v0.sVal.length());
      if (isSeqType(v0.type) && v0.refIdx >= 0) return PyVal::makeInt(seqPool[v0.refIdx].count);
      if (v0.type == PY_DICT && v0.refIdx >= 0) return PyVal::makeInt(dictPool[v0.refIdx].count);
      return PyVal::makeInt(0);
    }
    if (fn == "int" && argc >= 1)   return PyVal::makeInt(asInt(evalExpr(args[0], ln)));
    if (fn == "float" && argc >= 1) return PyVal::makeFloat(asNum(evalExpr(args[0], ln)));
    if (fn == "str" && argc >= 1)   return PyVal::makeStr(repr(evalExpr(args[0], ln)));
    if (fn == "bool" && argc >= 1)  return PyVal::makeBool(truthy(evalExpr(args[0], ln)));
    if (fn == "abs" && argc >= 1) {
      PyVal v0 = evalExpr(args[0], ln);
      return (v0.type == PY_FLOAT) ? PyVal::makeFloat(fabs(v0.fVal)) : PyVal::makeInt(labs(asInt(v0)));
    }
    if (fn == "round" && argc >= 1) {
      double d = asNum(evalExpr(args[0], ln));
      int nd = (argc >= 2) ? (int)asInt(evalExpr(args[1], ln)) : 0;
      if (nd <= 0) return PyVal::makeInt(lround(d));
      double p = pow(10.0, nd);
      return PyVal::makeFloat(round(d * p) / p);
    }
    if (fn == "sum" && argc >= 1) {
      PyVal v0 = evalExpr(args[0], ln);
      double acc = 0.0;
      bool isF = false;
      if (isSeqType(v0.type) && v0.refIdx >= 0) {
        const PySeqObj& lo = seqPool[v0.refIdx];
        for (int i = 0; i < lo.count; i++) {
          PyVal item = fromSerialized(lo.items[i]);
          if (item.type == PY_FLOAT) isF = true;
          acc += asNum(item);
        }
      }
      return isF ? PyVal::makeFloat(acc) : PyVal::makeInt((long)acc);
    }
    if (fn == "hex" && argc >= 1) return PyVal::makeStr("0x" + String((uint32_t)asInt(evalExpr(args[0], ln)), HEX));
    if (fn == "bin" && argc >= 1) return PyVal::makeStr(toBinStr(asInt(evalExpr(args[0], ln))));
    if (fn == "min" && argc >= 2) { PyVal v0 = evalExpr(args[0], ln), v1 = evalExpr(args[1], ln); return (asNum(v0) < asNum(v1)) ? v0 : v1; }
    if (fn == "max" && argc >= 2) { PyVal v0 = evalExpr(args[0], ln), v1 = evalExpr(args[1], ln); return (asNum(v0) > asNum(v1)) ? v0 : v1; }
    if (fn == "input") {
      String pr = (argc >= 1) ? repr(evalExpr(args[0], ln)) : "> ";
      waitingInput = true;
      portENTER_CRITICAL(&outMux);
      inputPromptStr = pr;
      inputPromptPending = true;
      portEXIT_CRITICAL(&outMux);
      while (waitingInput && !stopRequested) { delay(10); yield(); }
      return PyVal::makeStr(stdinLine);
    }

    if (fn == "oled.init") {
      uint8_t addr = (argc >= 1) ? (uint8_t)asInt(evalExpr(args[0], ln)) : OLED_DEFAULT_ADDR;
      int sda = (argc >= 2) ? (int)asInt(evalExpr(args[1], ln)) : oledSdaPin;
      int scl = (argc >= 3) ? (int)asInt(evalExpr(args[2], ln)) : oledSclPin;
      oledInitBus(addr, sda, scl);
      return PyVal::makeBool(oledReady);
    }
    if (fn == "oled.clear") {
      if (!oledReady) oledInitBus(oledAddr, oledSdaPin, oledSclPin);
      oledClearBuf();
      return PyVal::makeInt(0);
    }
    if (fn == "oled.text" && argc >= 1) {
      String txt = repr(evalExpr(args[0], ln));
      int x = (argc >= 2) ? (int)asInt(evalExpr(args[1], ln)) : 0;
      int y = (argc >= 3) ? (int)asInt(evalExpr(args[2], ln)) : 0;
      if (!oledReady) oledInitBus(oledAddr, oledSdaPin, oledSclPin);
      oledDrawText(txt, x, y);
      return PyVal::makeInt(0);
    }
    if (fn == "oled.pixel" && argc >= 2) {
      int x = (int)asInt(evalExpr(args[0], ln));
      int y = (int)asInt(evalExpr(args[1], ln));
      bool on = (argc >= 3) ? truthy(evalExpr(args[2], ln)) : true;
      if (!oledReady) oledInitBus(oledAddr, oledSdaPin, oledSclPin);
      oledSetPixel(x, y, on);
      return PyVal::makeInt(0);
    }
    if (fn == "oled.rect" && argc >= 4) {
      int x = (int)asInt(evalExpr(args[0], ln));
      int y = (int)asInt(evalExpr(args[1], ln));
      int w = (int)asInt(evalExpr(args[2], ln));
      int h = (int)asInt(evalExpr(args[3], ln));
      bool on = (argc >= 5) ? truthy(evalExpr(args[4], ln)) : true;
      if (!oledReady) oledInitBus(oledAddr, oledSdaPin, oledSclPin);
      oledDrawRect(x, y, w, h, on);
      return PyVal::makeInt(0);
    }
    if (fn == "oled.show") {
      return PyVal::makeBool(oledFlushDisplay());
    }

    if (fn == "i2c.scan") {
      int sda = (argc >= 1) ? (int)asInt(evalExpr(args[0], ln)) : oledSdaPin;
      int scl = (argc >= 2) ? (int)asInt(evalExpr(args[1], ln)) : oledSclPin;
      Wire.end();
      Wire.begin(sda, scl);
      int lIdx = allocSeq(); if (lIdx < 0) return PyVal::makeInt(0);
      for (uint8_t addr = 1; addr < 127 && seqPool[lIdx].count < 16; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
          seqPool[lIdx].items[seqPool[lIdx].count++] = String((int)addr);
        }
      }
      return PyVal::makeSeqRef(PY_LIST, lIdx);
    }

    if (fn == "sensor.temp_c") {
      return PyVal::makeFloat(readChipTempC());
    }
    if (fn == "sensor.read_pin" && argc >= 1) {
      int pin = (int)asInt(evalExpr(args[0], ln));
      bool usePullup = (argc >= 2) ? truthy(evalExpr(args[1], ln)) : false;
      pinMode(pin, usePullup ? INPUT_PULLUP : INPUT);
      return PyVal::makeInt(digitalRead(pin));
    }
    if (fn == "adc.read" && argc >= 1) {
      int pin = (int)asInt(evalExpr(args[0], ln));
      return PyVal::makeInt(analogRead(pin));
    }
    if (fn == "pwm.write" && argc >= 2) {
      int pin = (int)asInt(evalExpr(args[0], ln));
      int duty = (int)asInt(evalExpr(args[1], ln));
      int freq = (argc >= 3) ? (int)asInt(evalExpr(args[2], ln)) : 1000;
      hwPwmWrite(pin, duty, freq);
      return PyVal::makeInt(duty);
    }

    if (fn == "fpga.poke" && argc >= 2) {
      uint8_t r = asInt(evalExpr(args[0], ln)) & 0x0F;
      uint8_t v = asInt(evalExpr(args[1], ln)) & 0xFF;
      fpgaRegs[r] = v; fpgaXferReg(r, v, true);
      return PyVal::makeInt(v);
    }
    if (fn == "fpga.peek" && argc >= 1) {
      uint8_t r = asInt(evalExpr(args[0], ln)) & 0x0F;
      fpgaRegs[r] = fpgaXferReg(r, 0, false);
      return PyVal::makeInt(fpgaRegs[r]);
    }
    if (fn == "fpga.set_bits" && argc >= 2) {
      uint8_t r = asInt(evalExpr(args[0], ln)) & 0x0F;
      uint8_t mask = asInt(evalExpr(args[1], ln)) & 0xFF;
      uint8_t cur = fpgaXferReg(r, 0, false);
      uint8_t nextV = cur | mask;
      fpgaRegs[r] = nextV; fpgaXferReg(r, nextV, true);
      return PyVal::makeInt(nextV);
    }
    if (fn == "fpga.clear_bits" && argc >= 2) {
      uint8_t r = asInt(evalExpr(args[0], ln)) & 0x0F;
      uint8_t mask = asInt(evalExpr(args[1], ln)) & 0xFF;
      uint8_t cur = fpgaXferReg(r, 0, false);
      uint8_t nextV = cur & (uint8_t)(~mask);
      fpgaRegs[r] = nextV; fpgaXferReg(r, nextV, true);
      return PyVal::makeInt(nextV);
    }
    if (fn == "fpga.write_regs" && argc >= 1) {
      uint8_t startR = (argc >= 2) ? (asInt(evalExpr(args[1], ln)) & 0x0F) : 0;
      PyVal seq = evalExpr(args[0], ln);
      int written = 0;
      if (isSeqType(seq.type) && seq.refIdx >= 0) {
        const PySeqObj& lo = seqPool[seq.refIdx];
        for (int i = 0; i < lo.count && (startR + i) < 16; i++) {
          uint8_t v = (uint8_t)asInt(fromSerialized(lo.items[i])) & 0xFF;
          fpgaRegs[startR + i] = v;
          fpgaXferReg(startR + i, v, true);
          written++;
        }
      }
      return PyVal::makeInt(written);
    }
    if (fn == "fpga.sweep") {
      for (int i = 0; i < 8; i++) { uint8_t v = (i + 1) * 17; fpgaRegs[i] = v; fpgaXferReg(i, v, true); }
      return PyVal::makeInt(8);
    }

    if (fn == "gpio.read" && argc >= 1) {
      int pin = (int)asInt(evalExpr(args[0], ln));
      bool usePullup = (argc >= 2) ? truthy(evalExpr(args[1], ln)) : false;
      pinMode(pin, usePullup ? INPUT_PULLUP : INPUT);
      return PyVal::makeInt(digitalRead(pin));
    }
    if (fn == "gpio.write" && argc >= 2) {
      int pin = (int)asInt(evalExpr(args[0], ln)); bool hi = truthy(evalExpr(args[1], ln));
      pinMode(pin, OUTPUT); digitalWrite(pin, hi ? HIGH : LOW); return PyVal::makeInt(hi ? 1 : 0);
    }

    if (fn == "wifi.ip") return PyVal::makeStr(WiFi.softAPIP().toString());
    if (fn == "wifi.clients") return PyVal::makeInt(WiFi.softAPgetStationNum());
    if (fn == "wifi.scan") {
      int n = WiFi.scanNetworks();
      int lIdx = allocSeq(); if (lIdx < 0) return PyVal::makeInt(0);
      for (int i = 0; i < n && seqPool[lIdx].count < 16; i++) {
        seqPool[lIdx].items[seqPool[lIdx].count++] = serialized(PyVal::makeStr(WiFi.SSID(i)));
      }
      WiFi.scanDelete();
      return PyVal::makeSeqRef(PY_LIST, lIdx);
    }
    if (fn == "ble.init") {
      String devName = (argc >= 1) ? repr(evalExpr(args[0], ln)) : bleDeviceName;
      bleInitBridge(devName);
      return PyVal::makeBool(bleInitialized);
    }
    if (fn == "ble.connected") return PyVal::makeBool(bleConnected);
    if (fn == "ble.send" && argc >= 1) {
      return PyVal::makeBool(bleSendMsg(repr(evalExpr(args[0], ln))));
    }
    if (fn == "ble.poll") {
      return PyVal::makeStr(blePollMsg());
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
    if (fn == "random.randint" && argc >= 2) {
      long lo = asInt(evalExpr(args[0], ln)), hi = asInt(evalExpr(args[1], ln));
      return PyVal::makeInt((hi >= lo) ? random(lo, hi + 1) : lo);
    }
    if (fn == "math.sqrt" && argc >= 1) return PyVal::makeFloat(sqrt(max(0.0, asNum(evalExpr(args[0], ln)))));
    if (fn == "math.sin" && argc >= 1)  return PyVal::makeFloat(sin(asNum(evalExpr(args[0], ln))));
    if (fn == "math.cos" && argc >= 1)  return PyVal::makeFloat(cos(asNum(evalExpr(args[0], ln))));

    for (int i = 0; i < funcCount; i++) {
      if (funcs[i].name == fn) {
        int savedVars = varCount;
        int fDepth = 50 + callDepth;
        callDepth++;
        for (int p = 0; p < funcs[i].paramCount; p++) {
          PyVal pv = (p < argc) ? evalExpr(args[p], ln) : PyVal::makeInt(0);
          if (hasError) { callDepth--; varCount = savedVars; return PyVal::makeInt(0); }
          setVar(funcs[i].params[p], pv, fDepth);
        }
        bool prevRet = returning; PyVal prevRetVal = retVal;
        returning = false; retVal = PyVal::makeInt(0);
        execRange(funcs[i].startLine, funcs[i].endLine, fDepth);
        PyVal out = returning ? retVal : PyVal::makeInt(0);
        returning = prevRet; retVal = prevRetVal;
        popDepth(fDepth - 1); varCount = savedVars; callDepth--;
        return out;
      }
    }
    fail("NameError: '" + fn + "' is not defined", ln);
    return PyVal::makeInt(0);
  }

  PyVal evalAtom(const String& raw, int ln) {
    if (hasError) return PyVal::makeInt(0);
    String s = raw; s.trim();
    if (!s.length()) return PyVal::makeInt(0);
    if (s == "True") return PyVal::makeBool(true);
    if (s == "False") return PyVal::makeBool(false);
    if (s == "None") return PyVal::makeInt(0);

    if (s.startsWith("not ")) return PyVal::makeBool(!truthy(evalExpr(s.substring(4), ln)));
    if (s.startsWith("~"))    return PyVal::makeInt(~asInt(evalExpr(s.substring(1), ln)));

    bool isFStr = false;
    if ((s.startsWith("f\"") && s.endsWith("\"")) || (s.startsWith("f'") && s.endsWith("'"))) {
      isFStr = true;
      s = s.substring(1);
    }

    if (s.length() >= 2 && ((s.startsWith("\"") && s.endsWith("\"")) || (s.startsWith("'") && s.endsWith("'")))) {
      String body = s.substring(1, s.length() - 1);
      body.replace("\\n", "\n"); body.replace("\\t", "\t");
      if (isFStr) body = expandBraces(body, ln);
      return PyVal::makeStr(body);
    }

    if (s.startsWith("[") && s.endsWith("]")) {
      int lIdx = allocSeq(); if (lIdx < 0) return PyVal::makeInt(0);
      String inner = s.substring(1, s.length() - 1); inner.trim();
      if (inner.length()) {
        String els[16]; int n = splitTopLevel(inner, ',', els, 16);
        for (int i = 0; i < n && !hasError && seqPool[lIdx].count < 16; i++) {
          seqPool[lIdx].items[seqPool[lIdx].count++] = serialized(evalExpr(els[i], ln));
        }
      }
      return PyVal::makeSeqRef(PY_LIST, lIdx);
    }

    if (s.startsWith("{") && s.endsWith("}")) {
      String inner = s.substring(1, s.length() - 1); inner.trim();
      if (!inner.length()) { int dIdx = allocDict(); return (dIdx >= 0) ? PyVal::makeDictRef(dIdx) : PyVal::makeInt(0); }
      String parts[16]; int n = splitTopLevel(inner, ',', parts, 16);
      if (parts[0].indexOf(':') > 0) {
        int dIdx = allocDict(); if (dIdx < 0) return PyVal::makeInt(0);
        for (int i = 0; i < n && !hasError && dictPool[dIdx].count < 16; i++) {
          int col = parts[i].indexOf(':');
          if (col > 0) {
            String k = repr(evalExpr(parts[i].substring(0, col), ln));
            String v = serialized(evalExpr(parts[i].substring(col + 1), ln));
            int c = dictPool[dIdx].count++;
            dictPool[dIdx].keys[c] = k; dictPool[dIdx].vals[c] = v;
          }
        }
        return PyVal::makeDictRef(dIdx);
      } else {
        int sIdx = allocSeq(); if (sIdx < 0) return PyVal::makeInt(0);
        for (int i = 0; i < n && !hasError && seqPool[sIdx].count < 16; i++) {
          String sv = serialized(evalExpr(parts[i], ln));
          bool dup = false;
          for (int k = 0; k < seqPool[sIdx].count; k++) if (seqPool[sIdx].items[k] == sv) { dup = true; break; }
          if (!dup) seqPool[sIdx].items[seqPool[sIdx].count++] = sv;
        }
        return PyVal::makeSeqRef(PY_SET, sIdx);
      }
    }

    int dot = s.indexOf('.'), lp = s.indexOf('(');
    if (dot > 0 && lp > dot && s.endsWith(")")) {
      String objName = s.substring(0, dot), meth = s.substring(dot + 1, lp), argStr = s.substring(lp + 1, s.length() - 1);
      PyVal* pv = findVar(objName);
      if (pv) {
        if (pv->type == PY_STR) {
          if (meth == "upper") { String u = pv->sVal; u.toUpperCase(); return PyVal::makeStr(u); }
          if (meth == "lower") { String l = pv->sVal; l.toLowerCase(); return PyVal::makeStr(l); }
          if (meth == "strip") { String t = pv->sVal; t.trim(); return PyVal::makeStr(t); }
          if (meth == "startswith") return PyVal::makeBool(pv->sVal.startsWith(repr(evalExpr(argStr, ln))));
          if (meth == "endswith")   return PyVal::makeBool(pv->sVal.endsWith(repr(evalExpr(argStr, ln))));
          if (meth == "replace") {
            String mArgs[2];
            if (splitTopLevel(argStr, ',', mArgs, 2) >= 2) {
              String copyS = pv->sVal;
              copyS.replace(repr(evalExpr(mArgs[0], ln)), repr(evalExpr(mArgs[1], ln)));
              return PyVal::makeStr(copyS);
            }
          }
          if (meth == "split") {
            int lIdx = allocSeq(); if (lIdx < 0) return PyVal::makeInt(0);
            String delim = argStr.length() ? repr(evalExpr(argStr, ln)) : String(" ");
            String src = pv->sVal;
            int pos = 0;
            while (seqPool[lIdx].count < 16) {
              int idx = src.indexOf(delim, pos);
              if (idx < 0) {
                seqPool[lIdx].items[seqPool[lIdx].count++] = serialized(PyVal::makeStr(src.substring(pos)));
                break;
              }
              seqPool[lIdx].items[seqPool[lIdx].count++] = serialized(PyVal::makeStr(src.substring(pos, idx)));
              pos = idx + delim.length();
            }
            return PyVal::makeSeqRef(PY_LIST, lIdx);
          }
        }
        if (pv->type == PY_LIST && pv->refIdx >= 0) {
          PySeqObj& lo = seqPool[pv->refIdx];
          if (meth == "append" && lo.count < 16) { lo.items[lo.count++] = serialized(evalExpr(argStr, ln)); return PyVal::makeInt(0); }
          if (meth == "pop" && lo.count > 0) return fromSerialized(lo.items[--lo.count]);
          if (meth == "clear") { lo.count = 0; return PyVal::makeInt(0); }
          if (meth == "insert" && lo.count < 16) {
            String mArgs[2];
            if (splitTopLevel(argStr, ',', mArgs, 2) >= 2) {
              int idx = (int)asInt(evalExpr(mArgs[0], ln));
              if (idx < 0) idx = 0; if (idx > lo.count) idx = lo.count;
              for (int k = lo.count; k > idx; k--) lo.items[k] = lo.items[k - 1];
              lo.items[idx] = serialized(evalExpr(mArgs[1], ln));
              lo.count++;
            }
            return PyVal::makeInt(0);
          }
        }
      }
    }

    if (lp > 0 && s.endsWith(")")) {
      String fn = s.substring(0, lp); fn.trim();
      return callBuiltinOrFunc(fn, s.substring(lp + 1, s.length() - 1), ln);
    }

    int lb = s.indexOf('[');
    if (lb > 0 && s.endsWith("]")) {
      String name = s.substring(0, lb), sub = s.substring(lb + 1, s.length() - 1);
      PyVal* pv = findVar(name);
      if (!pv) { fail("NameError: '" + name + "' is not defined", ln); return PyVal::makeInt(0); }
      PyVal idxVal = evalExpr(sub, ln);
      if (isSeqType(pv->type) && pv->refIdx >= 0) {
        PySeqObj& lo = seqPool[pv->refIdx]; int idx = (int)asInt(idxVal);
        if (idx < 0) idx += lo.count;
        if (idx >= 0 && idx < lo.count) return fromSerialized(lo.items[idx]);
        fail("IndexError: sequence index out of range", ln); return PyVal::makeInt(0);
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
      if (s.indexOf('.') >= 0) return PyVal::makeFloat(s.toDouble());
      return PyVal::makeInt(s.toInt());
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
          if (strcmp(ops[k], "=") == 0 && ((i > 0 && (s[i - 1] == '=' || s[i - 1] == '!' || s[i - 1] == '<' || s[i - 1] == '>' || s[i - 1] == '+' || s[i - 1] == '-' || s[i - 1] == '*' || s[i - 1] == '/' || s[i - 1] == '&' || s[i - 1] == '|' || s[i - 1] == '^')) || (i + 1 < (int)s.length() && s[i + 1] == '='))) continue;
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

    const char* logOps[] = {" or ", " and "};
    int idx = findTopBinaryOp(s, logOps, 2);
    if (idx > 0) {
      String op = s.startsWith(" or ", idx) ? " or " : " and ";
      PyVal L = evalExpr(s.substring(0, idx), ln);
      if (op == " or ")  return PyVal::makeBool(truthy(L) || truthy(evalExpr(s.substring(idx + 4), ln)));
      if (op == " and ") return PyVal::makeBool(truthy(L) && truthy(evalExpr(s.substring(idx + 5), ln)));
    }

    const char* cmpOps[] = {"==", "!=", "<=", ">=", "<", ">", " in "};
    idx = findTopBinaryOp(s, cmpOps, 7);
    if (idx > 0) {
      String op;
      if (s.startsWith(" in ", idx)) op = " in ";
      else if (s.startsWith("==", idx) || s.startsWith("!=", idx) || s.startsWith("<=", idx) || s.startsWith(">=", idx)) op = s.substring(idx, idx + 2);
      else op = s.substring(idx, idx + 1);
      PyVal L = evalExpr(s.substring(0, idx), ln), R = evalExpr(s.substring(idx + op.length()), ln);
      bool res = false;
      if (op == " in ") {
        if (R.type == PY_STR) res = (R.sVal.indexOf(repr(L)) >= 0);
        else if (isSeqType(R.type) && R.refIdx >= 0) {
          String needle = serialized(L);
          const PySeqObj& lo = seqPool[R.refIdx];
          for (int k = 0; k < lo.count; k++) if (lo.items[k] == needle) { res = true; break; }
        } else if (R.type == PY_DICT && R.refIdx >= 0) {
          String needle = repr(L);
          const PyDictObj& d = dictPool[R.refIdx];
          for (int k = 0; k < d.count; k++) if (d.keys[k] == needle) { res = true; break; }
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

    const char* bitOrOps[] = {"|", "^"};
    idx = findTopBinaryOp(s, bitOrOps, 2);
    if (idx > 0) {
      char op = s[idx];
      long lv = asInt(evalExpr(s.substring(0, idx), ln));
      long rv = asInt(evalExpr(s.substring(idx + 1), ln));
      return PyVal::makeInt(op == '|' ? (lv | rv) : (lv ^ rv));
    }

    const char* bitAndOps[] = {"&"};
    idx = findTopBinaryOp(s, bitAndOps, 1);
    if (idx > 0) {
      long lv = asInt(evalExpr(s.substring(0, idx), ln));
      long rv = asInt(evalExpr(s.substring(idx + 1), ln));
      return PyVal::makeInt(lv & rv);
    }

    const char* shiftOps[] = {"<<", ">>"};
    idx = findTopBinaryOp(s, shiftOps, 2);
    if (idx > 0) {
      String op = s.substring(idx, idx + 2);
      long lv = asInt(evalExpr(s.substring(0, idx), ln));
      long rv = asInt(evalExpr(s.substring(idx + 2), ln));
      return PyVal::makeInt(op == "<<" ? (lv << rv) : (lv >> rv));
    }

    const char* addOps[] = {"+", "-"};
    idx = findTopBinaryOp(s, addOps, 2);
    if (idx > 0) {
      char op = s[idx];
      PyVal L = evalExpr(s.substring(0, idx), ln), R = evalExpr(s.substring(idx + 1), ln);
      if (op == '+' && L.type == PY_STR) return PyVal::makeStr(L.sVal + repr(R));
      if (op == '+' && R.type == PY_STR) return PyVal::makeStr(repr(L) + R.sVal);
      if (L.type == PY_FLOAT || R.type == PY_FLOAT) return PyVal::makeFloat(op == '+' ? (asNum(L) + asNum(R)) : (asNum(L) - asNum(R)));
      return PyVal::makeInt(op == '+' ? (asInt(L) + asInt(R)) : (asInt(L) - asInt(R)));
    }

    const char* mulOps[] = {"**", "//", "*", "/", "%"};
    idx = findTopBinaryOp(s, mulOps, 5);
    if (idx > 0) {
      String op = (s.startsWith("**", idx) || s.startsWith("//", idx)) ? s.substring(idx, idx + 2) : s.substring(idx, idx + 1);
      PyVal L = evalExpr(s.substring(0, idx), ln), R = evalExpr(s.substring(idx + op.length()), ln);
      if (op == "*" && L.type == PY_STR && R.type == PY_INT) {
        String out = ""; for (long k = 0; k < R.iVal && out.length() < 512; k++) out += L.sVal; return PyVal::makeStr(out);
      }
      if (op == "**") {
        if (L.type == PY_FLOAT || R.type == PY_FLOAT) return PyVal::makeFloat(pow(asNum(L), asNum(R)));
        return PyVal::makeInt((long)pow((double)asInt(L), (double)asInt(R)));
      }
      if (op == "//") {
        long d = asInt(R);
        if (d == 0) { fail("ZeroDivisionError: floor division by zero", ln); return PyVal::makeInt(0); }
        return PyVal::makeInt(asInt(L) / d);
      }
      if (op == "%") { long d = asInt(R); return PyVal::makeInt(d != 0 ? (asInt(L) % d) : 0); }
      if (op == "/") { double d = asNum(R); if (d == 0.0) { fail("ZeroDivisionError: division by zero", ln); return PyVal::makeInt(0); } return PyVal::makeFloat(asNum(L) / d); }
      if (L.type == PY_FLOAT || R.type == PY_FLOAT) return PyVal::makeFloat(asNum(L) * asNum(R));
      return PyVal::makeInt(asInt(L) * asInt(R));
    }
    return evalAtom(s, ln);
  }

  void handlePrint(const String& argStr, int ln) {
    if (!argStr.length()) { pyPrint("\n"); return; }
    String args[8]; int argc = splitTopLevel(argStr, ',', args, 8);
    String out = "";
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

      if (trim.startsWith("def ") && trim.endsWith(":")) {
        String sig = trim.substring(4, trim.length() - 1); sig.trim();
        int lp = sig.indexOf('(');
        if (lp > 0 && sig.endsWith(")") && funcCount < 12) {
          PyFunc& fn = funcs[funcCount++];
          fn.name = sig.substring(0, lp); fn.name.trim(); fn.paramCount = 0;
          String pStr = sig.substring(lp + 1, sig.length() - 1); pStr.trim();
          if (pStr.length()) { String ps[6]; int pc = splitTopLevel(pStr, ',', ps, 6); for (int k = 0; k < pc && fn.paramCount < 6; k++) { ps[k].trim(); fn.params[fn.paramCount++] = ps[k]; } }
          int bEnd = blockEnd(i, ind); fn.startLine = i + 1; fn.endLine = bEnd; i = bEnd; continue;
        }
      }
      if (trim == "pass") { i++; continue; }
      if (trim == "break") { loopBreak = true; return; }
      if (trim == "continue") { loopContinue = true; return; }
      if (trim.startsWith("return")) { String rExpr = trim.substring(6); rExpr.trim(); retVal = rExpr.length() ? evalExpr(rExpr, i + 1) : PyVal::makeInt(0); returning = true; return; }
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
          String iterExpr = hdr.substring(inPos + 4); iterExpr.trim();
          int bEnd = blockEnd(i, ind);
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
              PyDictObj& d = dictPool[col.refIdx];
              for (int k = 0; k < d.count && !hasError && !returning && !stopRequested; k++) {
                setVar(loopVar, PyVal::makeStr(d.keys[k]), depth); loopContinue = false; execRange(i + 1, bEnd, depth + 1);
                if (loopBreak) { loopBreak = false; break; }
                loopContinue = false; delay(1); yield();
              }
            }
          }
          i = bEnd; continue;
        }
      }

      const char* compOps[] = {" += ", " -= ", " *= ", " /= ", " &= ", " |= ", " ^= "};
      int cIdx = findTopBinaryOp(trim, compOps, 7);
      if (cIdx > 0) {
        char op = trim[cIdx + 1];
        String lhs = trim.substring(0, cIdx); lhs.trim();
        PyVal rhs = evalExpr(trim.substring(cIdx + 4), i + 1);
        PyVal* pv = findVar(lhs);
        if (!pv) { fail("NameError: '" + lhs + "' is not defined", i + 1); i++; continue; }
        if (op == '+' && pv->type == PY_STR) pv->sVal += repr(rhs);
        else if (op == '&' || op == '|' || op == '^') {
          long cur = asInt(*pv), rv = asInt(rhs);
          if (op == '&') cur &= rv; else if (op == '|') cur |= rv; else cur ^= rv;
          *pv = PyVal::makeInt(cur);
        } else if (pv->type == PY_FLOAT || rhs.type == PY_FLOAT) {
          double cur = asNum(*pv), rv = asNum(rhs);
          if (op == '+') cur += rv; else if (op == '-') cur -= rv; else if (op == '*') cur *= rv; else if (op == '/' && rv != 0.0) cur /= rv;
          *pv = PyVal::makeFloat(cur);
        } else {
          long cur = asInt(*pv), rv = asInt(rhs);
          if (op == '+') cur += rv; else if (op == '-') cur -= rv; else if (op == '*') cur *= rv; else if (op == '/' && rv != 0) cur /= rv;
          *pv = PyVal::makeInt(cur);
        }
        i++; continue;
      }

      int lb = trim.indexOf('['), rb = trim.indexOf(']'), eqSub = trim.indexOf('=', rb);
      if (lb > 0 && rb > lb && eqSub > rb && trim[eqSub - 1] != '=' && trim[eqSub + 1] != '=') {
        String name = trim.substring(0, lb); name.trim();
        PyVal idxV = evalExpr(trim.substring(lb + 1, rb), i + 1), rhsV = evalExpr(trim.substring(eqSub + 1), i + 1);
        PyVal* pv = findVar(name);
        if (pv && pv->type == PY_DICT && pv->refIdx >= 0) {
          PyDictObj& d = dictPool[pv->refIdx]; String k = repr(idxV), sv = serialized(rhsV);
          bool found = false; for (int m = 0; m < d.count; m++) if (d.keys[m] == k) { d.vals[m] = sv; found = true; break; }
          if (!found && d.count < 16) { int c = d.count++; d.keys[c] = k; d.vals[c] = sv; }
        } else if (pv && pv->type == PY_LIST && pv->refIdx >= 0) {
          PySeqObj& lo = seqPool[pv->refIdx]; int idx = (int)asInt(idxV);
          if (idx >= 0 && idx < lo.count) lo.items[idx] = serialized(rhsV);
        }
        i++; continue;
      }

      int eqPos = findTopBinaryOp(trim, (const char*[]){"="}, 1);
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

    int idx = 0;
    while (idx < (int)code.length() && lineCount < 180) {
      int nl = code.indexOf('\n', idx);
      String ln = (nl < 0) ? code.substring(idx) : code.substring(idx, nl);
      ln.replace("\r", "");
      lines[lineCount++] = ln;
      if (nl < 0) break;
      idx = nl + 1;
    }

    execRange(0, lineCount, 0);
    if (hasError) pyErr("Line " + String(errLine) + ": " + errMsg + "\n");
    else if (stopRequested) pyErr("KeyboardInterrupt\n");

    String snap = "";
    for (int i = 0; i < varCount; i++) {
      if (vars[i].depth == 0) snap += vars[i].name + " = " + repr(vars[i].val) + "\n";
    }
    pySetVarsSnapshot(snap.length() ? snap : String(" "));
  }
};

MicroPythonVM pyVM;

void pyRunnerTask(void* param) {
  pyVM.run(scriptToRun);
  isRunning = false;
  stopRequested = false;
  waitingInput = false;
  vmDonePending = true;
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
  else if (msg.startsWith("FPGA::")) { sendFpgaSnapshot(); }
  else if (msg.startsWith("NET::")) { sendNetStatus(); }
  else if (msg.startsWith("POKE::")) {
    int sep = msg.indexOf("::", 6);
    if (sep > 6) {
      uint8_t r = (uint8_t)strtol(msg.substring(6, sep).c_str(), nullptr, 0) & 0x0F;
      uint8_t v = (uint8_t)strtol(msg.substring(sep + 2).c_str(), nullptr, 0) & 0xFF;
      fpgaRegs[r] = v;
      fpgaXferReg(r, v, true);
      sendFpgaSnapshot();
    }
  } else if (msg.startsWith("SAVE::")) {
    int sep = msg.indexOf("::", 6);
    if (sep > 6) {
      String fn = "/" + msg.substring(6, sep);
      File f = LittleFS.open(fn, "w");
      if (f) { f.print(msg.substring(sep + 2)); f.close(); }
    }
  } else if (msg.startsWith("LIST::")) {
    String list = "";
    File root = LittleFS.open("/");
    File f = root.openNextFile();
    while (f) {
      String fn = String(f.name());
      if (fn.endsWith(".py")) list += (fn.startsWith("/") ? fn.substring(1) : fn) + "|";
      f = root.openNextFile();
    }
    ws.textAll("FILES:" + list);
  } else if (msg.startsWith("LOAD::")) {
    String fn = "/" + msg.substring(6);
    File f = LittleFS.open(fn, "r");
    if (f) {
      String body = f.readString(); f.close();
      ws.textAll("LOADED::" + msg.substring(6) + "::" + body);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);

  // Start Wi-Fi hotspot first so PYTHON-BOX comes up reliably
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);

  // Initialize OLED bus (does not block if no OLED is connected)
  oledInitBus(OLED_DEFAULT_ADDR, oledSdaPin, oledSclPin);

  if (LittleFS.begin(true)) {
    File f = LittleFS.open("/bitstream.bin", "w");
    if (f) { f.write(shrike_picorv32_bin, shrike_picorv32_bin_len); f.close(); }
    File hf = LittleFS.open("/index.html", "w");
    if (hf) { hf.write((const uint8_t*)index_html, strlen_P(index_html)); hf.close(); }
  }
  fpga.begin();
  fpga.flash("/bitstream.bin", shrike_picorv32_bin_len);
  delay(100);

  ws.onEvent(onWsEvent);
  server.addHandler(&ws);
  server.on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest* r) { r->send(204); });
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (LittleFS.exists("/index.html")) r->send(LittleFS, "/index.html", "text/html");
    else r->send_P(200, "text/html", index_html);
  });
  server.begin();
}

void loop() {
  ws.cleanupClients();
  flushIoToWs();
  if (runRequested && !isRunning) {
    runRequested = false;
    isRunning = true;
    stopRequested = false;
    waitingInput = false;
    vmDonePending = false;
    xTaskCreatePinnedToCore(pyRunnerTask, "py_vm", 24576, nullptr, 1, nullptr, 1);
  }
  delay(1);
}
