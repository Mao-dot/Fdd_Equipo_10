# Tarea S13: diagrama de bloques y actuadores de FoodScan

**Equipo 10 · Fundamentos de Diseño · Módulo Electrónico IV · 1 de diciembre de 2026**

La [revisión técnica del 2 de diciembre](../../../Proyecto/Revision_entrega_2026-12-02.md) documenta el estado de CAPTURA, el montaje y la verificación. El [PDF entregado](Tarea_S13_Diagrama_de_bloques_y_actuadores.pdf) conserva el original.

Esta tarea describe el hardware del prototipo FoodScan con el diagrama de bloques de un sistema embebido visto en la clase S13. También revisa, con la teoría de la clase, qué actuadores necesita el prototipo. Las piezas y conexiones salen de tres fuentes:

- el esquemático «FoodScan_Esquematico_v7 PCB copy», con sus dos placas perforadas: la Tarjeta principal y la Tarjeta de pesaje;
- el modelo 3D final, armado a partir de esas dos placas;
- la lista de compra vigente (BOM), para el cableado de alimentación que va fuera de las placas.

## 1. Diagrama de bloques

![Diagrama de bloques del hardware de FoodScan](imagenes/FoodScan_diagrama_de_bloques.png)

La figura sigue el modelo de la clase:

- Los sensores llegan al procesador a través del acondicionamiento de señales.
- El procesador maneja el actuador a través de la unidad de salida.
- El procesador se comunica con el usuario por la interfaz humana.

FoodScan no lleva batería. El bloque de energía es una fuente externa de 12 V, con su protección y dos convertidores. Como en la diapositiva, las líneas rojas punteadas son alimentación y la azul es la interfaz con el usuario. Los códigos entre paréntesis (D07, E13…) son los subensambles del modelo 3D final.

## 2. Piezas de cada bloque

| Bloque | Pieza | Qué hace en FoodScan | Conexión | Modelo 3D |
|---|---|---|---|---|
| Alimentación | Fuente externa de 12 V CC, 5 A y 60 W | Entrega la energía. Es un cargador que queda fuera de la caja. | Cable con XT60 aéreo | No se modela (es externa) |
| Alimentación | Conector XT60 de panel | Entrada de 12 V | Positivo hacia el fusible | D07 en la placa P09 (E05) |
| Alimentación | Portafusible con fusible 5 × 20 | Corta el circuito si hay sobrecorriente | En serie con el positivo | D09 en P09 (E05) |
| Alimentación | Interruptor general | Enciende y apaga el equipo | Corta el positivo | D08 en P09 (E05) |
| Alimentación | Convertidor LM2596 | Baja de 12 V a 5 V para la ESP32 | Bornera J1 → pin 5V | D06 sobre la placa P40 |
| Alimentación | Regulador XL4015 | Baja de 12 V a 3,3 V para la cámara, el HX711, el SA06 y la OLED | Bornera J2, con C1 de 100 µF y C2 de 100 nF | M03 en P40 (E13) |
| Sensor | Celda de carga de 5 kg | Mide el peso del plato con galgas en puente de Wheatstone | J11: rojo E+, negro E−, blanco A−, verde A+ | B03 en la balanza (E09) |
| Sensor | Cámara OV5640 Adafruit 5838 | Toma la foto del plato (5 MP, autofoco, lente de 120°) | Conector J9 de 2 × 9 | CAM1 en el puente P31 (E07) |
| Sensor | Sensor reed SA06 con imán N35 | Detecta si la puerta está cerrada | J4: 3,3 V, GND y DO | SA06 en el frente (E06), imán P30 en la puerta (E03) |
| Acondicionamiento | Módulo HX711 | Amplifica los milivoltios del puente y los convierte en un número de 24 bits | J11 → U2, y de U2 → J10 → cable → J5 | D04 sobre la Tarjeta de pesaje D02 (E12) |
| Acondicionamiento | Electrónica de la cámara | El OV5640 digitaliza la imagen con su ADC e ISP y la entrega por un bus paralelo de 8 bits, más SCCB (I²C) | J9 | Parte de CAM1 |
| Acondicionamiento | Salida del SA06 | El módulo entrega el cierre del reed como un nivel lógico | DO → J4 | Parte del SA06 |
| Procesador | ESP32-S3-DevKitC-1 N16R8 | Lee el peso, toma la foto, atiende los pulsadores, muestra datos y regula la luz. Tiene Wi-Fi y 8 MB de PSRAM para guardar la imagen. | U1, enchufada en la Tarjeta principal | D03 sobre la Tarjeta principal D01 (E11) |
| Unidad de salida | Módulo MOSFET LR7843 con optoacoplador PC817 | Etapa de potencia: con la señal de 3,3 V de la ESP32, conmuta los 12 V de las tiras | J8 (PWM y GND), más 12 V del bus | M02 en P40 (E13) |
| Actuador | 4 tiras LED COB de 12 V | Iluminan el plato de forma pareja para la foto | Salida del LR7843 | LED1 a LED4 en perfiles con difusor (E08) |
| Interfaz humana | Pantalla OLED de 1,3" SH1106 | Muestra el peso y el estado | J3: GND, 3,3 V, SCL y SDA | D05 en P11 y P43 (E06) |
| Interfaz humana | Pulsador TARA | Pone la balanza en cero | J6: señal y GND | Frente (E06) |
| Interfaz humana | Pulsador CAPTURA | Ordena tomar la foto | J7: señal y GND | Frente (E06) |

