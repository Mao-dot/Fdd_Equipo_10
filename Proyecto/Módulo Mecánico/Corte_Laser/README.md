# Fabricación mecánica de FoodScan

## Corte láser

| Material | Piezas | Archivo |
| --- | --- | --- |
| MDF 5 mm | P01–P08 de la caja, P10 bandeja y P12 separador | [DXF de las diez piezas](FoodScan_Corte_Laser_MDF_5mm.dxf) y [planos de la caja](../Onshape/Planos/FoodScan_Planos_acotados_final.pdf#page=7), con cotas en páginas 7–10 y perfiles vectoriales 1:1 en páginas 11–18 |
| MDF 3 mm | P09 placa de alimentación y P11 placa de OLED | [DXF de las dos placas](FoodScan_Corte_Laser_MDF_3mm.dxf) y [planos de las placas](../Onshape/Planos/FoodScan_Planos_acotados_final.pdf#page=10), con cotas en página 10 y perfiles vectoriales 1:1 en páginas 19–20 |
| MDF 5 mm | P10 bandeja y P12 separador por separado | [DXF P10/P12](FoodScan_Bandeja_P10_P12_MDF5.dxf) y [planos de pesaje](../Onshape/Planos/FoodScan_Planos_acotados_final.pdf#page=21), con cotas en página 21 y perfiles vectoriales 1:1 en páginas 22–23 |

Los DXF están en milímetros. El juego de 5 mm ocupa 1268 × 827 mm y ya incluye P10/P12. El DXF independiente permite cortar esas dos piezas en otro lote. Contiene un disco de Ø240 mm y un separador rectangular de 24 × 12 mm. Cada pieza tiene dos taladros Ø4,5 mm a 15 mm entre centros. El avellanado de la bandeja se hace después del corte.

El DXF de 5 mm y el perfil de la página 11 tienen tres taladros Ø3,4 para B01, con centros X/Y de 72/155, 190,7/82,7 y 190,7/227,3 mm. P01 lleva además cuatro taladros de las patas y escuadras. El ensamble STEP conserva cuatro taladros de la balanza anterior. Usar el DXF o el perfil del PDF para fabricar el piso.

Importar los perfiles a 100 % en milímetros y verificar una cota en el programa de corte. P09 y P11 se preparan como placas ciegas con agujeros de sujeción. Sus recortes comerciales se ajustan al conector, interruptor, portafusible y OLED que se reciban.

## Balanza en Onshape y STEP

| Onshape | Descarga | Uso |
| --- | --- | --- |
| [Base celda](https://cad.onshape.com/documents/55289bc2a5e76f82c4c61a70/w/4abe1bebaca4fec380019b07/e/77d37eac1655d01578586d30?renderMode=0&uiState=6b0a56303b3841bafb921e7c) | [STEP de B01](../Onshape/Partes/Balanza/B01_Base_celda.step) | Base de 176 × 199,2 × 13 mm para impresión en PETG. |
| [Celda de carga](https://cad.onshape.com/documents/f5474f8421adc3e3482c558e/w/0abd5400c0787bd7ce8c6232/e/b1d48bedac0dd17ab8ec1648?renderMode=0&uiState=6b0a563ac22f1141d595ca29) | [STEP de B03](../Onshape/Partes/Balanza/B03_Celda_carga_5kg.step) | Referencia de la pieza comercial de 5 kg. |
| [Balanza sobre piso](https://cad.onshape.com/documents/aefd3c79deea238cd16c421e/w/0978e87b0609342657aa591c/e/2e7ea2846ae69c72725958bc?renderMode=0&uiState=6b0a56427acfe42afc9c1b93) | [STEP del montaje en P01](../Onshape/Partes/Balanza/Balanza_sobre_piso_P01.step) | Montaje sobre el piso con el patrón de siete taladros del DXF. |
| [Balanza ensamble](https://cad.onshape.com/documents/e853089daafcaf85eaa32085/w/7aae0b65563e36b38fa380eb/e/8d0494fde23df8bd11836a7c?renderMode=0&uiState=6b0a5651fc59d25573cff888) | [STEP del ensamble de la balanza](../Onshape/Partes/Balanza/Balanza_Ensamble.step) | Orientación de la base, la celda y la tornillería. |

El detalle de la balanza está en las páginas 24–26 de los [planos finales](../Onshape/Planos/FoodScan_Planos_acotados_final.pdf#page=24). Los cuatro enlaces devolvieron los nombres de los documentos y las pestañas correspondientes en una consulta sin iniciar sesión. La API de geometría de Onshape pidió autenticación.
