#include <Arduino.h>
#include <ESPmDNS.h>
#include <HTTPClient.h>
#include <HX711.h>
#include <Preferences.h>
#include <U8x8lib.h>
#include <WebServer.h>
#include <WiFi.h>
#include <math.h>
#include <memory>
#include <new>

#if __has_include("config.h")
#include "config.h"
#else
#include "config.example.h"
#endif

#ifndef FOODSCAN_CAMERA_HOST
#define FOODSCAN_CAMERA_HOST "foodscan-cam.local"
#endif

#ifndef FOODSCAN_VISUAL_DEMO
#define FOODSCAN_VISUAL_DEMO 0
#endif
#ifndef FOODSCAN_CAMERA_AP_SSID
#define FOODSCAN_CAMERA_AP_SSID ""
#define FOODSCAN_CAMERA_AP_PASSWORD ""
#endif

constexpr uint8_t ScaleData = 1;
constexpr uint8_t ScaleClock = 2;
constexpr uint8_t Lamp = 40;
constexpr uint8_t OledData = 41;
constexpr uint8_t OledClock = 42;
constexpr uint8_t SampleCount = 8;
constexpr float StableRangeGrams = 10.0f;
constexpr uint32_t SampleTimeoutMs = 1200;
constexpr uint32_t LampSettleMs = 300;
constexpr uint32_t ScanSampleTimeoutMs = 1500;
constexpr uint32_t CameraResolveTimeoutMs = 1200;
constexpr uint32_t CameraDialTimeoutMs = 1200;
constexpr uint32_t CameraReplyTimeoutMs = 2500;
constexpr uint32_t CameraBodyTimeoutMs = 3500;
constexpr size_t MaxPhotoBytes = 128 * 1024;

HX711 hx711;
Preferences settings;
WebServer server(80);
#if FOODSCAN_OLED_SSD1306
U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE, OledClock, OledData);
#else
U8X8_SH1106_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE, OledClock, OledData);
#endif

int32_t samples[SampleCount];
uint8_t sampleIndex = 0;
uint8_t filled = 0;
uint32_t lastSample = 0;
bool scaleDataHeldLow = false;
float countsPerGram = 0;
double zero = 0;
bool tared = false;
bool visualPrepared = false;
int visualGrams = 0;
bool mdnsStarted = false;
IPAddress lastStationIp;
IPAddress cameraAddress;
uint32_t cameraResolvedAt = 0;

struct Samples {
  double average;
  double span;
};

struct CameraFrame {
  std::unique_ptr<uint8_t[]> jpeg;
  size_t size = 0;
};

void sampleScale() {
  if (filled && millis() - lastSample > SampleTimeoutMs) filled = 0;
  if (!hx711.is_ready()) return;
  const int32_t sample = hx711.read();
  // DOUT normally returns high after the clock pulses, while the next conversion is pending.
  scaleDataHeldLow = sample == 0 && hx711.is_ready();
  if (scaleDataHeldLow) {
    filled = 0;
    return;
  }
  samples[sampleIndex] = sample;
  sampleIndex = (sampleIndex + 1) % SampleCount;
  if (filled < SampleCount) ++filled;
  lastSample = millis();
}

bool hasSamples() {
  return filled == SampleCount && millis() - lastSample <= SampleTimeoutMs;
}

Samples sampleStats() {
  int64_t sum = 0;
  int32_t minSample = samples[0], maxSample = samples[0];
  for (int32_t sample : samples) {
    sum += sample;
    if (sample < minSample) minSample = sample;
    if (sample > maxSample) maxSample = sample;
  }
  return {static_cast<double>(sum) / SampleCount, static_cast<double>(maxSample) - minSample};
}

bool isCalibrated() {
  return isfinite(countsPerGram) && fabs(countsPerGram) >= 0.01f;
}

bool isStable() {
  return hasSamples() && isCalibrated() && sampleStats().span / fabs(countsPerGram) <= StableRangeGrams;
}

double weightGrams() {
  return (sampleStats().average - zero) / countsPerGram;
}

