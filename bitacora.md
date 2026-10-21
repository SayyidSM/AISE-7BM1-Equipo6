# Bitácora de Trabajo - Aplicaciones de IA en Sistemas Embebidos

## Sesión 1 - Plataforma de desarrollo, toolchain y primer firmware
- **Fecha:** 2026-09-10
- **Integrantes:**
  - Johann Sayyid Sánchez Martínez
  - Angel
  - Fernanda
- **Actividades realizadas:**
  - Configuración inicial de la estructura del repositorio Git y carpetas de entrega.
  - Verificación del toolchain de compilación cruzada con el núcleo Arduino-ESP32 3.3.x.
  - Implementación y prueba de compilación de los firmwares de inspección de hardware, memoria, superlazo cooperativo y benchmark MAC.
  - Redacción del script en Python para evaluación de operaciones vectoriales en Raspberry Pi OS.
- **Incidencias y soluciones:**
  - Se verificó la necesidad de declarar arreglos de pesos con el calificador `const` para evitar saturar la memoria DRAM del microcontrolador.

  ## Sesión 2 - Entradas y salidas (GPIO), acondicionamiento, filtrado y actuadores
- **Fecha:** 2026-09-15
- **Integrantes:**
  - Johann Sayyid Sánchez Martínez: Integración de máquina de estados de antirrebote y programación del periférico LEDC para PWM en LED y servo.
  - Erick Gustavo Hernández del Ángel: Calibración estática del ADC1, cálculo del modelo afín de regresión y caracterización de zona lineal.
  - Gael Antonio Sánchez Cornejo: Implementación y caracterización temporal de filtros digitales (promedio móvil vs EMA) y cálculo de desviación estándar de ruido.
  - Daniel: Pruebas de histéresis frente a umbral simple, cableado físico con desacoplo de 470 µF y captura de trazas seriales CSV.
- **Actividades realizadas:**
  - Montaje del circuito con botón en pull-up interno, potenciómetro, LDR con divisor, LED de lámpara y servomotor SG90.
  - Implementación del superlazo no bloqueante a 100 Hz con máquinas de estados para antirrebote e histéresis.
  - Extracción y graficación de la curva de calibración del ADC y evaluación del retardo al 90% ante respuesta al escalón.
- **Incidencias y soluciones:**
  - Se colocó un capacitor electrolítico de 470 µF en paralelo con la línea de alimentación de 5 V del servomotor para eliminar los reinicios por caída transitoria de tensión (brownout) al iniciar el movimiento.