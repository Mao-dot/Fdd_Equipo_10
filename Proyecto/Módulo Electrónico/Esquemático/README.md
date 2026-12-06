# Electrónica v7

Esta revisión documenta las placas perforadas y la cámara Adafruit 5838 con conexión directa. El prototipo actual emplea una ESP32-CAM separada. [Conexiones del prototipo actual](../README.md).

[Descargar proyecto EasyEDA Pro v7 con placas perforadas](FoodScan_Esquematico_PCB.epro2.zip) · [Lista de materiales y compras](../BOM.md)

Importar el ZIP desde **Archivo → Importar → EasyEDA Professional**. El archivo contiene las hojas de la tarjeta principal y de pesaje y sus dos vistas de montaje en placas perforadas de 120 × 60 mm y 60 × 40 mm. Las asignaciones de red están en los pads. El montaje requiere puentes de cable o soldadura. [Referencia de importación](https://prodocs.easyeda.com/en/import-export/export-easyeda-pro/).

## Conexiones verificadas en el archivo

| Enlace | Conexión |
| --- | --- |
| TARA | J6.1 → GPIO14. J6.2 → GND. |
| CAPTURA | J7.1 debe ir a GPIO21 (U1.27). El cable de la etiqueta termina a 0,94 unidades del pin y GPIO21 tampoco tiene red en la vista de la placa. J7.2 → GND. |
| Puerta | J4.1 3,3 V, J4.2 GND, J4.3 DO → GPIO39. Verificar el nivel con puerta abierta y cerrada. |
| OLED | J3.1 GND, J3.2 3,3 V, J3.3 SCL → GPIO42, J3.4 SDA → GPIO41. Verificar el orden rotulado y las pull-ups a 3,3 V. |
| Pesaje | J5 ↔ J10 pin a pin. Pin 1 → 3,3 V, 2 → GND, 3 DOUT → GPIO1, 4 PD_SCK → GPIO2. J11.1–4 → E+, E−, A−, A+. Confirmar los cables en la celda recibida. |
| Cámara 5838 | J9.1–2 → 3,3 V y GND. J9.3–4 → GPIO5 y GPIO4 (SCL/SDA). J9.5–8 → GPIO6, 7, 13 y 15 (VS/HS/PCLK/XCLK). J9.9–16 → GPIO16, 17, 18, 12, 10, 8, 9 y 11 (D9–D2). RT y PD quedan libres. Verificar continuidad pin a pin y orientación del IDC. |
| Luz | J8.1 → GPIO40, J8.2 → GND. Revisar respuesta a 3,3 V y estado apagado al arrancar antes de montar los cuatro tramos. |
| Alimentación | J1.1/J1.2 → 5 V/GND de la ESP32. J2.1/J2.2 → 3,3 V/GND desde el buck externo para los periféricos. Se mantiene libre la salida 3V3 de la DevKit. C1 100 µF polarizado y C2 100 nF cerámico entre 3,3 V y GND. |

La revisión de redes comparó el esquema y los pads. Ambos tienen la misma omisión en GPIO21. C2 intercambia el orden de sus dos pines entre vistas y conserva ambas redes. La biblioteca de U2 rotula DOUT/PD_SCK como SDA/SCL. El HX711 usa su interfaz serie propia.

## Cableado fuera de las placas

El positivo de 12 V entra por el XT60, pasa por el fusible y el interruptor general y llega al bus protegido. Ese bus y el retorno común alimentan en paralelo los convertidores y la entrada de potencia del MOSFET. La salida de 5 V y su retorno llegan a J1.1 y J1.2. La salida de 3,3 V y su retorno llegan a J2.1 y J2.2. Los cuatro tramos LED de 12 V se conectan en paralelo a la salida de carga del MOSFET, con los bornes y la polaridad del módulo verificados en banco. J8.1 y J8.2 llevan control y masa a su entrada.

## Antes del montaje

1. Alinear el extremo de BTN_CAPTURA con GPIO21 en EasyEDA, sincronizar la tarjeta principal y comprobar la continuidad J7.1 → GPIO21. Configurar ambos pulsadores momentáneos como activos en bajo con pull-up en el firmware.
2. Confirmar la variante física y el rotulado del módulo ESP32. El símbolo se presenta como N16R8, pero su referencia de catálogo corresponde a N8R8.
3. Confirmar el modelo de la OLED y el HX711 recibido. El modelo de U2 separa las filas 21,46 mm. En la retícula de 2,54 mm puede hacer falta un arnés o adaptador. Los footprints de las borneras prevén perforación Ø1,40 mm, frente a Ø0,99 mm en la zona perforada del diseño.
4. Ajustar los convertidores antes de conectar periféricos. La DevKit se alimenta por USB o por el pin de 5 V según la configuración de la prueba. Usar masa común y llevar el retorno de las tiras por su ramal de potencia. Revisar el fusible tras medir consumo y arranque.
5. Con la 5838 en XCLK EXT, medir el reloj de GPIO15. El driver para ESP32-S3 usa un divisor entero y puede entregar unos 26,7 MHz al solicitar 24 MHz. Otra configuración de prueba usa su oscilador de 24 MHz en XCLK INT con XC sin señal externa. El autofoco requiere cerrar VM y cargar el firmware AF del sensor por SCCB. Probar iluminación constante durante la exposición para detectar bandas. [Adafruit](https://learn.adafruit.com/adafruit-ov5640-camera-breakout/pinouts) · [Driver ESP32-S3](https://github.com/espressif/esp32-camera/blob/master/target/esp32s3/ll_cam.c) · [Autofoco OV5640](https://github.com/espressif/esp32-camera#autofocus-ov5640).
6. Verificar alimentación, captura, tara, sensor de puerta y luz de forma individual. Buscar caída de tensión al capturar con luz y Wi-Fi activos. La carga nominal de iluminación es de unos 0,73 A a 12 V.

La revisión fue documental y de conectividad del archivo. Quedan pendientes comprobaciones en EasyEDA, montaje y mediciones de banco. [Guía ESP32-S3-DevKitC-1](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html).
