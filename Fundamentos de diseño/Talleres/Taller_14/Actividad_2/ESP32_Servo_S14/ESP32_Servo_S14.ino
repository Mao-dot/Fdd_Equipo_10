#include <Arduino.h>

// 0 = Bluetooth clásico. 1 = Wi-Fi. Cambiar aquí y volver a subir al ESP32.
#ifndef S14_USAR_WIFI
#define S14_USAR_WIFI 1
#endif

#if S14_USAR_WIFI
#include <WebServer.h>
#include <WiFi.h>
#else
#include <BluetoothSerial.h>
#include <esp_arduino_version.h>
#endif

constexpr int kAnguloMaximo = 270;
constexpr uint8_t kPinServo = 23;
constexpr uint32_t kFrecuencia = 50;
constexpr uint8_t kResolucion = 16;
constexpr uint32_t kPeriodoUs = 1000000 / kFrecuencia;

// Límites iniciales. Ajustar a los pulsos documentados y comprobados del servo.
constexpr uint16_t kPulsoMinUs = 1000;
constexpr uint16_t kPulsoMaxUs = 2000;

bool pwmPreparado = false;

int leerAngulo(const char* texto) {
  if (*texto == '\0') {
    return -1;
  }

  int angulo = 0;
  while (*texto != '\0') {
    const char digito = *texto++;
    if (digito < '0' || digito > '9') {
      return -1;
    }
    angulo = angulo * 10 + (digito - '0');
    if (angulo > kAnguloMaximo) {
      return -1;
    }
  }
  return angulo;
}

bool moverServo(int angulo) {
  if (angulo < 0 || angulo > kAnguloMaximo) {
    return false;
  }
  if (!pwmPreparado) {
    pwmPreparado = ledcAttach(kPinServo, kFrecuencia, kResolucion);
  }
  if (!pwmPreparado) {
    return false;
  }

  const uint32_t pulso = map(angulo, 0, kAnguloMaximo, kPulsoMinUs, kPulsoMaxUs);
  const uint32_t duty = (pulso * (1UL << kResolucion) + kPeriodoUs / 2) / kPeriodoUs;
  if (!ledcWrite(kPinServo, duty)) {
    return false;
  }
  Serial.printf("Angulo solicitado: %d, pulso: %lu us\n", angulo, static_cast<unsigned long>(pulso));
  return true;
}

#if S14_USAR_WIFI

// true = red de tu router (2,4 GHz). false = red directa del ESP32.
constexpr bool kUsarRedExistente = false;
constexpr char kNombreRouter[] = "NOMBRE_DE_TU_WIFI";
constexpr char kClaveRouter[] = "CONTRASENA_DE_TU_WIFI";
constexpr char kRed[] = "ESP32-S14-SERVO";
constexpr char kClave[] = "TallerS14Servo";
WebServer servidor(80);
bool redActiva = false;

void responderEstado() {
  servidor.send(200, "text/plain", "OK");
}

void responderAngulo() {
  const String valor = servidor.hasArg("val") ? servidor.arg("val") : servidor.arg("valor");
  const int angulo = leerAngulo(valor.c_str());
  if (angulo < 0) {
    servidor.send(400, "text/plain", "Angulo invalido. Rango: 0 a 270");
  } else if (moverServo(angulo)) {
    servidor.send(200, "text/plain", "OK");
  } else {
    servidor.send(500, "text/plain", "Error PWM");
  }
}

bool conectarAlRouter() {
  Serial.println("Conectando al router de 2,4 GHz...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(kNombreRouter, kClaveRouter);
  const unsigned long inicio = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - inicio < 15000) {
    delay(250);
  }
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Sin conexion al router. Se intentara crear la red directa.");
    return false;
  }
  Serial.print("IP en el router: ");
  Serial.println(WiFi.localIP());
  return true;
}

void iniciarConexion() {
  Serial.println("Iniciando Wi-Fi...");
  redActiva = kUsarRedExistente && conectarAlRouter();
  if (!redActiva) {
    WiFi.mode(WIFI_AP);
    redActiva = WiFi.softAP(kRed, kClave, 1, 0, 2);
    if (!redActiva) {
      Serial.println("Error al crear la red Wi-Fi");
      return;
    }
    Serial.printf("Red Wi-Fi: %s\n", kRed);
    Serial.print("IP de la red directa: ");
    Serial.println(WiFi.softAPIP());
  }
  servidor.on("/", HTTP_GET, responderEstado);
  servidor.on("/estado", HTTP_GET, responderEstado);
  servidor.on("/angulo", HTTP_GET, responderAngulo);
  servidor.begin();
}

void revisarConexion() {
  if (redActiva) {
    servidor.handleClient();
  }
}

#else

constexpr char kNombreBluetooth[] = "ESP32_S14_SERVO";
BluetoothSerial bluetooth;

void iniciarConexion() {
  Serial.println("Iniciando Bluetooth clasico...");
  bluetooth.enableSSP();
#if ESP_ARDUINO_VERSION_MAJOR >= 4
  const bool listo = bluetooth.begin(kNombreBluetooth) == BTStatus::OK;
#else
  const bool listo = bluetooth.begin(kNombreBluetooth);
#endif
  if (listo) {
    Serial.printf("Bluetooth listo: %s\n", kNombreBluetooth);
  } else {
    Serial.println("Error al iniciar Bluetooth");
  }
}

void revisarConexion() {
  static char datos[4];
  static uint8_t longitud = 0;
  static bool desbordado = false;
  static unsigned long ultimoByte = 0;

  if (!bluetooth.hasClient()) {
    longitud = 0;
    desbordado = false;
    while (bluetooth.read() >= 0) {
      // Desechar bytes pendientes de la conexión anterior.
    }
    return;
  }
  if (millis() - ultimoByte >= 800) {
    longitud = 0;
    desbordado = false;
  }

  int byte;
  while ((byte = bluetooth.read()) >= 0) {
    ultimoByte = millis();
    if (byte == '\n') {
      datos[longitud] = '\0';
      const bool aceptado = !desbordado && moverServo(leerAngulo(datos));
      bluetooth.write(aceptado ? 'K' : 'E');
      longitud = 0;
      desbordado = false;
    } else if (byte != '\r') {
      if (longitud < sizeof(datos) - 1 && byte != '\0') {
        datos[longitud++] = static_cast<char>(byte);
      } else {
        desbordado = true;
      }
    }
  }
}

#endif

void setup() {
  Serial.begin(115200);
  delay(1000);
  iniciarConexion();
}

void loop() {
  revisarConexion();
  delay(5);
}
