# Firmware de la ESP32-CAM

Usa `FoodScanCamera.ino` en la placa que lleva la cámara. El sketch toma una foto cuando la ESP32-S3 principal la solicita por Wi‑Fi.

1. Copia `config.example.h` como `config.h` en esta carpeta y completa el nombre y la clave de la misma red Wi‑Fi de 2,4 GHz que usa la ESP32-S3.
2. En Arduino IDE, selecciona **AI Thinker ESP32-CAM** como placa y el puerto de su grabador USB. Abre `FoodScanCamera.ino` y cárgalo.
3. Abre el monitor serie a **115200** y reinicia la placa. Verás la IP y la URL de captura. Para comprobar el montaje, abre `http://foodscan-cam.local/capture` o `http://<IP de la cámara>/capture` desde la misma red.

El sketch presupone una ESP32-CAM con [pinout AI Thinker](https://github.com/espressif/arduino-esp32/blob/master/libraries/ESP32/examples/Camera/CameraWebServer/camera_pins.h). Usa el controlador de Espressif, que incluye [soporte para OV3660](https://github.com/espressif/esp32-camera#supported-sensor).

`GET /capture` entrega un JPEG de hasta 128 KiB con `Content-Length`. Cada solicitud descarta el fotograma que ya estaba en cola y captura otro. Durante el escaneo normal, la S3 enciende la iluminación antes de pedir la foto. La cámara anuncia el nombre local `foodscan-cam.local`.
