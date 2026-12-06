# Taller 11 - FoodScan: esquema eléctrico y modelo 3D

> Documento histórico. Para la entrega actual consultar [Entregable 3](../../Entregables/Entregable%203/README.md). Los enlaces a electrónica anterior se conservan en el historial de Git.

**Equipo 10 · Fundamentos de Diseño · Actualizado el 12 de noviembre de 2026**

## Entregables

| Trabajo | Documento / enlace |
|---|---|
| Modelo 3D del Taller 11 | [FoodScan v3 en STEP](https://github.com/Mao-dot/Fdd_Equipo_10/blob/6be7181d4bb6b089c4cce72aa1c13ebb228846ff/Proyecto/M%C3%B3duloMec%C3%A1nico/CAD/FoodScan_Conjunto_Completo_v3.step) |
| Cómo abrir el modelo | [Onshape, FeatureScript y parámetros](https://github.com/Mao-dot/Fdd_Equipo_10/blob/6be7181d4bb6b089c4cce72aa1c13ebb228846ff/Proyecto/M%C3%B3duloMec%C3%A1nico/README_v3.md) |
| Esquema eléctrico en PDF | [FoodScan v4 con tiras COB](https://github.com/Mao-dot/Fdd_Equipo_10/blob/58de49927de7cf15c683ff6cd5e82904dfc200d5/output/pdf/FoodScan_Conexiones_v4_COB.pdf) |
| Electrónica editable | [Esquema v4 en EasyEDA Standard](https://github.com/Mao-dot/Fdd_Equipo_10/blob/58de49927de7cf15c683ff6cd5e82904dfc200d5/Proyecto/M%C3%B3duloElectr%C3%B3nico/EasyEDA/FoodScan_Esquematico_EasyEDA_Standard_v4_COB.json) y [guía de conexiones](https://github.com/Mao-dot/Fdd_Equipo_10/blob/58de49927de7cf15c683ff6cd5e82904dfc200d5/Proyecto/M%C3%B3duloElectr%C3%B3nico/README_v4.md) |
| Informe técnico corregido | [Entregable 2: corrección electrónica del 04/11/2026](../../Entregables/Entregable%202/Informe_Entregable_2_Equipo10_Corregido_v2.pdf) |

## Prototipo

FoodScan integra una ESP32-S3 N16R8, cámara OV5640 (C) independiente, celda de
carga de 5 kg, HX711, iluminación blanca con control MOSFET y detector de puerta.
El modelo de esa entrega define carcasa, puerta, bandeja y ubicación de los módulos.
Sus valores predeterminados son **310 × 300 × 380 mm** (ancho, fondo sin puerta
y alto sin patas), MDF de **3,5 mm** y plato de referencia de **Ø220 mm**.

Onshape regeneró las 92 piezas con los parámetros predeterminados. Los planos
y las figuras del informe del 04/11 corresponden a los bocetos anteriores.

## Archivo histórico: entrega v1 del 28 de octubre de 2026

Los siguientes archivos, imágenes, cotas y comprobaciones corresponden
exclusivamente al modelo anterior.

| Archivo anterior | Enlace |
|---|---|
| Esquemático v1 | [Esquema eléctrico de la primera entrega](FoodScan_Esquematico_v1.pdf) |
| Planos acotados v1 | [Conjunto, paneles y detalles de montaje](https://github.com/Mao-dot/Fdd_Equipo_10/blob/6be7181d4bb6b089c4cce72aa1c13ebb228846ff/Proyecto/M%C3%B3duloMec%C3%A1nico/Planos/FoodScan_Planos_acotados_v1.pdf) |
| STEP, STL y vistas v1 | [Documentación mecánica anterior](../../../Proyecto/M%C3%B3dulo%20Mec%C3%A1nico/Referencias_Taller_11/README.md) |
| Paquete descargable v1 | [Modelo y planos S11 anteriores](FoodScan_S11_Modelo_y_Planos.zip) · [Notas del paquete](LEEME_S11.md) |

![Distribución interior del prototipo](../../../Proyecto/M%C3%B3dulo%20Mec%C3%A1nico/Referencias_Taller_11/Vistas/FoodScan_Interior.png)

El cuerpo propuesto mide **320 × 320 × 350 mm**, con plataforma de
**220 × 220 mm** y cámara superior orientada al plato. Los planos incluyen
las dimensiones del conjunto, el despiece de paneles y los detalles de pesaje.

### Alcance y comprobaciones de v1

- Esquema de interconexión de 34 componentes y 25 redes, con verificación local.
- Modelo CAD de 79 sólidos válidos, sin solapes volumétricos en la posición cerrada;
  los archivos STEP se volvieron a leer después de exportarlos.
- Planos vectoriales de tres hojas A3, revisados visualmente.
- Componentes comerciales y soportes de referencia: medidas y taladros pendientes
  de ajuste con las piezas reales. La maqueta no demuestra desempeño físico.
- La copia nativa de EasyEDA Pro conserva referencias provisionales; su estado se
  explica en las [notas de importación a Pro](https://github.com/Mao-dot/Fdd_Equipo_10/blob/58de49927de7cf15c683ff6cd5e82904dfc200d5/Proyecto/M%C3%B3duloElectr%C3%B3nico/EasyEDA/LEEME_Pro.md).

[Especificación técnica y conexiones](../../../Proyecto/Especificacion_S11.md).
