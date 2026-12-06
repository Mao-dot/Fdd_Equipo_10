# Diagrama de bloques del prototipo

La fuente de 12 V alimenta las tiras LED y el convertidor de 5 V que comparten la ESP32-S3 y la ESP32-CAM. La ESP32-S3 alimenta el HX711 y la OLED desde 3,3 V. La celda de carga se lee por el HX711. El MOSFET conmuta la iluminación y la OLED muestra el peso y el estado.

La ESP32-S3 solicita el JPEG a la cámara por Wi-Fi y entrega a la PWA la imagen y el peso neto del mismo escaneo. El usuario aplica la tara desde la PWA. El análisis utiliza el peso medido para distribuir la masa entre los alimentos identificados.

- [Diagrama en PDF](FoodScan_Diagrama_de_bloques.pdf)
- [Diagrama vectorial en SVG](FoodScan_Diagrama_de_bloques.svg)
- [Firmware de pesaje y captura](../../../../../Proyecto/M%C3%B3dulo%20Software/C%C3%B3digo%20fuente/)
- [Diagrama del Taller 13](../../../../Talleres/Taller_13/Tarea_S13_Diagrama_de_bloques_y_actuadores.pdf#page=2)