double displayedGrams() {
  const double net = round(weightGrams() * 10) / 10;
  return net == 0 ? 0 : net;
}

bool tare() {
  if (!hasSamples() || (isCalibrated() && !isStable())) return false;
  zero = sampleStats().average;
  tared = true;
  return true;
}

void setLamp(bool on) {
  digitalWrite(Lamp, on == bool(FOODSCAN_LED_ACTIVE_HIGH) ? HIGH : LOW);
}

class ScanLight {
public:
  ScanLight() { setLamp(true); }
  ~ScanLight() { setLamp(false); }
};

bool readFreshSamples() {
  filled = 0;
  const uint32_t started = millis();
  while (!hasSamples() && millis() - started < ScanSampleTimeoutMs) {
    sampleScale();
    delay(2);
  }
  return isStable();
}

IPAddress resolveCamera() {
  IPAddress direct;
  String host(FOODSCAN_CAMERA_HOST);
  if (direct.fromString(host)) return direct.type() == IPv4 ? direct : IPAddress();
  if (host.endsWith(".local")) host.remove(host.length() - 6);
  if (host.isEmpty()) return IPAddress();
  if (cameraAddress != IPAddress() && millis() - cameraResolvedAt < 60000) return cameraAddress;
  if (!mdnsStarted) mdnsStarted = MDNS.begin("foodscan-scale");
  if (!mdnsStarted) return IPAddress();
  cameraAddress = MDNS.queryHost(host, CameraResolveTimeoutMs);
  cameraResolvedAt = millis();
  return cameraAddress;
}

const char* readCameraFrame(IPAddress camera, CameraFrame& frame) {
  WiFiClient connection;
  HTTPClient upstream;
  upstream.setConnectTimeout(CameraDialTimeoutMs);
  upstream.setTimeout(CameraReplyTimeoutMs);
  upstream.useHTTP10(true);
  const char* headers[] = {"Content-Type"};
  upstream.collectHeaders(headers, 1);
  if (!upstream.begin(connection, "http://" + camera.toString() + "/capture") || upstream.GET() != HTTP_CODE_OK) {
    cameraAddress = IPAddress();
    return "La ESP32-CAM no respondió. Revisa que esté encendida y en el mismo Wi-Fi.";
  }
  const int bytes = upstream.getSize();
  if (bytes < 4 || size_t(bytes) > MaxPhotoBytes || !upstream.header("Content-Type").startsWith("image/jpeg")) {
    return "La ESP32-CAM devolvió una foto incompatible.";
  }
  frame.jpeg.reset(new (std::nothrow) uint8_t[bytes]);
  if (!frame.jpeg) return "Memoria insuficiente para recibir la foto.";

  NetworkClient* stream = upstream.getStreamPtr();
  if (!stream) return "No se pudo leer la foto de la ESP32-CAM.";
  size_t received = 0;
  const uint32_t started = millis();
  while (received < size_t(bytes) && millis() - started < CameraBodyTimeoutMs) {
    const int available = stream->available();
    if (available > 0) {
      const int count = stream->read(frame.jpeg.get() + received, min(size_t(available), size_t(bytes) - received));
      if (count > 0) received += count;
      sampleScale();
    } else if (!stream->connected()) break;
    else delay(2);
  }
  if (received != size_t(bytes)) return "La foto de la ESP32-CAM llegó incompleta.";
  if (frame.jpeg[0] != 0xff || frame.jpeg[1] != 0xd8 || frame.jpeg[bytes - 2] != 0xff || frame.jpeg[bytes - 1] != 0xd9) {
    return "El archivo recibido no es una foto JPEG válida.";
  }
  frame.size = received;
  return nullptr;
}

const char* captureWithLight(IPAddress camera, CameraFrame& frame, double& grams, int& status) {
  const ScanLight light;
  delay(LampSettleMs);
  if (!readFreshSamples()) {
    status = 409;
    return "El peso no se estabilizó. Deja el plato quieto e intenta de nuevo.";
  }
  grams = displayedGrams();
  if (grams < 10 || grams > 3000) {
    status = 409;
    return "Para escanear, coloca entre 10 y 3000 g de comida después de la tara.";
  }
  status = 502;
  return readCameraFrame(camera, frame);
}

