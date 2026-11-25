# Laboratorio #12 – Procesamiento multinúcleo en el ESP32

**Curso:** Interacción Persona-Máquina · **Prof.:** Ing. Yeison Granados Bolaños
**Ejecución en hardware:** Jason Jesús Barrantes Sanchez · 2026-11-24

Placa ESP32-D0WD-V3 (2 núcleos) en COM3 · Arduino-ESP32 core 3.3.12 · Monitor serial a 115200 baudios.

Cada carpeta es un sketch que se abre directo en el Arduino IDE. La salida del monitor serial
de cada uno está en [`evidencia/`](evidencia/), y **los datos medidos, organizados por pregunta
de la guía**, están en [`evidencia/RESUMEN.md`](evidencia/RESUMEN.md).

| Parte | Sketch | Qué cambia |
|-------|--------|------------|
| 1 | `Parte1_Base` | Código base del profesor, sin cambios |
| 2 | `Parte2_Velocidades` | Task1 200→100 ms, Task2 600→1000 ms, Task3 100→50 ms |
| 3 | `Parte3_Paralelismo` | Task1 LED GPIO2 c/200 ms (Core 0), Task2 temperatura c/500 ms (Core 1), Task3 "Sistema funcionando..." c/1 s (Core 0) |
| 4 | `Parte4_Saturacion` | Parte 3 con Task1 = carga pesada sin delay (Core 0) |
| 5 | `Parte5_CambioNucleo` | Parte 4 con Task1 en Core 1 (orden de creación original) |
| 5b | `Parte5b_CambioNucleo_Task1Final` | Igual que 5, pero Task1 se crea **al final** (ver nota) |
| 6 | `Parte6A_Prioridades`, `Parte6B_Prioridades` | Configuración A (2/8/1) y B (10/1/1) con las tareas de la Parte 3 (con delay) |
| 6 | `Parte6A_Saturada`, `Parte6B_Saturada` | Configuración A y B con Task1 saturando el Core 1 (como en la Parte 5b) |
| Reto 1 | `Reto1_HMI_Tactil` | Core 0 lee el pin táctil D4, Core 1 enciende el LED y cuenta toques; a los 10 s se agrega una carga artificial en el Core 0 |
| Reto 2 | `Reto2_DosLEDs` | Core 0 → LED GPIO2 c/100 ms, Core 1 → LED externo GPIO4 c/700 ms; carga pesada de 4 s en el Core 0 |

## Herramientas

- `correr.sh <Sketch> <segundos>` compila, sube y captura la salida serial a `evidencia/<Sketch>.txt`.
- `capture.py` reinicia la placa y guarda la salida serial.
- `analizar.py evidencia/*.txt` cuenta cuántas veces aparece cada tarea, su núcleo, su prioridad y el intervalo medido.
