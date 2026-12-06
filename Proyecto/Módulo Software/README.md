# Módulo de software de FoodScan

FoodScan es una aplicación web instalable. El motor estima energía y macronutrientes con 924 entradas de las Tablas Peruanas de Composición de Alimentos del INS, 10.ª edición, 2017. El usuario puede corregir los alimentos y las porciones estimadas.

## Integración con el prototipo

La integración implementada en el firmware conecta la PWA a la ESP32-S3 en la red local. La app ordena la tara y solicita un escaneo. La S3 enciende la iluminación, comprueba que el peso se mantenga estable y solicita una foto por Wi-Fi a la ESP32-CAM. Devuelve el JPEG con el peso neto en la cabecera de la misma respuesta. Queda pendiente documentar la verificación de este flujo con el hardware y la versión web publicada.

- [Programas, conexión y calibración](Código%20fuente/README.md)
- [Vistas de la interfaz](../../Fundamentos%20de%20diseño/Entregables/Entregable%204/DOCS_GENERALES/Software/README.md)
- [Aplicación web publicada](https://foodscan-one.vercel.app)
- [Repositorio de la aplicación](https://github.com/Mao-dot/FoodScan), con acceso del equipo
- [Electrónica del prototipo](../Módulo%20Electrónico/README.md)