## 3. Verificación de las conexiones

Cada conexión de la figura se comprobó contra el archivo del proyecto:

1. Se reconstruyó la netlist de las dos hojas del esquemático a partir de sus cables, etiquetas de red y pines.
2. Se compararon las redes de las dos hojas con las asignaciones de los pads de las dos placas. Ambas vistas omiten la unión de CAPTURA a GPIO21. C2 intercambia el orden de sus pines y conserva las mismas dos redes.
3. El conector de la cámara se comparó con el diagrama de pines de Adafruit.

| Enlace | Bornera y pin | Pin de la ESP32 | Red | Estado |
|---|---|---|---|---|
| Celda → HX711 | J11.1 a J11.4 → U2 E+, E−, A−, A+ | — | E+, E−, A−, A+ | ✔ |
| Datos del HX711 | U2 DOUT → J10.3 → cable → J5.3 | GPIO1 | HX_DOUT | ✔ |
| Reloj del HX711 | U2 SCK → J10.4 → cable → J5.4 | GPIO2 | HX_SCK | ✔ |
| Alimentación de la Tarjeta de pesaje | J5.1 y J5.2 → J10.1 y J10.2 → U2 VCC y GND | — | +3V3, GND | ✔ |
| Cámara, SCCB | J9.3 SCL, J9.4 SDA | GPIO5, GPIO4 | CAM_SCL, CAM_SDA | ✔ |
| Cámara, sincronismo y reloj | J9.5 VS, J9.6 HS, J9.7 PCLK, J9.8 XCLK | GPIO6, GPIO7, GPIO13, GPIO15 | CAM_VS, CAM_HS, CAM_PCLK, CAM_XCLK | ✔ |
| Cámara, datos | J9.9 a J9.16 (D9 a D2) | GPIO16, 17, 18, 12, 10, 8, 9 y 11 | CAM_D9 a CAM_D2 | ✔ |
| Cámara, alimentación | J9.1 (3V), J9.2 (G) | — | +3V3, GND | ✔ |
| Cámara, RT y PD | J9.17, J9.18 | Sin conexión | — | ✔ La placa trae sus propias resistencias. |
| Sensor de puerta | J4.3 (DO); J4.1 y J4.2 de alimentación | GPIO39 | PUERTA | ✔ |
| Pantalla OLED | J3.3 SCL, J3.4 SDA; J3.1 GND, J3.2 3,3 V | GPIO42, GPIO41 | OLED_SCL, OLED_SDA | ✔ |
| Pulsador TARA | J6.1, y J6.2 a GND | GPIO14 | BTN_TARA | ✔ |
| Pulsador CAPTURA | J7.1, y J7.2 a GND | GPIO21 | BTN_CAPTURA | ✘ Ver la nota. |
| Control de la luz | J8.1, y J8.2 a GND | GPIO40 | LED_CTRL | ✔ |
| 5 V de la ESP32 | J1.1 → pin 5V; J1.2 → 4 pines GND | 5V, GND | +5V, GND | ✔ |
| Riel de 3,3 V | J2, con C1 y C2 | Los pines 3V3 de la placa quedan libres | +3V3, GND | ✔ |

