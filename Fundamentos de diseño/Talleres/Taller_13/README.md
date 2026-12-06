# Taller 13 · Fundamentos de Diseño

- [Tarea de FoodScan en PDF](Tarea_S13_Diagrama_de_bloques_y_actuadores.pdf) · [Versión editable](Tarea_S13_Diagrama_de_bloques_y_actuadores.md)

## Actividad 1 · Control de velocidad y sentido

**Equipo 10 · Fundamentos de Diseño**

El [programa para Arduino Uno](Actividad_1/Actividad_1.ino) controla un motor DC GA12-N20 con un módulo L298N. En modo normal, el potenciómetro regula el PWM en sentido horario. Al mantener pulsado el botón, el motor cambia a sentido antihorario y el PWM aumenta en rampa. Al soltarlo, el programa corta el PWM de asistencia y retoma el control por potenciómetro después de una pausa.

## Conexiones

Cablear con la fuente regulable apagada y el USB desconectado. Usar el canal A del L298N.

| Señal | Conexión |
|---|---|
| Potenciómetro de 10 kΩ | Terminal central a `A0`. Un extremo a `5V` del Uno y el otro a `GND`. |
| Pulsador | Un contacto a `D2` y el otro a `GND`. Colocar la resistencia de 10 kΩ entre `D2` y `5V` como pull-up. |
| PWM | `D9` del Uno a `ENA` del L298N. Retirar el puente de `ENA` para conectar la señal PWM. |
| Sentido | `D7` a `IN1` y `D8` a `IN2`. |
| Motor | Un cable a `OUT1` y el otro a `OUT2`. |
| Alimentación del motor | Positivo de la fuente regulable al borne `Vs` del módulo, que puede estar marcado `+12V`. Ajustar la fuente según la tensión nominal de la unidad GA12-N20 que tengan. |
| Tierra común | Unir el negativo de la fuente, el `GND` del L298N y el `GND` del Uno. |
| Alimentación lógica | En el módulo rojo mostrado en el enunciado, retirar el puente del regulador `5V-EN` y conectar el `5V` del Uno, alimentado por USB, al borne `5V` del módulo. |

El puente de `ENA` habilita el canal A y el de `5V-EN` habilita el regulador de la placa. Identificar ambos antes de energizar. Verificar con el multímetro la polaridad y la tensión de la fuente. Para la primera prueba, fijar el motor en el banco y dejar el eje sin carga. Si el sentido normal queda invertido al mirar de frente el eje de salida, apagar la fuente y permutar los cables en `OUT1` y `OUT2`. [Pinout del Uno](https://docs.arduino.cc/resources/pinouts/ASX00037-full-pinout.pdf) · [Guía del módulo L298N](https://handsontec.com/dataspecs/module/L298N%20Motor%20Driver.pdf)

## Prueba en clase

1. Con la fuente del motor apagada y el potenciómetro en su mínimo, cargar el sketch seleccionando **Arduino Uno** y el puerto de la placa en el IDE. Abrir **Herramientas → Serial Plotter** a **115200 baudios**.
2. Encender la fuente del motor. Sin pulsar el botón, subir y bajar el potenciómetro. La lectura `ADC` cambia entre aproximadamente 0 y 1023 y el `PWM` entre 0 y 255. Verificar el sentido horario.
3. Dejar el potenciómetro a media escala. Mantener presionado el pulsador al menos dos segundos. `Pulsador` pasa a 1, el `PWM` cae a 0 durante la pausa de inversión y luego sube de forma gradual hasta 180. En esa rampa, `PWM_con_sentido` es negativo.
4. Soltar el pulsador. `PWM` cae a 0, se cumple la pausa y regresa al valor que fija el potenciómetro. `PWM_con_sentido` vuelve a ser positivo si el motor recibe PWM. Repetir soltando el botón antes de que termine la rampa.

Para la captura de la transición, dejar activo `PWM_con_sentido` en el Plotter. Su signo indica la dirección ordenada al puente H y su magnitud es el PWM aplicado, de 0 a 255. [Guía oficial del Serial Plotter](https://docs.arduino.cc/software/ide-v2/tutorials/ide-v2-serial-plotter/)

## Parámetros elegidos para el prototipo

| Parámetro ajustable en el sketch | Valor inicial |
|---|---|
| Pausa sin PWM antes de invertir | 200 ms |
| Rampa de asistencia | 1500 ms |
| Límite de asistencia | PWM 180 de 255 (≈71 % de ciclo útil) |
| Filtro al presionar el botón | 25 ms |

El módulo deja al motor desacelerar por inercia con `ENA` en cero. La pausa de 200 ms es un valor inicial de banco. Si el eje todavía gira al cambiar de sentido, aumentar `REVERSAL_PAUSE_MS` y repetir la prueba. [Hoja de datos del L298, tabla 5](https://www.st.com/resource/en/datasheet/l298.pdf)
