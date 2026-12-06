#include <Arduino.h>
#include <ESPmDNS.h>
#include <WiFi.h>
#include <esp_camera.h>
#include <esp_http_server.h>

#if __has_include("config.h")
#include "config.h"
#else
#include "config.example.h"
#endif

constexpr char CameraHostname[] = "foodscan-cam";
constexpr size_t MaxJpegBytes = 128 * 1024;
constexpr uint8_t FlashLedPin = 4;
bool cameraReady = false;
httpd_handle_t cameraServer = nullptr;
IPAddress announcedIp;

bool initCamera() {
  // AI Thinker wiring, used by the ESP32-CAM assumed for this prototype.
  camera_config_t config{};
  config.pin_pwdn = 32;
  config.pin_reset = -1;
  config.pin_xclk = 0;
  config.pin_sccb_sda = 26;
  config.pin_sccb_scl = 27;
  config.pin_d0 = 5;
  config.pin_d1 = 18;
  config.pin_d2 = 19;
  config.pin_d3 = 21;
  config.pin_d4 = 36;
  config.pin_d5 = 39;
  config.pin_d6 = 34;
  config.pin_d7 = 35;
  config.pin_vsync = 25;
  config.pin_href = 23;
  config.pin_pclk = 22;
  config.xclk_freq_hz = 20000000;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pixel_format = PIXFORMAT_JPEG;
  const bool hasPsram = psramFound();
  config.frame_size = hasPsram ? FRAMESIZE_VGA : FRAMESIZE_QVGA;
  config.fb_location = hasPsram ? CAMERA_FB_IN_PSRAM : CAMERA_FB_IN_DRAM;
  config.jpeg_quality = 16;
  config.fb_count = 1;
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;

  const esp_err_t result = esp_camera_init(&config);
  if (result != ESP_OK) {
    Serial.printf("No se pudo iniciar el sensor: %s (0x%x)\n", esp_err_to_name(result), result);
    return false;
  }

  sensor_t *sensor = esp_camera_sensor_get();
  if (sensor && sensor->id.PID == OV3660_PID) {
    sensor->set_vflip(sensor, 1);
  }
  if (sensor) Serial.printf("Sensor detectado: 0x%04X\n", static_cast<unsigned>(sensor->id.PID));
  return true;
}

bool isValidJpeg(const camera_fb_t *frame) {
  return frame && frame->buf && frame->format == PIXFORMAT_JPEG && frame->len >= 4 && frame->len <= MaxJpegBytes &&
         frame->buf[0] == 0xff && frame->buf[1] == 0xd8 &&
         frame->buf[frame->len - 2] == 0xff && frame->buf[frame->len - 1] == 0xd9;
}

esp_err_t captureError(httpd_req_t *request, const char *json) {
  httpd_resp_set_status(request, "503 Service Unavailable");
  httpd_resp_set_type(request, "application/json");
  return httpd_resp_sendstr(request, json);
}

esp_err_t captureImage(httpd_req_t *request) {
  httpd_resp_set_hdr(request, "Cache-Control", "no-store");
  if (!cameraReady) return captureError(request, "{\"error\":\"El sensor de la ESP32-CAM no inicio.\"}");

  // The one queued frame may be from before the S3 switched on its lamp.
  camera_fb_t *queued = esp_camera_fb_get();
  if (!queued) return captureError(request, "{\"error\":\"La ESP32-CAM no pudo capturar.\"}");
  esp_camera_fb_return(queued);

  camera_fb_t *frame = esp_camera_fb_get();
  if (!frame) return captureError(request, "{\"error\":\"La ESP32-CAM no pudo capturar.\"}");

  esp_err_t result;
  if (isValidJpeg(frame)) {
    httpd_resp_set_type(request, "image/jpeg");
    result = httpd_resp_send(request, reinterpret_cast<const char *>(frame->buf), frame->len);
  } else {
    result = captureError(request, "{\"error\":\"La ESP32-CAM no obtuvo un JPEG valido de hasta 128 KiB.\"}");
  }
  esp_camera_fb_return(frame);
  return result;
}

bool startCameraServer() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.send_wait_timeout = 4;
  if (httpd_start(&cameraServer, &config) != ESP_OK) return false;
  httpd_uri_t capture{};
  capture.uri = "/capture";
  capture.method = HTTP_GET;
  capture.handler = captureImage;
  if (httpd_register_uri_handler(cameraServer, &capture) == ESP_OK) return true;
  httpd_stop(cameraServer);
  cameraServer = nullptr;
  return false;
}

void announceIp() {
  if (WiFi.status() != WL_CONNECTED) {
    if (announcedIp != IPAddress()) {
      MDNS.end();
      announcedIp = IPAddress();
    }
    return;
  }

  const IPAddress ip = WiFi.localIP();
  if (ip == IPAddress() || ip == announcedIp) return;
  if (announcedIp != IPAddress()) MDNS.end();
  announcedIp = ip;
  if (MDNS.begin(CameraHostname)) {
    MDNS.addService("http", "tcp", 80);
    Serial.printf("Nombre local: %s.local\n", CameraHostname);
  } else {
    Serial.println("mDNS no disponible. Usa la IP de la camara en la configuracion de la balanza.");
  }
  Serial.print("ESP32-CAM: http://");
  Serial.print(ip);
  Serial.println("/capture");
}

void setup() {
  Serial.begin(115200);
  pinMode(FlashLedPin, OUTPUT);
  digitalWrite(FlashLedPin, LOW);
  cameraReady = initCamera();
#ifdef FOODSCAN_CAMERA_AP_SSID
  const char* ssid = FOODSCAN_CAMERA_AP_SSID;
  const char* password = FOODSCAN_CAMERA_AP_PASSWORD;
#else
  const char* ssid = FOODSCAN_WIFI_SSID;
  const char* password = FOODSCAN_WIFI_PASSWORD;
#endif
  if (ssid[0] == '\0') {
    if (cameraReady) {
      camera_fb_t *frame = esp_camera_fb_get();
      if (isValidJpeg(frame)) Serial.printf("Prueba JPEG correcta: %u x %u, %u bytes.\n", static_cast<unsigned>(frame->width), static_cast<unsigned>(frame->height), static_cast<unsigned>(frame->len));
      else Serial.println("La prueba no obtuvo un JPEG valido.");
      if (frame) esp_camera_fb_return(frame);
    }
    Serial.println("Wi-Fi pendiente. Completa config.h y vuelve a cargar el programa.");
    return;
  }

  WiFi.setHostname(CameraHostname);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);
  WiFi.setSleep(false);
  if (!startCameraServer()) Serial.println("No se pudo iniciar el servidor de la ESP32-CAM.");
}

void loop() {
  announceIp();
  delay(250);
}