void sendError(int status, const char* message) {
  server.send(status, "application/json", String("{\"error\":\"") + message + "\"}");
}

const char* readVisualFrame(IPAddress camera, CameraFrame& frame) {
  const ScanLight light;
  delay(LampSettleMs);
  return readCameraFrame(camera, frame);
}

void sendScan() {
  if (FOODSCAN_VISUAL_DEMO) {
    if (!visualPrepared) return sendError(409, "Prepara el plato antes de escanear.");
    const IPAddress camera = resolveCamera();
    if (camera == IPAddress()) return sendError(503, "No se encontró la ESP32-CAM en el Wi-Fi.");
    CameraFrame frame;
    visualGrams = 0;
    if (const char* error = readVisualFrame(camera, frame)) return sendError(502, error);
    server.setContentLength(frame.size);
    server.send(200, "image/jpeg", "");
    server.sendContent(reinterpret_cast<const char*>(frame.jpeg.get()), frame.size);
    return;
  }
  if (!isCalibrated()) return sendError(409, "Calibra la balanza antes de escanear.");
  if (!tared) return sendError(409, "Coloca el plato vacío y pulsa Tara en la app.");
  if (!isStable()) return sendError(409, "Espera a que el peso se estabilice antes de escanear.");
  if (displayedGrams() < 10 || displayedGrams() > 3000) {
    return sendError(409, "Para escanear, coloca entre 10 y 3000 g de comida después de la tara.");
  }
  IPAddress camera = resolveCamera();
  if (camera == IPAddress()) return sendError(503, "No se encontró la ESP32-CAM en el Wi-Fi.");
  CameraFrame frame;
  double grams = 0;
  int status = 0;
  const char* error = captureWithLight(camera, frame, grams, status);
  if (error) return sendError(status, error);
  if (!readFreshSamples() || fabs(displayedGrams() - grams) > StableRangeGrams) {
    return sendError(409, "El peso cambió mientras se tomaba la foto. Deja el plato quieto e intenta de nuevo.");
  }
  server.sendHeader("Access-Control-Expose-Headers", "X-FoodScan-Weight");
  server.sendHeader("X-FoodScan-Weight", String(grams, 1));
  server.setContentLength(frame.size);
  server.send(200, "image/jpeg", "");
  server.sendContent(reinterpret_cast<const char*>(frame.jpeg.get()), frame.size);
}

void readCalibrationCommand() {
  if (!Serial.available()) return;
  String command = Serial.readStringUntil('\n');
  command.trim();
  if (FOODSCAN_VISUAL_DEMO && command == "VISUAL CHECK") {
    const IPAddress camera = resolveCamera();
    if (camera == IPAddress()) {
      Serial.println("No se encontro la ESP32-CAM en el Wi-Fi.");
      return;
    }
    CameraFrame frame;
    if (const char* error = readVisualFrame(camera, frame)) Serial.println(error);
    else Serial.printf("Captura JPEG verificada: %u bytes\n", unsigned(frame.size));
    return;
  }
  if (command == "TARE") {
    Serial.println(tare() ? "Tara aplicada" : "Espera a que el peso se estabilice");
    return;
  }
  if (command == "STATUS") {
    if (scaleDataHeldLow) {
      Serial.println("HX711: DOUT sigue bajo despues de los pulsos en SCK");
      return;
    }
    if (!hasSamples()) {
      Serial.printf("HX711 sin muestras suficientes: %u/%u\n", unsigned(filled), unsigned(SampleCount));
      return;
    }
    const Samples stats = sampleStats();
    Serial.printf("HX711: promedio=%.2f rango=%.0f cero=%.2f tara=%u calibrada=%u\n",
                  stats.average, stats.span, zero, unsigned(tared), unsigned(isCalibrated()));
    return;
  }
  if (command.startsWith("CAL ")) {
    if (!tared) {
      Serial.println("Calibracion rechazada: aplica TARE con la plataforma vacia");
      return;
    }
    if (!hasSamples()) {
      Serial.println("Calibracion rechazada: no hay suficientes muestras del HX711");
      return;
    }
    const char* start = command.c_str() + 4;
    char* end;
    const float known = strtof(start, &end);
    if (start == end || *end != '\0' || !isfinite(known) || known < 10 || known > 3000) {
      Serial.println("Calibracion rechazada: usa una referencia de 10 a 3000 gramos");
      return;
    }
    const Samples stats = sampleStats();
    const float factor = (stats.average - zero) / known;
    if (!isfinite(factor) || fabs(factor) < 0.01f) {
      Serial.println("Calibracion rechazada: el peso no produjo un cambio medible en el HX711");
      return;
    }
    if (stats.span / fabs(factor) > StableRangeGrams) {
      Serial.printf("Calibracion rechazada: lectura inestable, variacion de %.2f g\n", stats.span / fabs(factor));
      return;
    }
    if (!settings.putFloat("countsPerGram", factor)) {
      Serial.println("Calibracion rechazada: no se pudo guardar el ajuste");
      return;
    }
    countsPerGram = factor;
    Serial.printf("Calibrada: %.6f cuentas/g\n", countsPerGram);
    return;
  }
  Serial.println("Comandos: STATUS, TARE con el plato vacio, CAL <gramos> con una masa conocida y estable");
}

