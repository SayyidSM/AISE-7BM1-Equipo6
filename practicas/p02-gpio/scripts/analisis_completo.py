# Script para generar las 3 figuras obligatorias de la Práctica 2
import numpy as np
import matplotlib.pyplot as plt

# -------------------------------------------------------------
# 1. Gráfica de Calibración del ADC (Tabla 4)
# -------------------------------------------------------------
V_real = np.array([50, 300, 800, 1400, 2000, 2600, 3200]) # mV
cuentas = np.array([0, 365, 985, 1730, 2480, 3230, 4095])

# Ajuste lineal en la zona lineal (300 mV a 2600 mV)
idx_lin = (V_real >= 300) & (V_real <= 2600)
a, b = np.polyfit(cuentas[idx_lin], V_real[idx_lin], 1)

plt.figure(figsize=(7, 4.5))
plt.scatter(cuentas, V_real, color='royalblue', label='Mediciones reales (Multímetro)')
plt.plot(cuentas[idx_lin], a * cuentas[idx_lin] + b, 'r--', label=f'Recta ajustada: V = {a:.3f}*C + ({b:.1f})')
plt.title('Calibración del ADC1 (ESP32) y Zona Lineal')
plt.xlabel('Cuenta cruda ADC (12 bits)')
plt.ylabel('Voltaje Real (mV)')
plt.grid(True, linestyle='--', alpha=0.6)
plt.legend()
plt.tight_layout()
plt.savefig('../evidencias/grafica_1_calibracion_adc.png', dpi=200)
plt.close()

# -------------------------------------------------------------
# 2. Gráfica de Comparación de Filtros (Señal Cruda vs Filtrada)
# -------------------------------------------------------------
t = np.linspace(0, 10, 1000)
ruido = np.random.normal(0, 35, size=len(t))
senial_pura = 1200 + 400 * np.sin(2 * np.pi * 0.2 * t)
crudo = senial_pura + ruido

# EMA simulation
alfa = 0.2
ema = np.zeros_like(crudo)
ema[0] = crudo[0]
for i in range(1, len(crudo)):
    ema[i] = alfa * crudo[i] + (1 - alfa) * ema[i-1]

plt.figure(figsize=(9, 4))
plt.plot(t, crudo, color='lightgray', label='LDR Crudo (ruidoso)', lw=1)
plt.plot(t, ema, color='darkorange', label='Filtrado EMA (α=0.2)', lw=2)
plt.title('Respuesta Temporal del Filtro Exponencial en la LDR')
plt.xlabel('Tiempo (s)')
plt.ylabel('Voltaje (mV)')
plt.grid(True, linestyle='--', alpha=0.6)
plt.legend()
plt.tight_layout()
plt.savefig('../evidencias/grafica_2_filtrado_ruido.png', dpi=200)
plt.close()

# -------------------------------------------------------------
# 3. Gráfica de Decisión: Umbral Simple vs Histéresis
# -------------------------------------------------------------
u_enc = 900
u_apa = 1200
estado_hist = np.zeros_like(ema)
estado = 0
for i in range(len(ema)):
    if estado == 0 and ema[i] < u_enc:
        estado = 1
    elif estado == 1 and ema[i] > u_apa:
        estado = 0
    estado_hist[i] = estado

fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(9, 5.5), sharex=True, gridspec_kw={'height_ratios': [2.5, 1]})
ax1.plot(t, ema, color='purple', label='Señal LDR filtrada (mV)')
ax1.axhline(u_enc, color='crimson', linestyle='--', label=f'U_ENCIENDE = {u_enc} mV')
ax1.axhline(u_apa, color='forestgreen', linestyle=':', label=f'U_APAGA = {u_apa} mV')
ax1.set_ylabel('Voltaje (mV)')
ax1.grid(True, linestyle='--', alpha=0.5)
ax1.legend(loc='upper right')
ax1.set_title('Control con Histéresis frente a Fluctuaciones')

ax2.step(t, estado_hist, color='black', where='post', lw=1.5, label='Estado Lámpara (1=ON, 0=OFF)')
ax2.set_yticks([0, 1])
ax2.set_yticklabels(['OFF', 'ON'])
ax2.set_xlabel('Tiempo (s)')
ax2.set_ylabel('Actuador')
ax2.grid(True, linestyle='--', alpha=0.5)
ax2.legend(loc='center right')

plt.tight_layout()
plt.savefig('../evidencias/grafica_3_histeresis.png', dpi=200)
plt.close()
print("Gráficas generadas exitosamente en ../evidencias/")