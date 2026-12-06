#include <BluetoothSerial.h>
#include <esp_arduino_version.h>

BluetoothSerial bluetooth;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Iniciando Bluetooth...");

#if ESP_ARDUINO_VERSION_MAJOR >= 4
  const bool listo = bluetooth.begin("ESP32_PRUEBA_BT") == BTStatus::OK;
#else
  const bool listo = bluetooth.begin("ESP32_PRUEBA_BT");
#endif

  Serial.println(listo ? "Bluetooth listo: ESP32_PRUEBA_BT" : "Error al iniciar Bluetooth");
}

void loop() {
  while (bluetooth.available()) {
    const int dato = bluetooth.read();
    if (dato >= 0) {
      Serial.write(dato);
      bluetooth.write(dato);
    }
  }
  delay(10);
}