**Nota sobre CAPTURA.** En el esquemático, el cable de la etiqueta BTN_CAPTURA termina a 0,94 unidades del pin GPIO21 de U1. EasyEDA lo toma como desconectado, así que la red solo llega a J7. Para corregirlo hay que llevar ese extremo hasta el pin y volver a actualizar la PCB. En la placa perforada, el cable va a GPIO21, como indica la nota del esquemático.

**Otras comprobaciones**

- **Conector de la cámara.** J9 coincide par por par con el header 2 × 9 de la Adafruit 5838:

  | Pines de J9 | 1-2 | 3-4 | 5-6 | 7-8 | 9-10 | 11-12 | 13-14 | 15-16 | 17-18 |
  |---|---|---|---|---|---|---|---|---|---|
  | Header de la cámara | 3V-G | SCL-SDA | VS-HS | PC-XC | D9-D8 | D7-D6 | D5-D4 | D3-D2 | RT-PD |

  Se puede usar un cable plano sin cruzar hilos, marcando el pin 1 en ambos extremos.
- **Puentes de la cámara.**
  - La 5838 viene con XCLK en EXT. Medir la frecuencia efectiva en GPIO15, porque el driver puede aproximar los 24 MHz solicitados con un divisor entero.
  - Para el autofoco hay que cerrar el puente VM y cargar el firmware AF del sensor mediante SCCB.
  - SDA y SCL ya tienen resistencias pull-up en el módulo Adafruit 5838.
- **Pines de la cámara.** Es la misma asignación que usa la placa ESP32-S3-EYE de Espressif, así que el programa puede partir de esa configuración en la librería esp32-camera.
- **Pines reservados de la ESP32.** No se usa ninguno:
  - GPIO35 a 37, que ocupa la PSRAM octal de la N16R8;
  - GPIO0, 3, 45 y 46, que son pines de arranque;
  - GPIO19 y 20, del USB;
  - GPIO43 y 44, del puerto serie de programación.