void oledLine(uint8_t row, const char* text) {
  char padded[17];
  snprintf(padded, sizeof(padded), "%-16.16s", text);
  oled.drawString(0, row, padded);
}

void updateDisplay() {
  static uint32_t previous = 0;
  if (millis() - previous < 350) return;
  previous = millis();
  if (WiFi.status() == WL_CONNECTED) oledLine(2, WiFi.localIP().toString().c_str());
  else oledLine(2, FOODSCAN_WIFI_SSID[0] ? "Conectando WiFi" : "Configura WiFi");

  if (FOODSCAN_VISUAL_DEMO) {
    oledLine(4, "Peso aprox.");
    char text[17];
    if (visualGrams) {
      snprintf(text, sizeof(text), "~%d g", visualGrams);
      oledLine(5, text);
    } else oledLine(5, visualPrepared ? "Plato listo" : "Prepara el plato");
  }
  else if (!hasSamples()) oledLine(5, "Revisa HX711");
  else if (!isCalibrated()) oledLine(5, "Calibrar por USB");
  else if (!tared) oledLine(5, "Tara en la app");
  else {
    char text[24];
    snprintf(text, sizeof(text), "%.1f g%s", weightGrams(), isStable() ? "" : " ~");
    oledLine(5, text);
  }
}

bool requestAllowed() {
  const String origin = server.header("Origin");
  if (!origin.isEmpty() && origin != "https://foodscan-one.vercel.app" && origin != "http://localhost:3000" && origin != FOODSCAN_EXTRA_ORIGIN) {
    server.send(403, "application/json", "{\"error\":\"Origen no permitido en el firmware.\"}");
    return false;
  }
  if (!origin.isEmpty()) {
    server.sendHeader("Access-Control-Allow-Origin", origin);
    server.sendHeader("Vary", "Origin");
  }
  server.sendHeader("Cache-Control", "no-store");
  if (server.method() == HTTP_OPTIONS) {
    server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    server.sendHeader("Access-Control-Allow-Headers", "X-FoodScan");
    server.sendHeader("Access-Control-Max-Age", "600");
    server.send(204);
    return false;
  }
  if (server.header("X-FoodScan") != "1") {
    server.send(403, "application/json", "{\"error\":\"Solicitud no permitida.\"}");
    return false;
  }
  return true;
}

