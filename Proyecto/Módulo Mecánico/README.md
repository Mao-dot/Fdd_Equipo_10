# Diseño mecánico final de FoodScan

| Archivo | Contenido |
| --- | --- |
| [Ensamble final en STEP](Onshape/Ensamble/FoodScan_Ensamble_final.step) | Modelo 3D de conjunto en milímetros para abrir en Onshape u otro CAD. |
| [Vistas del ensamble](Onshape/Planos/FoodScan_Planos_acotados_final.pdf#page=1) | Vistas frontal, lateral izquierda, superior e isométrica en la lámina de ensamble general. |
| [Planos acotados finales](Onshape/Planos/FoodScan_Planos_acotados_final.pdf) | 26 páginas de ensamble, despiece, perfiles de corte y montaje de la balanza. |
| [Archivos de fabricación y enlaces de Onshape](Corte_Laser/README.md) | Perfiles para MDF, DXF de la bandeja y el separador, y modelos de montaje de la balanza. |

El cuerpo de la caja mide 320 × 310 × 380 mm según el plano de ensamble. Las patas añaden 8 mm de altura. Los paneles P01–P08 se especifican en MDF de 5 mm, la bandeja P10 y su separador P12 también en MDF de 5 mm, y las placas reemplazables P09 y P11 en MDF de 3 mm.

La balanza usa una celda de 5 kg comprada, una base B01 de PETG impreso y una bandeja P10 de Ø240 mm. Presentar la celda y la tornillería recibidas antes de cortar la bandeja o imprimir su base. En los planos, la celda mide 80 × 12,7 × 12,7 mm y tiene un paso de 15 mm en cada par de agujeros, con M5 en el extremo fijo y M4 en el extremo libre.

## Comprobaciones del ensamble

- Open CASCADE importó 869 instancias de sólidos válidos. La carcasa en el STEP mide 320 × 310 × 380 mm y la envolvente completa con herrajes mide 326 × 352,53 × 391 mm.
- El piso P01 del STEP conserva cuatro taladros de la balanza anterior. Para corte, usar el DXF o el perfil de la página 11, con tres taladros para B01 y cuatro para las patas y escuadras.
- El eje de la lente, la apertura Ø116 y la bandeja coinciden en X 160 e Y 155 en el STEP. La cota Y 158 de la hoja 2 se alinea con el centro de la placa de la cámara.
- La base B01 y el piso, y la celda y el separador, resultaron sin intersección de volumen en CAD. La revisión focalizada sí encontró solapes en el recorte del interruptor, el ajuste del OLED con el frente y el avellanado de la bandeja. Comprobar las dos interfaces con los componentes recibidos y avellanar P10 según la página 21.

## Archivos de apoyo

- [Fuente paramétrica de Onshape utilizada en el Taller 11](Onshape/Fuente_parametrica/README.md).
- [Documentación, vistas y STL del Taller 11](Referencias_Taller_11/README.md).
- [Bocetos del Entregable 3](../../Fundamentos%20de%20diseño/Entregables/Entregable%203/Bocetos/README.md).
- [Certificaciones de Onshape](Certificados/README.md).