- **Pulsadores.** Van entre la señal y GND sin resistencia externa. El programa debe activar la pull-up interna y leerlos como activos en bajo.
- **Cableado fuera de las placas.** La fuente, el XT60, el fusible, el interruptor, los convertidores, el LR7843 y las tiras se conectan según el [módulo electrónico](../../../Proyecto/M%C3%B3dulo%20Electr%C3%B3nico/Esquem%C3%A1tico/README.md#cableado-fuera-de-las-placas).

## 4. Actuadores según la clase

### 4.1 Qué necesita el prototipo

FoodScan pesa un plato y le toma una foto dentro de una cámara cerrada. Para que la foto sirva, el plato debe estar iluminado de forma pareja y con la misma intensidad en cada captura.

Los soportes mecánicos mantienen fija la posición del plato y de la cámara:

- la cámara va fija en el puente P31;
- el plato descansa sobre la balanza;
- la puerta se abre a mano y queda cerrada con su pestillo e imán.

La iluminación es el actuador que se seleccionó como salida del sistema embebido. El módulo de cámara mueve internamente la lente durante el autofoco.

### 4.2 Revisión de los actuadores de la clase

| Actuador | Cómo funciona (clase) | ¿Lo necesita FoodScan? | Razón |
|---|---|---|---|
| Motor de corriente continua | Rotación continua. Se controla con PWM y su torque es proporcional a la corriente. | No, en este prototipo | Nada gira. Serviría para un ventilador que saque el vapor de la comida caliente (punto 4.4). |
| Servomotor | Control de posición en lazo cerrado, de 0° a 180° | No | La cámara y el plato tienen posición fija, así que no hay nada que orientar. |
| Motor paso a paso | Posición precisa y buena retención | No | Solo haría falta en una base giratoria que fotografíe el plato desde varios ángulos, y eso no está en el alcance. |
| Motor vibrador | Masa excéntrica (ERM) o LRA para avisos táctiles | No | El equipo está sobre una mesa y el usuario ve el resultado en la pantalla. |
| Válvula solenoide | Abre o cierra el paso de líquidos y gases | No | No hay fluidos. |
| Cerrojo solenoide | Bloqueo binario de carrera corta | No | La puerta ya queda cerrada con pestillo e imán, y el sensor reed avisa si está abierta. Un cerrojo solo sumaría consumo y otra etapa de potencia. |

### 4.3 El actuador del prototipo: iluminación controlada con transistor

- **Por qué hace falta un transistor.** Las 4 tiras consumen unos 8,8 W a 12 V, es decir I = P / V = 8,8 W / 12 V ≈ 0,73 A. Un pin de la ESP32 trabaja a 3,3 V y solo entrega unas decenas de miliamperios, así que no puede encenderlas directamente.
- **Cómo es la etapa.** Como enseña la clase, se usa un transistor como interruptor. El módulo LR7843 lleva:
  - un MOSFET que une el retorno (el negativo) de las tiras con GND cuando recibe la señal;
  - un optoacoplador PC817 en la entrada de control. La distribución de alimentación prevista comparte masa.
- **Control por PWM.** La ESP32 envía una señal PWM por GPIO40, el mismo método que la clase indica para los motores de corriente continua. Al variar el ciclo de trabajo se ajusta el brillo hasta que la foto salga bien expuesta.
- **Encendido solo al capturar.** La luz se enciende justo antes de la captura y se apaga después. Así cada foto tiene la misma iluminación, y las tiras (IP20, hasta 40 °C según su etiqueta) se calientan menos dentro de la caja.
- **Compatibilidad.** El módulo acepta cargas de 6 a 28 V y señal de 3,3 V o 5 V, así que trabaja directamente con el bus de 12 V y con la ESP32.

### 4.4 Si más adelante se agrega un motor

Si las pruebas con comida caliente muestran vapor, la opción de la clase es un motor de corriente continua: un ventilador de 12 V controlado por PWM desde otro GPIO libre, con una etapa MOSFET igual a la de las tiras. A diferencia de las tiras, el motor es una carga inductiva y necesita un diodo de rueda libre en paralelo para proteger el transistor. Esto queda como mejora y no forma parte del prototipo actual.

### 4.5 Comparativa de la clase aplicada a FoodScan

| Tecnología | Velocidad | Precisión | Torque o fuerza | Costo | En FoodScan |
|---|---|---|---|---|---|
| Motor DC | Muy alta | Baja | Media | Bajo | Mejora posible (ventilador) |
| Servomotor | Media | Alta | Alta | Medio-alto | No se usa |
| Paso a paso | Baja-media | Muy alta | Media (retención) | Medio | No se usa |
| Solenoide | Instantánea | Media | Baja (carrera corta) | Bajo | No se usa |
| Iluminación LED con MOSFET | Instantánea | Brillo regulable por PWM | No aplica | Bajo | Es el actuador del prototipo |

## 5. Fuentes

- Clase S13, Módulo Electrónico IV: Actuadores. Diagrama de bloques de un sistema embebido, tipos de actuadores y comparativa.
- Esquemático: [proyecto EasyEDA Pro v7](../../../Proyecto/M%C3%B3dulo%20Electr%C3%B3nico/Esquem%C3%A1tico/FoodScan_Esquematico_PCB.epro2.zip)
- Modelo 3D final: [módulo mecánico](../../../Proyecto/M%C3%B3dulo%20Mec%C3%A1nico/README.md)
- Lista de compra: [BOM.md](../../../Proyecto/M%C3%B3dulo%20Electr%C3%B3nico/BOM.md)
- Adafruit, «Adafruit OV5640 Camera Breakouts», página de pines: <https://learn.adafruit.com/adafruit-ov5640-camera-breakout/pinouts>

El diagrama vectorial se conserva en la [página 2 del PDF](Tarea_S13_Diagrama_de_bloques_y_actuadores.pdf#page=2).
