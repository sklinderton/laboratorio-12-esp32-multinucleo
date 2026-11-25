"""Captura la salida serial del ESP32 (reinicia la placa para ver desde el arranque)."""
import sys, time, datetime, serial
sys.stdout.reconfigure(encoding="utf-8")

port, secs, out = sys.argv[1], float(sys.argv[2]), sys.argv[3]
title = sys.argv[4] if len(sys.argv) > 4 else ""
s = serial.Serial(port, 115200, timeout=0.2)
# Pulso de reset: EN vía RTS, sin entrar a bootloader (DTR alto)
s.dtr = False; s.rts = True; time.sleep(0.1); s.rts = False
t0 = time.time(); buf = b""
while time.time() - t0 < secs:
    buf += s.read(4096)
s.close()
text = buf.decode("utf-8", errors="replace")
lines = [l for l in text.splitlines() if l.strip()]
with open(out, "w", encoding="utf-8") as f:
    f.write(f"# {title}\n# Puerto {port} @115200 - capturado {datetime.datetime.now():%Y-%m-%d %H:%M:%S} ({secs:.0f} s)\n\n")
    f.write("\n".join(lines) + "\n")
print("\n".join(lines[-40:]))
