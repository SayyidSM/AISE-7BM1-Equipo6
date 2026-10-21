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