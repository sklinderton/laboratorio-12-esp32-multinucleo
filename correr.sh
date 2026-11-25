#!/usr/bin/env bash
# Compila, sube y captura la salida serial de cada parte del laboratorio.
# Uso: ./correr.sh Parte1_Base 30 [titulo]
CLI="/c/Program Files/Arduino IDE/resources/app/lib/backend/resources/arduino-cli.exe"
sk="$1"; secs="${2:-30}"; title="${3:-$1}"
"$CLI" compile --fqbn esp32:esp32:esp32 -u -p COM3 "$sk" 2>&1 | grep -E "Hash of data|rror" | tail -1
python capture.py COM3 "$secs" "evidencia/${sk}.txt" "$title" > /dev/null && echo "OK -> evidencia/${sk}.txt"
