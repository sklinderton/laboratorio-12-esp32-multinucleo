"""Resume una captura serial: cuántas veces aparece cada tarea, núcleo,
prioridad, intervalo medido y avisos del watchdog.

Uso: python analizar.py evidencia/Parte2_Velocidades.txt [...]
"""
import re
import sys
from collections import defaultdict

sys.stdout.reconfigure(encoding="utf-8")

PAT = re.compile(r"^(Task\d|loop\(\))\s*\|\s*Core:(\d)(?:\s*\|\s*Prioridad:(\d+))?(?:.*?Tiempo:(\d+) ms)?")

for ruta in sys.argv[1:]:
    lineas = open(ruta, encoding="utf-8").read().splitlines()
    cuenta = defaultdict(int)
    nucleos = defaultdict(set)
    prioridades = defaultdict(set)
    tiempos = defaultdict(list)
    wdt = sum(1 for l in lineas if "task_wdt" in l or "watchdog" in l.lower())
    for l in lineas:
        m = PAT.match(l)
        if not m:
            continue
        t, core, prio, ms = m.groups()
        cuenta[t] += 1
        nucleos[t].add(core)
        if prio:
            prioridades[t].add(prio)
        if ms:
            tiempos[t].append(int(ms))

    print(f"== {ruta}")
    print(f"   {'Tarea':<8}{'Veces':>6}  {'Core':<5}{'Prio':<6}{'Intervalo medio (ms)'}")
    for t in sorted(cuenta):
        ts = tiempos[t][1:]  # la primera medición incluye el arranque
        prom = f"{sum(ts)/len(ts):.1f}" if ts else "-"
        print(f"   {t:<8}{cuenta[t]:>6}  {','.join(sorted(nucleos[t])):<5}"
              f"{','.join(sorted(prioridades[t])) or '-':<6}{prom}")
    if not cuenta:
        print("   (ninguna línea de tarea con formato 'TaskN | Core:')")
    print(f"   Avisos del watchdog: {wdt}")
    print()
