# Electrónica del prototipo actual

La ESP32-S3 recibe la medición del HX711 y pide la foto a la ESP32-CAM por Wi‑Fi. La tara se ordena desde la PWA.

| Elemento | Conexión documentada |
| --- | --- |
| Celda Truper | Rojo a E+, negro a E−, azul a A+ y blanco a A− en el HX711 |
| HX711 | VCC a 3V3, GND común, DT a GPIO1 y SCK a GPIO2 |
| Pantalla OLED | VCC a 3V3, GND común, SDA a GPIO41 y SCL a GPIO42 |
| Control de iluminación | PWM en GPIO40 hacia el módulo MOSFET |
| Cámara | ESP32-CAM separada, con solicitudes de captura por Wi‑Fi |

GPIO14 queda libre con la tara remota. El procedimiento de carga y calibración está junto al [firmware](../Módulo%20Software/Código%20fuente/README.md).

El esquemático EasyEDA del montaje actual está pendiente de publicar. El [último proyecto editable de EasyEDA](Esquemático/README.md) corresponde al montaje anterior de placas perforadas. Su [lista de materiales](BOM.md) registra las piezas previstas para ese diseño.
