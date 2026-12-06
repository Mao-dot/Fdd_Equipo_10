# Actividad 2 · Servo de 270° con MIT App Inventor

La app envía el ángulo seleccionado por Bluetooth clásico o Wi-Fi. El ESP32 confirma que aplicó el PWM. La confirmación aparece como **Orden de …° aceptada**. Puedes probar ambas conexiones con el servo desconectado.

## Archivos

- `Control_Servo_S14.aia` es el proyecto editable para MIT App Inventor.
- `Control_Servo_WiFi_S14.aia` es la variante solo Wi-Fi. Tiene un campo para la IP del ESP32 y acepta la ruta `/angulo?val=` del programa del taller y del ejemplo con router.
- `ESP32_Servo_S14/ESP32_Servo_S14.ino` es el programa para la placa **DOIT ESP32 DEVKIT V1**. El modo predeterminado para esta prueba es Wi-Fi (`S14_USAR_WIFI 1`). Para volver a Bluetooth, cambia el valor a `0` y vuelve a cargar el programa.
- `Prueba_Bluetooth_ESP32/Prueba_Bluetooth_ESP32.ino` es la prueba simple que anuncia `ESP32_PRUEBA_BT` y devuelve lo que recibe por Bluetooth clásico.

## Probar la conexión con la placa sola

**Wi-Fi directo al ESP32**

1. Carga `ESP32_Servo_S14.ino` con `S14_USAR_WIFI 1`. Abre el Monitor Serie a **115200**. El programa muestra `Red Wi-Fi: ESP32-S14-SERVO` y la IP del ESP32.
2. En Android, entra a la red **`ESP32-S14-SERVO`** con la clave **`TallerS14Servo`**. Si Android indica que la red carece de Internet, elige permanecer conectado.
3. Abre **`http://192.168.4.1/estado`** desde el navegador del teléfono. La respuesta esperada es `OK`. Con esta ruta el ESP32 deja el PWM apagado.
   Para comprobar una orden de movimiento, abre `http://192.168.4.1/angulo?valor=135`. Esta ruta aplica el PWM y devuelve `OK` cuando el ESP32 acepta el ángulo.
4. Importa `Control_Servo_WiFi_S14.aia` en MIT App Inventor. Genera e instala primero el APK con **Build → Android App (.apk)** y luego conéctate a la red del ESP32. En la app, conserva la IP `192.168.4.1`, pulsa **Probar Wi-Fi** y aplica `135°`. [Importación de proyectos](https://appinventor.mit.edu/explore/ai2/share)

**Wi-Fi mediante el router**

1. En `ESP32_Servo_S14.ino`, pon `kUsarRedExistente` en `true` y escribe localmente el nombre y la clave de tu red de **2,4 GHz** en `kNombreRouter` y `kClaveRouter`. Vuelve a cargar el programa.
2. Abre el Monitor Serie a **115200** y anota **IP en el router**. Conecta el teléfono al mismo router y escribe esa IP en la app solo Wi-Fi. Para comprobar desde el navegador, abre `http://IP_DEL_ESP32/estado` y sustituye `IP_DEL_ESP32` por la dirección real.
3. Si el ESP32 no logra conectarse al router, intenta crear su red directa `ESP32-S14-SERVO`. El Monitor Serie muestra el modo que arrancó.

La variante solo Wi-Fi también puede enviar órdenes al ejemplo original con router. En ese caso usa la IP que imprime ese ejemplo y su pin de señal `GPIO 18`. El programa del taller usa `GPIO 23`.

**Bluetooth**

1. Verifica la prueba simple `ESP32_PRUEBA_BT` con la placa sola. Si el Monitor Serie muestra `Brownout detector was triggered`, corrige la alimentación y repite la prueba. [Detector de caída de tensión del ESP32](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/fatal-errors.html#brownout)
2. Carga `ESP32_Servo_S14.ino` con `S14_USAR_WIFI 0`. Empareja **`ESP32_S14_SERVO`** desde los ajustes de Android. Si Android conserva el nombre `ESP32_PRUEBA_BT`, desvincula ese dispositivo y vuelve a buscar.
3. Abre la app, pulsa **Conectar Bluetooth** y selecciona el ESP32 emparejado. Concede el permiso **Dispositivos cercanos** si Android lo solicita y vuelve a abrir el selector. [Componente BluetoothClient](https://ai2.appinventor.mit.edu/reference/components/connectivity.html#BluetoothClient)

En cualquiera de los modos, pulsa **Aplicar posición** con `135°` para probar un envío. Con el servo desconectado puedes comprobar el mensaje de aceptación en la app y la orden con el pulso en el Monitor Serie.

## Cableado del servomotor

![Esquema del ESP32, el servo y la fuente externa](Esquema_Servo_ESP32.svg)

Cablea con el USB y la fuente del servo desconectados. Identifica las tres señales en la etiqueta o ficha de tu servo. El ESP32 se alimenta por USB y la fuente externa alimenta el motor.

| Señal del servo | Conexión |
|---|---|
| `Señal PWM` | `GPIO 23` del ESP32 (`D23` o `IO23` en la serigrafía) |
| `V+` | Positivo de la fuente externa regulada, al voltaje indicado por el fabricante del servo |
| `GND` | Negativo de la fuente externa y un pin `GND` del ESP32 |

La fuente del servo debe cubrir la corriente de arranque o bloqueo indicada para ese modelo. Usa una entrada PWM que acepte 3,3 V o el adaptador de nivel que especifique el fabricante. El positivo de la fuente externa va al servo. Une los negativos para dar referencia común a la señal.

## Ajuste de los 270°

El deslizador solicita ángulos entre `0°` y `270°`. El firmware arranca con **1000–2000 µs** como intervalo de prueba, a **50 Hz**. El recorrido real depende del modelo y se calibra en `kPulsoMinUs` y `kPulsoMaxUs`. [PWM LEDC del ESP32](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/ledc.html)

Con el eje libre y sin carga, aplica `135°` primero. Mueve el control en pasos cortos a ambos lados. Usa la ficha de tu unidad para ampliar los límites de pulso de forma gradual y comprueba el recorrido con un transportador. Si el eje llega a un tope o vibra, vuelve hacia el centro y reduce el extremo correspondiente.
