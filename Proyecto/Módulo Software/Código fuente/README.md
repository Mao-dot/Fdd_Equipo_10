# Código fuente del prototipo

## Programas de las dos placas

- **ESP32-S3 principal:** carga [FoodScanScale.ino](FoodScanScale/FoodScanScale.ino). Lee el HX711, recibe la tara desde la PWA, controla la OLED y la luz, solicita la foto y devuelve la foto y el peso en la misma respuesta.
- **ESP32-CAM:** carga [FoodScanCamera.ino](FoodScanCamera/FoodScanCamera.ino). Anuncia `foodscan-cam.local` y toma una foto cuando la S3 la solicita. [Preparación de la cámara](FoodScanCamera/README.md).

| Señal | ESP32-S3 |
| --- | --- |
| HX711 DT | GPIO1 |
| HX711 SCK | GPIO2 |
| OLED SDA y SCL | GPIO41 y GPIO42 |
| Módulo MOSFET, PWM | GPIO40 |

HX711 y OLED se alimentan desde 3V3 y comparten GND con la ESP32-S3. La celda de la Truper va al HX711 con rojo a E+, negro a E−, azul a A+ y blanco a A−. La tara se envía por Wi‑Fi y GPIO14 queda libre. La ESP32-CAM se comunica con la S3 por Wi‑Fi.

1. En Arduino IDE instala **esp32** de Espressif, **HX711 Arduino Library** de Bogdan Necula y **U8g2**. Selecciona **ESP32S3 Dev Module** o la variante exacta de tu placa.
2. Copia `config.example.h` a `config.h` en cada carpeta. Escribe en ambas el SSID y la clave de la misma red Wi‑Fi de 2,4 GHz. Los archivos locales están excluidos de Git. El controlador OLED inicial es SH1106 de 128×64. Para una SSD1306, cambia `FOODSCAN_OLED_SSD1306` a `1` en la S3.
3. Carga cada sketch en su placa. Abre el monitor serial a **115200 baudios** con fin de línea. La IP de la balanza aparece también en la OLED. Si el router no resuelve `foodscan-cam.local`, copia la IP que imprime la cámara y úsala como `FOODSCAN_CAMERA_HOST` en el `config.h` de la S3.
4. Con el plato vacío y quieto, envía **`TARE`**. Pon una masa conocida, espera a que se estabilice y envía **`CAL 500`** si pesa exactamente 500 g. El factor se guarda en la ESP32. Contrasta la lectura con otra masa conocida y vuelve a hacer tara con el plato vacío antes de escanear.
5. Pon el teléfono en la misma red. Abre la PWA en Chrome compatible por HTTPS, entra a **Perfil → Conexión del prototipo** e ingresa la IP de la **S3**. Acepta el permiso de red local si aparece. Tras el mensaje de bienvenida, pon el plato vacío, pulsa **Tara** en la app, añade la comida y pulsa **Escanear**. Puedes volver a tarar con el plato quieto. El rango de análisis es 10–3000 g netos.

La PWA consulta `GET /api/scale/reading`, aplica la tara remota con `POST /api/scale/tare` y solicita `POST /api/scale/scan`. La S3 enciende la luz, comprueba la estabilidad del peso, solicita `GET /capture` a la cámara y apaga la luz. La respuesta del escaneo es `image/jpeg` con el peso de esa foto en `X-FoodScan-Weight`. Las peticiones de la PWA llevan `X-FoodScan: 1` y el firmware solo autoriza los orígenes web configurados.
