# Revisión de la entrega FoodScan · 2 de diciembre de 2026

FoodScan tiene archivos suficientes para revisar el diseño, preparar el corte y probar subsistemas. La demostración integrada de peso, foto y análisis requiere corregir CAPTURA, incorporar el firmware y probar el montaje. [Índice y descargas](../Fundamentos%20de%20diseño/Entregables/Entregable%203/README.md).

La electrónica y el software se describen según el estado de esta revisión. El [firmware incorporado posteriormente](Módulo%20Software/README.md) implementa lectura, tara y captura desde la app.

## Electrónica y compras

| Hallazgo | Verificación |
| --- | --- |
| CAPTURA abierto en v7 con PCB | U1.27 (GPIO21) queda a 0,94 unidades del extremo del cable. La red llega a J7.1 y falta en U1.27 tanto en el esquema como en los pads. La v7 anterior tenía ese enlace y la v8 lo recupera, con otro contorno de tarjeta y componentes adicionales. |
| Placas perforadas | El proyecto registra las redes de los pads y carece de pistas. Para montar las tarjetas hacen falta puentes, arneses y una prueba de continuidad punto por punto. |
| Módulos y conectores | Revisar N16R8/N8R8, orden de OLED, huella de HX711, orificios de las borneras y el cable IDC recto. La cámara 5838 usa bus paralelo DVP, con pulsos de reloj y configuración de autofoco pendientes de prueba. |
| Alimentación | Fuente 12 V → XT60 → fusible → interruptor. El bus alimenta el MOSFET y dos bucks a 5 V y 3,3 V, con masa común. El retorno de LED va por potencia. Faltan corriente de arranque medida, selección final de fusible y medición de los rieles con luz, captura y Wi-Fi. |

El BOM de Descargas y el que estaba en `main` eran idénticos. El documento mezclaba la compra modular de 12 V con piezas de la rama temporal para una placa auxiliar antigua, paneles de contrachapado de 6 mm y bandeja de acero. La [lista actual](Módulo%20Electrónico/BOM.md) incorpora las borneras, placas, cabeceras, arnés IDC y C1/C2, y distingue lo registrado como adquirido de lo pendiente. [Detalle eléctrico](Módulo%20Electrónico/Esquemático/README.md).

## Mecánica y fabricación

- Los DXF de MDF de 5 y 3 mm coinciden con el juego de perfiles vectoriales 1:1 de los planos. El DXF separado P10/P12 es una alternativa para cortar esas dos piezas porque ambas están en el juego de 5 mm. Los ZIP anteriores de MDF usan cotas, espesor y perforaciones distintos. [Archivos de fabricación](Módulo%20Mecánico/Corte_Laser/README.md).
- La carcasa mide 320 × 310 × 380 mm. El ensamble contiene 869 instancias de sólidos válidos. El STEP general conserva cuatro taladros obsoletos en P01. El DXF, el perfil 1:1 y el STEP independiente de balanza sobre piso contienen los siete taladros correctos. [Piso P01 en el PDF](Módulo%20Mecánico/Onshape/Planos/FoodScan_Planos_acotados_final.pdf#page=11).
- La lente, la abertura y la bandeja coinciden en Y = 155 mm. Y = 158 mm corresponde al centro de la placa de cámara. La revisión de interferencias encontró solapes locales en el interruptor con P09 (11,19 mm³), el OLED con P03 (0,249 mm³) y el tornillo avellanado con P10 (0,38 mm³). Presentar los módulos y ajustar sus alojamientos. El avellanado de P10 se hace después del corte. [Módulo mecánico](Módulo%20Mecánico/README.md).
- Los cuatro documentos Onshape tienen copias STEP descargables para base, celda y montajes. La consulta anónima devolvió los nombres y las pestañas. La API de geometría pidió autenticación. Los STL de la revisión anterior siguen identificados como históricos. [Balanza en Onshape y STEP](Módulo%20Mecánico/Corte_Laser/README.md#balanza-en-onshape-y-step).

## Resultados y exactitud

- La web responde y su copia local pasó 21 pruebas y la comprobación de tipos. El flujo disponible usa foto del teléfono e ingreso manual del peso. Las pruebas usan respuestas simuladas para la integración con el modelo. La lectura automática de la balanza, captura con la ESP32, envío conjunto de foto y masa y manejo de fallos siguen pendientes. [Módulo de software](Módulo%20Software/README.md).
- La construcción local compiló y generó las páginas, pero terminó con código de error por el aviso de seguridad de Next.js 16.4.0. `npm audit --omit=dev` confirmó avisos para esa versión. La actualización de Next.js corresponde al repositorio de la app y queda pendiente para una siguiente construcción. [Avisos de Next.js](https://github.com/vercel/next.js/security/advisories).
- La celda anunciada es de 5 kg. La meta del póster es de 50–1000 g con «5 g o 2 %». Hace falta definir cuándo aplica cada tolerancia y reportar el error frente a una balanza de referencia. Registrar tara, repeticiones y cargas centradas y excéntricas. Mantener como pendiente la validación con 30 porciones reales. [Póster de la entrega](../Fundamentos%20de%20diseño/Presentaciones%20de%20Proyecto/Poster_final.pdf).
- El ejemplo del póster reparte 420 g en 201,6 + 138,6 + 50,4 + 29,4 g y muestra un resultado de 597 kcal de la app. Es una demostración del cálculo con referencias de composición y un reparto estimado por alimento. Las pruebas de software verifican conservación de la masa y cálculo con la tabla. La exactitud nutricional y el reconocimiento en platos reales quedan pendientes de evaluar.
- El póster conserva la indicación de 40 conexiones coincidentes y una en corrección. La afirmación de cero interferencias debe acotarse o revisarse con los solapes detectados. Se conserva el PDF adjunto. La copia alternativa de Descargas cambia una recomendación y omite la mención explícita al firmware pendiente.

## Organización del repositorio

Se siguieron las tres secciones de la [plantilla](https://github.com/devRenzo/Curso_Equipo_0X) y el uso de versiones históricas del [equipo del ciclo anterior](https://github.com/ErickHuancas/FdD_Equipo_03). Se verificaron cinco copias redundantes del informe del Entregable 2 y de los planos de S11 por SHA-256. Sus originales canónicos siguen en Entregables o Mecánica. Los avances y guiones quedaron bajo Presentaciones y los modelos S11 siguen disponibles como evidencia de esa etapa. La coevaluación, materiales auxiliares y formularios OPI se conservaron en la carpeta de trabajo local de clase excluida de Git.

Los seis enlaces de certificados individuales del Taller 7 se actualizaron para abrir sus páginas en el PDF combinado que ya estaba en el repositorio.

El STEP general pesa 79,6 MiB. GitHub avisa para archivos mayores de 50 MiB y su interfaz web admite hasta 25 MiB por archivo. El límite de un push convencional en GitHub es de 100 MiB por archivo. [Límites de GitHub](https://docs.github.com/en/repositories/working-with-files/managing-large-files/about-large-files-on-github).
