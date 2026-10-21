# Script para generar la gráfica obligatoria de la Práctica 1
import matplotlib.pyplot as plt

# Frecuencias en MHz evaluadas en el microcontrolador
frecuencias = [80, 160, 240]

# Latencias obtenidas en ns/MAC (actualizar con tus datos finales de la Tabla 7)
latencia_float32 = [100.00, 50.00, 33.33]
latencia_int8 = [75.00, 37.50, 25.00]

plt.figure(figsize=(8, 5))
plt.plot(frecuencias, latencia_float32, marker='o', linewidth=2, color='royalblue', label='float32')
plt.plot(frecuencias, latencia_int8, marker='s', linewidth=2, color='crimson', label='int8')

plt.title('Costo de Operación MAC vs Frecuencia de CPU (ESP32)', fontsize=14, fontweight='bold')
plt.xlabel('Frecuencia de CPU (MHz)', fontsize=12)
plt.ylabel('Tiempo por MAC (ns/MAC)', fontsize=12)
plt.grid(True, linestyle='--', alpha=0.6)
plt.xticks(frecuencias)
plt.legend(fontsize=11)
plt.tight_layout()

# Guardar la imagen directamente en la carpeta de evidencias
plt.savefig('../evidencias/grafica_benchmark_mac.png', dpi=300)
print("Gráfica generada exitosamente en practicas/p01-plataforma/evidencias/grafica_benchmark_mac.png")