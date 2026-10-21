# Práctica 2 - Guarda N segundos del CSV del puerto serie y grafica crudo vs filtrado
# Uso: python p02_registro_serie.py <puerto> <segundos> <nombre>
import os
import sys
import time
import matplotlib.pyplot as plt
import serial

PUERTO = sys.argv[1]
SEGUNDOS = int(sys.argv[2]) if len(sys.argv) > 2 else 60
NOMBRE = sys.argv[3] if len(sys.argv) > 3 else "registro"

os.makedirs("../datos", exist_ok=True)
os.makedirs("../evidencias", exist_ok=True)

filas = []
with serial.Serial(PUERTO, 115200, timeout=1) as puerto, \
     open(f"../datos/{NOMBRE}.csv", "w") as f:
    puerto.reset_input_buffer()
    fin = time.time() + SEGUNDOS
    while time.time() < fin:
        linea = puerto.readline().decode(errors="ignore").strip()
        if not linea or not linea[0].isdigit():
            continue
        try:
            valores = [float(v) for v in linea.split(",")]
        except ValueError:
            continue
        f.write(linea + "\n")
        filas.append(valores)

if filas:
    t = [(r[0] - filas[0][0]) / 1000 for r in filas]
    plt.figure(figsize=(9, 4.5))
    plt.plot(t, [r[1] for r in filas], lw=0.6, label="crudo (mV)", color="gray", alpha=0.7)
    plt.plot(t, [r[2] for r in filas], lw=1.5, label="filtrado (mV)", color="crimson")
    plt.xlabel("tiempo (s)")
    plt.ylabel("mV")
    plt.grid(alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(f"../evidencias/{NOMBRE}.png", dpi=150)
    print(f"{len(filas)} muestras guardadas en ../datos/{NOMBRE}.csv")