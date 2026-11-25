# Lab 12 – Datos medidos en el ESP32 (para responder la guía)

Todos los números salen de las capturas del monitor serial de esta carpeta (ESP32-D0WD-V3, core 3.3.12).
"Veces" = cuántas líneas imprimió esa tarea durante la captura.

---

## Parte 1 – Observando los núcleos · `Parte1_Base.txt` (30 s)

| Tarea | Veces | Núcleo | Prioridad | Intervalo medido |
|-------|------:|:------:|:---------:|-----------------:|
| Task1 | 151 | 0 | 10 | 200 ms |
| Task2 | 50 | 1 | 9 | 600 ms |
| Task3 | 291 | 0 | 8 | 100 ms |
| loop() | 59 | 1 | 1 | 500 ms |

- Se ven **3 tareas creadas + el loop()** imprimiendo.
- `loop()` reporta **Core 1, prioridad 1**.
- La prioridad más alta es la de **Task1 (10)**.

## Parte 2 – Modificando velocidades · `Parte2_Velocidades.txt` (30 s)

| Tarea | Veces | Núcleo | Prioridad | Intervalo medido |
|-------|------:|:------:|:---------:|-----------------:|
| Task1 | 300 | 0 | 10 | 100 ms |
| Task2 | 30 | 1 | 9 | 1000 ms |
| Task3 | **581** | 0 | 8 | 50 ms |
| loop() | 58 | 1 | 1 | 500 ms |

- La que **más aparece es Task3 (581)**, aunque tiene la **menor** prioridad de las tres tareas.
- Las prioridades que imprime cada tarea **no cambiaron** al cambiar los delays (10, 9, 8). La cantidad de apariciones depende del `delay()`, es decir, de la frecuencia.

## Parte 3 – Visualizando el paralelismo · `Parte3_Paralelismo.txt` (20 s)

| Tarea | Núcleo | Veces en 20 s |
|-------|:------:|--------------:|
| Task1 – LED GPIO2 c/200 ms | 0 | 100 cambios de LED (ON/OFF) |
| Task2 – Temperatura c/500 ms | 1 | 39 lecturas (40.0 – 41.1 °C) |
| Task3 – "Sistema funcionando..." c/1 s | 0 | 19 |
| loop() | 1 | 38 |

- Las líneas de LED, temperatura y estado se **intercalan**: el LED sigue parpadeando mientras se lee el sensor.

## Parte 4 – Saturando un núcleo · `Parte4_Saturacion.txt` (20 s)

Task1 (Core 0, prioridad 10) con `for(long i=0;i<50000000;i++) x++;` dentro de `while(true)` sin delay.

| Tarea | Núcleo | Veces |
|-------|:------:|------:|
| Task1 | 0 | solo imprime "Iniciando carga pesada" al arrancar |
| Task2 – temperatura | 1 | **37 lecturas, sigue normal** |
| Task3 – "Sistema funcionando..." | 0 | **0, nunca se ejecutó** |
| loop() | 1 | 33, sigue normal |

- El LED dejó de parpadear porque Task1 ya no lo controla.
- **Watchdog:** ~5 s después, el sistema imprime
  `task_wdt: Task watchdog got triggered ... - IDLE0 (CPU 0) ... CPU 0: Task1 ... Aborting.` y el **ESP32 se reinicia**.
  Pasó 3 veces en 20 s, porque la tarea IDLE del Core 0 nunca llega a ejecutarse.
- El **núcleo ocupado es el Core 0**. Task2 y loop() están en el Core 1, que quedó libre.

## Parte 5 – Cambiando de núcleo

**a) Tal como pide la guía (Task1 se crea primero, ahora en Core 1)** · `Parte5_CambioNucleo.txt`

- Solo aparece `Task1 | Core:1 | Prioridad:10 | Iniciando carga pesada` y **nada más: ni Task2, ni Task3, ni loop()**.
- Motivo: `setup()` corre dentro de la tarea del loop (Core 1, prioridad 1). Al crear Task1 en el Core 1 con prioridad 10, Task1 le quita el núcleo a `setup()` de inmediato, así que **Task2 y Task3 nunca llegan a crearse**.

**b) Variante: Task1 se crea al final** · `Parte5b_CambioNucleo_Task1Final.txt`

