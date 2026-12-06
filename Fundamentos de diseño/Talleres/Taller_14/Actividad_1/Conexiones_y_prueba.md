# Actividad 1 · Mensajes Bluetooth en LCD 1602

La app transmite mensajes de hasta 32 caracteres por Bluetooth clásico al ESP32. El programa escribe 16 caracteres por fila y confirma la recepción a la app. El LCD muestra una versión sin tildes y convierte `ñ` en `n` para que el texto sea legible con distintas memorias de caracteres.

## Conexiones

![Esquema de conexiones entre el ESP32 y el LCD](Esquema_LCD_ESP32.svg)

El esquema corresponde a un ESP32 DevKit V1 con ESP32-WROOM y a un LCD 1602 paralelo de 5 V compatible con HD44780. Haz las conexiones con el USB desconectado y toma la numeración del pin 1 de la serigrafía del LCD.

| Pin LCD | Señal | Conexión |
|---|---|---|
| 1 | VSS | GND común |
| 2 | VDD | 5 V |
| 3 | V0 / VEE | GND, contraste fijo |
| 4 | RS | GPIO 23 |
| 5 | R/W | GND, modo escritura |
| 6 | E | GPIO 22 |
| 7–10 | D0–D3 | Libres |
| 11 | D4 | GPIO 21 |
| 12 | D5 | GPIO 19 |
| 13 | D6 | GPIO 18 |
| 14 | D7 | GPIO 17 |
| 15–16 | A / K | Libres hasta verificar la luz de fondo |

Al alimentar el ESP32 por USB, mide el pin `VIN/5V` respecto a GND. Si entrega alrededor de 5 V, úsalo para VDD del LCD. Si tu placa carece de esa salida, usa una fuente regulada de 5 V para el LCD y une los GND. Los seis GPIO permanecen a 3,3 V y el LCD debe aceptar ese nivel como alto. [Conexión paralela y pines del LCD](https://docs.arduino.cc/learn/electronics/lcd-displays) · [Umbrales de un LCD 1602 compatible](https://canaduino.ca/downloads/canaduino_lcd_1602_datasheet.pdf)

**Luz de fondo.** Mantén `A` y `K` abiertos hasta confirmar que tu módulo integra limitación de corriente y admite 5 V directos en esos pines. Si lo confirma, conecta `A` a 5 V y `K` al GND común. Un LCD azul de tipo negativo puede necesitar retroiluminación para leerlo. Si su luz requiere una resistencia externa, para conservar el montaje sin resistencia externa necesitarás un módulo que ya la incorpore.

## Carga y prueba

1. Abre `ESP32_LCD_Bluetooth/ESP32_LCD_Bluetooth.ino` en Arduino IDE. Selecciona `DOIT ESP32 DEVKIT V1` y el puerto USB de la placa. Instala el paquete de placas `esp32` de Espressif y la biblioteca `LiquidCrystal` de Arduino si el IDE las solicita. `BluetoothSerial` viene con el paquete ESP32. Compila y sube el programa.
2. Al arrancar, el LCD debe mostrar `Taller S14` y `Bluetooth listo`. Para probar primero el cableado, abre el Monitor Serie a **115200** con **Nueva línea**, envía `PRUEBA LCD` y verifica que aparezca en el LCD.
3. Importa `LCD_Bluetooth_S14.aia` desde **Projects → Import project (.aia) from my computer**. Para ejecutar la app en Android, usa **Connect → AI Companion** o genera un APK desde **Build**. [Importación de proyectos](https://appinventor.mit.edu/explore/ai2/share)
4. Empareja `ESP32_LCD_S14` en los ajustes Bluetooth del teléfono. En la app, abre **Seleccionar ESP32**, concede el permiso **Dispositivos cercanos** si Android lo solicita y selecciona el ESP32. Si acabas de conceder el permiso, vuelve a abrir el selector.
5. Envía `1234567890123456ABCDEFGHIJKLMNOP`. El LCD debe mostrar los números en la primera fila y las letras en la segunda. La app debe indicar **Mostrado en el LCD** al recibir la confirmación. Envía `Hola` para comprobar que desaparece el contenido anterior.