void sendReading() {
  const bool ready = hasSamples();
  const bool calibrated = isCalibrated();
  char grams[35] = "null";
  if (ready && calibrated && tared) {
    snprintf(grams, sizeof(grams), "%.1f", displayedGrams());
  }
  char json[235];
  snprintf(json, sizeof(json), "{\"device\":\"foodscan-scale\",\"version\":1,\"grams\":%s,\"stable\":%s,\"calibrated\":%s,\"tared\":%s,\"sensorReady\":%s,\"visualMode\":%s,\"visualPrepared\":%s}",
           grams, isStable() ? "true" : "false", calibrated ? "true" : "false", tared ? "true" : "false", ready ? "true" : "false",
           FOODSCAN_VISUAL_DEMO ? "true" : "false", visualPrepared ? "true" : "false");
  server.send(200, "application/json", json);
}

void sendTare() {
  if (!isCalibrated()) return sendError(409, "Calibra la balanza antes de usar Tara.");
  if (!readFreshSamples() || !tare()) {
    return sendError(409, "La tara necesita un peso estable. Deja el plato quieto y vuelve a pulsar Tara.");
  }
  sendReading();
}

void prepareVisualPlate() {
  if (!FOODSCAN_VISUAL_DEMO) return sendError(404, "La estimación visual no está habilitada.");
  visualPrepared = true;
  visualGrams = 0;
  sendReading();
}

void displayVisualWeight() {
  if (!FOODSCAN_VISUAL_DEMO || !visualPrepared) return sendError(409, "Prepara el plato antes de escanear.");
  const String input = server.arg("grams");
  char* end;
  const long value = strtol(input.c_str(), &end, 10);
  if (input.isEmpty() || *end || value < 10 || value > 3000) return sendError(400, "Estimación inválida.");
  visualGrams = int(value);
  server.send(204);
}

void setupServer() {
  const char* headers[] = {"Origin", "X-FoodScan"};
  server.collectHeaders(headers, 2);
  const char* paths[] = {"/api/scale/reading", "/api/scale/scan", "/api/scale/tare", "/api/scale/prepare", "/api/scale/estimate"};
  for (const char* path : paths) server.on(path, HTTP_OPTIONS, [] {requestAllowed();});
  server.on(paths[0], HTTP_GET, [] {if (requestAllowed()) sendReading();});
  server.on(paths[1], HTTP_POST, [] {if (requestAllowed()) sendScan();});
  server.on(paths[2], HTTP_POST, [] {if (requestAllowed()) sendTare();});
  server.on(paths[3], HTTP_POST, [] {if (requestAllowed()) prepareVisualPlate();});
  server.on(paths[4], HTTP_POST, [] {if (requestAllowed()) displayVisualWeight();});
  server.begin();
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(50);
  pinMode(Lamp, OUTPUT);
  setLamp(false);
  hx711.begin(ScaleData, ScaleClock, 128);
  settings.begin("foodscan", false);
  countsPerGram = settings.getFloat("countsPerGram", 0);
  oled.begin();
  oled.setFont(u8x8_font_chroma48medium8_r);
  oledLine(0, "FoodScan");
  const bool privateCameraLink = FOODSCAN_VISUAL_DEMO && FOODSCAN_CAMERA_AP_SSID[0];
  WiFi.mode(privateCameraLink ? WIFI_AP_STA : WIFI_STA);
  if (privateCameraLink && !WiFi.softAP(FOODSCAN_CAMERA_AP_SSID, FOODSCAN_CAMERA_AP_PASSWORD, 1, 0, 1)) {
    Serial.println("No se pudo iniciar el enlace Wi-Fi de la camara.");
  }
  WiFi.setAutoReconnect(true);
  if (FOODSCAN_WIFI_SSID[0]) WiFi.begin(FOODSCAN_WIFI_SSID, FOODSCAN_WIFI_PASSWORD);
  setupServer();
  Serial.println("FoodScan: TARE con el plato vacio, CAL <gramos> con una masa conocida");
}

void loop() {
  sampleScale();
  readCalibrationCommand();
  server.handleClient();
  updateDisplay();
  if (WiFi.status() == WL_CONNECTED && WiFi.localIP() != lastStationIp) {
    lastStationIp = WiFi.localIP();
    cameraAddress = IPAddress();
    Serial.print("IP de la balanza: ");
    Serial.println(lastStationIp);
  }
  delay(2);
}
