# Lista de materiales y compras · FoodScan

**Revisión del 2 de diciembre de 2026** · Montaje v7 en dos placas perforadas. El equipo registró las compras previas en la [lista de noviembre](https://github.com/Mao-dot/Fdd_Equipo_10/blob/6be7181d4bb6b089c4cce72aa1c13ebb228846ff/Proyecto/M%C3%B3duloElectr%C3%B3nico/BOM.md). La disponibilidad de tienda corresponde a lo publicado en la consulta y queda sujeta al despacho. [Conexiones y comprobaciones](Esquemático/README.md).

## 1. Disponible según el registro del equipo

| Cant. | Material | Comprobación al preparar el montaje |
| ---: | --- | --- |
| 1 | ESP32-S3 DevKitC-1 | Confirmar revisión, memoria y distribución de pines. El símbolo dice N16R8, su número de parte apunta a N8R8. |
| 1 de cada | Celda de carga y módulo HX711 | El diseño requiere 5 kg. Verificar capacidad de la pieza recibida, asignación de cables y terminales. La base usa una celda de 80 × 12,7 × 12,7 mm con M5 en el extremo fijo y M4 en el libre. |
| 1 | OLED | Confirmar 1,3″, SH1106, I²C, orden de pines y dimensiones sobre P11. |
| 1 de cada | Portafusible K3025 y convertidor de 12 V → 5 V | El cartucho de 5 × 20 mm se cotiza aparte. Verificar el modelo del buck y ajustarlo a 5,0 V antes de conectar la ESP32. |
| 1 rollo | Tira LUZPE 6C1 blanca 12 V, 11 W/m | Cuatro tramos de aprox. 200 mm cortados en las marcas. Consumo nominal total de 8,8 W y 0,73 A. |

## 2. Pendiente de comprar o confirmar en inventario

| Cant. | Material | Referencia y condición |
| ---: | --- | --- |
| 1 | Fuente externa 12 V CC, 5 A, 60 W | S/27, stock publicado. Verificar tensión, polaridad y diámetro del conector DC para el adaptador a XT60. La fuente queda fuera del equipo. [MTLAB WQ48](https://mtlab.pe/producto/adaptador-de-voltaje-ac-dc-12v-5a-fuente-12v-5a-tipo-cargador/) |
| 1 | XL4015 ER22 con borneras | S/17, stock publicado. Ajustar a 3,30 V para los periféricos. [MTLAB ER22](https://mtlab.pe/producto/step-down-xl4015-reductor-de-voltaje-buck-dc-dc/?attribute_modelo-sku=ER22) |
| 1 + 1 | Sensor reed SA06 e imán N35 Ø5 × 3 mm | S/7 y S/0,50, stock publicado. Montar provisionalmente para verificar distancia y estado lógico de la puerta. [SA06](https://mtlab.pe/producto/modulo-interruptor-magnetico-reed-switch-salida-digital/) · [Imán](https://mtlab.pe/producto/imanes-de-neodimio-n35-diametro-4mm-y-5mm/?attribute_diametro=5mm&attribute_espesor=3mm) |
| 1 | Cámara Adafruit 5838, OV5640 con autofoco | US$14,95 publicados por distribuidores. Confirmar despacho a Perú, plazo y si se incluyen cabeceras. El modelo de foco fijo tiene otra referencia. [Adafruit](https://www.adafruit.com/product/5838) · [DigiKey](https://www.digikey.com/es/products/detail/adafruit-industries-llc/5838/22163173) · [Mouser](https://www.mouser.pe/en/ProductDetail/Adafruit/5838) |
| 1 | MOSFET LR7843 con PC817 o equivalente validado | La ficha del LR7843 muestra agotado. AOD4184 de un canal con PC817 publicado a S/4 como candidato. Confirmar bornes, conmutación a 3,3 V y forma de sujeción en P40. [LR7843](https://www.electromania.pe/producto/modulo-de-fet-tubo-mosfet-mos-de-aislamiento-lr7843/) · [AOD4184 en Sawers](https://sawers.com.pe/aod4184-modulo-de-transistor-mosfet-con-aislamiento) |
| 1 + 1 | XT60E-M de panel y XT60 aéreo hembra | Para entrada P09 y cable DC. La hembra se vende también en par. Medir conectores y recorte. [Panel](https://bracsan.pe/producto/conector-xt60-macho-para-panel-amass-xt60e-m/) · [Aéreo](https://bracsan.pe/producto/conector-xt60-macho-hembra-bala-para-bateria-lipo-amass-xt60/) |
| 1 + 2 | Interruptor general 12 V CC y pulsadores momentáneos Ø16 mm | Referencias KAVTO KV-AE R 26 y LA128AY-11D. Pulsadores en COM/NO y GND. El LED interno de 24 V no se utiliza. [Interruptor](https://bracsan.pe/producto/interruptor-switch-con-luz-uso-automotriz-4-pines-on-off-35a-12vdc-18a-24vdc-kavto-kv-ae-r-26/) · [Pulsador](https://bracsan.pe/producto/pulsador-16mm-250vac-3a-spdt-1no1nc-con-led-24vdc-la128ay-11d/) |
| 1 | Cartucho fusible 5 × 20 mm | Seleccionar corriente, curva y capacidad de interrupción para CC tras medir carga y arranque con la fuente. [Ejemplo de ficha con rating en CC](https://www.eaton.com/content/dam/eaton/products/electronic-components/resources/data-sheet/eaton-s505h-vac-time-delay-fuses-data-sheet.pdf) |
| 6 / 3 / 4 / 2 | Empalmes rápidos WC14 / WC12 / WC01 / WC02 | Confirmar continuidad. WC02 tiene dos canales independientes. [Variantes MTLAB](https://mtlab.pe/producto/conector-electrico-empalme-rapido-cables-28awg-a-12awg/) |
| 1 m / 2 m por color / 1 bolsa de cada | Cable bipolar AWG18, flexible rojo y negro AWG22, y jumpers WU14/WU16 | Marcar polaridad. Verificar retención del calibre en las borneras y reservar los jumpers delgados para cabeceras adecuadas. [AWG18](https://bracsan.pe/producto/cable-de-control-negro-de-2-hilos-18awg-hurricane-cc-2x18/) · [AWG22](https://sawers.com.pe/componentes/cables-y-protoboard/cable-flexible-siliconado-awg-1mts) · [Jumpers](https://mtlab.pe/producto/cables-jumper-dupont/) |
| 2, o 1 placa grande para cortar | Placas perforadas 120 × 60 y 60 × 40 mm, retícula de 2,54 mm | La placa 12 × 18 cm BB98 se publicó a S/10,50 con stock y permite cortar los dos formatos. Confirmar diámetro de taladro, taladros de fijación y holguras. [MTLAB](https://mtlab.pe/producto/placa-de-fibra-de-vidrio-perforada-2-caras-tipo-galleta/) |
| 5 / 1 / 4 | Borneras para placa 2P / 3P / 4P, paso 5,08 mm | El footprint prevé taladro Ø1,40 mm. Presentar una bornera sobre la placa antes de comprar el juego. [Bornera 2P](https://mtlab.pe/producto/bc00/) · [Catálogo de borneras](https://electronicajuana.pe/producto-categoria/partes-y-piezas/) |
| 1 + 1 | Cabecera IDC macho 2 × 9 y arnés recto hembra-hembra de 18 vías, paso 2,54 mm | Confirmar longitud y polarización pin 1 a pin 1. Añadir cabecera de cámara si viene suelta. [Ejemplo de cable IDC](https://www.digikey.com/en/products/detail/samtec-inc/IDSD-09-D-06-00/9721319) |
| 2 + 1 | Zócalos hembra 1 × 22 de 2,54 mm para U1 y arnés o adaptador para U2 | Confirmar filas de la ESP32 y presentación del HX711. Evitar forzar los pines de U2 en la retícula. |
| 1 de cada | C1 100 µF electrolítico ≥10 V y C2 100 nF cerámico | C1 polarizado, positivo a 3,3 V, footprint radial Ø5 mm y paso 2 mm. C2 paso 2,50 mm. [C1 16 V](https://mtlab.pe/producto/capacitores-condensadores-electroliticos/?attribute_capacitancia=100uF&attribute_voltaje=16V) · [C2](https://mtlab.pe/producto/capacitores-condensadores-ceramicos/?attribute_capacitancia=100nF) |
| Según unidades recibidas | Cable USB de datos compatible, adaptador DC–XT60, termorretráctil, Faston y fijaciones | Confirmar lo que ya tiene el equipo. Seleccionar el calibre y el tamaño del terminal sobre el conector real. |

Las referencias MTLAB de la lista original suman S/90 a los precios consultados. Ese subtotal cubre fuente, XL4015, SA06, imán, empalmes y jumpers. El presupuesto completo incluye cámara, montaje de placas, fusible, mecánica y envíos.

## Fabricación y montaje mecánico

- MDF de 5 mm para P01–P08, P10 y P12. MDF de 3 mm para P09 y P11. [Planos y DXF de corte](../Módulo%20Mecánico/Corte_Laser/README.md).
- Confirmar las piezas impresas, la base B01 de PETG, los topes M4, tornillería, perfiles y difusores con la geometría de diciembre. P10 es una bandeja de Ø240 mm. Para la cámara, el diseño documenta protección óptica Ø130 × 2 mm. [Planos acotados finales](../Módulo%20Mecánico/Onshape/Planos/FoodScan_Planos_acotados_final.pdf).
- Presentar celda, placas, OLED, interruptor y conector sobre sus soportes antes de cortar o mandar a imprimir. [Módulo mecánico](../Módulo%20Mecánico/README.md).
