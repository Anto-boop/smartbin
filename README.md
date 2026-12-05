# SmartBin

Basurero para el hogar que detecta residuos livianos, como papeles y envoltorios, y los recoge con un brazo robótico de pinza triple. Un ESP32 coordina los sensores y los servomotores.

Nació de una observación: las aspiradoras robot de hoy solo aspiran polvo, y la idea fue ir más allá, hacia un aparato que recoja cualquier residuo liviano.

Proyecto de IoT y robótica hecho en equipo de 3 personas. Este repositorio contiene el código de control del brazo, el prototipo en imágenes y la documentación básica.

![Render conceptual de SmartBin en una sala](imagenes/smartbin-1.jpg)

> Las imágenes del hogar son renders conceptuales hechos con IA. Las vistas en gris son el prototipo 3D.

## Prototipo

| | |
| --- | --- |
| ![Prototipo 3D en SketchUp](imagenes/smartbin-2.jpg) | ![Vista frontal con pantalla y botón de encendido](imagenes/smartbin-3.jpg) |
| Prototipo 3D en SketchUp: contenedor con brazo y pinza | Vista frontal con pantalla y botón de encendido |

![Pinza triple diseñada en 3D](imagenes/smartbin-4.jpg)

## Mi parte

Este proyecto lo hicimos entre 3 personas, y cada integrante colaboró en todas las partes: diseño, simulación, código y costos.

Yo diseñé el prototipo 3D en SketchUp y colaboré en el código del brazo y en el análisis de costos (costo estimado: $40.000 por unidad en un lote de 20).

## Tecnologías

ESP32, Arduino, C++, servomotores SG90, sensores, SketchUp, Tinkercad.

## Brazo robótico (ESP32)

Sketch para probar un brazo robótico de 4 servos SG90 (base, hombro, codo y pinza) con una placa ESP32 DevKit.

### Cableado

| Servo | Señal ESP32 |
| --- | --- |
| Base | GPIO 18 |
| Hombro | GPIO 19 |
| Codo | GPIO 21 |
| Pinza | GPIO 22 |

Alimentación recomendada:

- Rojo de los servos a 5V externo.
- Café o negro de los servos a GND.
- GND de la fuente externa unido al GND del ESP32.

Evita alimentar los 4 servos desde el pin 5V del ESP32 por USB. Puede reiniciar la placa o hacer que los servos tiemblen sin moverse bien.

### Cómo subirlo con Arduino IDE

1. Instala el soporte de ESP32 desde Boards Manager: `esp32 by Espressif Systems`.
2. Instala la librería `ESP32Servo` desde Library Manager.
3. Abre `brazo/brazo.ino`.
4. Selecciona una placa tipo `ESP32 Dev Module`.
5. Selecciona el puerto COM del ESP32.
6. Sube el sketch.
7. Abre el Monitor Serial a `115200 baud`.

### Comandos del Monitor Serial

- `t` ejecuta una prueba automática de los cuatro servos.
- `z` centra todos los servos en 90 grados.
- `b 120` mueve la base a 120 grados.
- `h 80` mueve el hombro a 80 grados.
- `c 80` mueve el codo a 80 grados.
- `p 45` mueve la pinza a 45 grados.


## Equipo

Proyecto hecho entre 3 personas. Cada integrante colaboró en todas las partes: diseño, simulación, código y costos.

- [Antonia Moya](https://github.com/Anto-boop)
- [Isidora Ramos](https://github.com/USUARIO)
- [Cristopher Soriano](https://github.com/USUARIO)

Si un servo se mueve al revés, no cambies el cableado de energía. Ajusta los ángulos en el Monitor Serial o invierte los valores en el código.

## Portafolio

[anto-boop.github.io](https://anto-boop.github.io)