| Tarea | Núcleo | Veces |
|-------|:------:|------:|
| Task2 – temperatura | 1 | 2 (solo antes de que arranque Task1), **luego deja de responder** |
| Task3 – "Sistema funcionando..." | 0 | **20, sigue normal** |
| loop() | 1 | **0** |

- Es lo **opuesto a la Parte 4**: ahora el saturado es el Core 1 y deja de responder Task2 (y loop()), mientras Task3 sigue.
- **Sin avisos del watchdog** ni reinicios: en Arduino-ESP32 el watchdog solo vigila la tarea IDLE del Core 0.

## Parte 6 – Cambiando prioridades

**Con las tareas de la Parte 3 (todas usan delay)** · `Parte6A_Prioridades.txt`, `Parte6B_Prioridades.txt` (20 s)

| Config. | Prioridades T1/T2/T3 | Task1 (LED) | Task2 (temp.) | Task3 | loop() |
|---------|----------------------|------------:|--------------:|------:|-------:|
| A | 2 / 8 / 1 | 100 | 39 | 19 | 38 |
| B | 10 / 1 / 1 | 100 | 39 | 19 | 38 |

- **Idénticas:** si todas las tareas liberan el procesador con delay, la prioridad casi no cambia nada. Todas alcanzan a ejecutarse siempre.

**Con Task1 saturando el Core 1 (como en la Parte 5b)** · `Parte6A_Saturada.txt`, `Parte6B_Saturada.txt` (20 s)

| Config. | Prioridades T1/T2/T3 | Task2 (Core 1) | loop() (Core 1, prio 1) | Task3 (Core 0) |
|---------|----------------------|---------------:|------------------------:|---------------:|
| A | 2 / **8** / 1 | **40, funciona** (8 > 2) | 0 | 20 |
| B | **10** / 1 / 1 | **2, deja de responder** (1 < 10) | 0 | 20 |

- En A, Task2 tiene más prioridad que la carga, así que se la quita cada vez que despierta. En B, Task1 domina el Core 1 y Task2 se queda sin CPU.
- `loop()` (prioridad 1) nunca corre en ninguna de las dos, porque siempre hay una tarea de mayor prioridad que no suelta el Core 1.
- Task3 está en el otro núcleo y no le afecta nada de esto.

---

## Mini reto 1 – HMI táctil · `Reto1_HMI_Tactil.txt` (40 s)

- **Core 0:** lee el pin táctil D4 cada 20 ms. **Core 1:** enciende el LED mientras se toca e imprime el contador.
- Calibración al arrancar: reposo ≈ 1653; se cuenta un toque cuando la lectura baja de 1157 (al tocar dio entre 562 y 1152).
- A los 10 s arranca en el **Core 0** una carga artificial (prioridad 1, menor que la del sensor, que tiene 3).
- Resultado: **131 toques contados**. El contador siguió subiendo igual antes y después de la carga (16 toques antes y 115 durante la carga), mientras la carga llegaba a más de 450 millones de iteraciones. Ningún aviso del watchdog.
- Nota: en un primer intento, la carga nunca cedía el núcleo y el watchdog reinició el ESP32 a los ~20 s. Por eso la carga cede 1 ms cada 200 ms de cálculo (sigue usando más del 99 % del Core 0).

## Mini reto 2 – Un LED por núcleo · `Reto2_DosLEDs.txt` (25 s)

- **Core 0:** LED integrado GPIO2 c/100 ms. **Core 1:** LED externo GPIO4 c/700 ms (LED + resistencia a GND).
- A los 10 s se inicia una carga pesada sin delay en el **Core 0** (prioridad 5 > 2), que dura 4 s.

| Fase | LED GPIO2 (Core 0) | LED GPIO4 (Core 1) |
|------|-------------------:|-------------------:|
| Antes de la carga (10 s) | 100 cambios | 15 cambios |
| **Durante la carga (4 s)** | **0, congelado** | 5, sigue normal |
| Después de la carga | 106 cambios | 16 cambios |

- La carga se limita a 4 s porque el watchdog del Core 0 reinicia el ESP32 si la tarea IDLE0 no corre en 5 s. Con 8 s, la placa se reinició.
