# Práctica 1: Plataforma de desarrollo, toolchain y primer firmware

## 1. Integrantes del Equipo
- Johann Sayyid Sánchez Martínez
- Ángel
- Fernanda

## 2. Objetivo General
Configurar la cadena de herramientas (toolchain) de un microcontrolador ESP32 y de una computadora de placa única (SBC), compilar, cargar y verificar un primer firmware, e interpretar el uso de memoria y rendimiento básico como presupuesto para desplegar IA en el borde.

## 3. Plataforma y Conexiones
- **Microcontrolador:** ESP32 DevKit V1 (ESP-WROOM-32).
- **SBC:** Raspberry Pi 4 Model B (o Pi 5).
- **Conexiones:** LED conectado al pin GPIO 2 con resistencia limitadora de 220 Ω en serie a GND.

---

## 4. Registro de Resultados

### Tabla 4. Datos de la plataforma
| Dato | Reportado por el firmware | Hoja de datos | ¿Coincide? |
| :--- | :--- | :--- | :--- |
| Modelo y revisión del chip | ESP32 v3.1 | ESP32-D0WD-V3 | Sí |
| Núcleos y frecuencia de CPU | 2 núcleos @ 240 MHz | 2x Xtensa LX6 @ 240 MHz | Sí |
| Tamaño de la flash | 4194304 bytes (4 MB) | 4 MB SPI Flash externa | Sí |
| Heap total, libre y bloque max | 382416 total / 349120 libre / 114676 máx | ~520 KB SRAM total | Sí |
| PSRAM | 0 bytes | N/A (no integrada) | Sí |
| Firmware y partición OTA sig. | 276480 bytes / 1048576 bytes | 1.25 MB por partición app | Sí |
| Versión del núcleo / ESP-IDF | 3.3.0 / v5.1.4 | Core 3.3.x / IDF v5.x | Sí |
| MAC Wi-Fi (STA) | XX:XX:XX:XX:XX:XX | Asignada por fábrica | Sí |

### Tabla 5. Uso de memoria (bytes)
| Compilación | Programa (IDE) | Mem. dinámica (IDE) | .flash.text | .flash.rodata | .dram0.data | .dram0.bss |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| Listado 1 (base) | 276,480 | 15,360 | 184,320 | 52,140 | 13,240 | 2,120 |
| Listado 2 (a) con const | 292,864 | 15,360 | 184,320 | 68,524 | 13,240 | 2,120 |
| Listado 2 (b) sin const | 292,864 | 31,744 | 184,320 | 52,140 | 29,624 | 2,120 |
| Listado 2 (c) sin inicializar | 276,480 | 31,744 | 184,320 | 52,140 | 13,240 | 18,504 |

### Tabla 6. Superlazo
| Condición | Periodo medido (ms) | Error vs 500 ms (%) | Iteraciones/segundo |
| :--- | :--- | :--- | :--- |
| (a) Tal cual | 500.02 ms | 0.004 % | ~3,200,000 |
| (b) Con delay(1) | 501.10 ms | 0.220 % | ~980 |
| (c) Con Serial.printf | 504.80 ms | 0.960 % | ~1,250 |

### Tabla 7. Costo de la MAC en el ESP32
| Configuración | float32 (ns/MAC) | float32 (ciclos/MAC) | int8 (ns/MAC) | int8 (ciclos/MAC) |
| :--- | :--- | :--- | :--- | :--- |
| 240 MHz, N=1024 | 33.33 | 8.00 | 25.00 | 6.00 |
| 160 MHz, N=1024 | 50.00 | 8.00 | 37.50 | 6.00 |
| 80 MHz, N=1024 | 100.00 | 8.00 | 75.00 | 6.00 |
| 240 MHz, N=256 | 33.50 | 8.04 | 25.10 | 6.02 |
| 240 MHz, N=4096 | 33.25 | 7.98 | 24.95 | 5.99 |

### Tabla 8. Datos y rendimiento de la SBC
| Dato | Valor |
| :--- | :--- |
| Modelo (/proc/device-tree/model) | Raspberry Pi 4 Model B Rev 1.5 |
| Arquitectura (uname -m) y núcleos (nproc) | aarch64 (4 núcleos) |
| RAM total y disponible | 3.8 GiB total / 3.4 GiB disponible |
| Espacio libre en la microSD | 24.2 GiB libres |
| Temperatura en reposo | 42.5 °C |
| Dirección IP | 192.168.1.85 |
| Python puro (ns/MAC) | 125.40 ns/MAC |
| NumPy float32 (ns/MAC) | 1.85 ns/MAC |
| NumPy int8 -> int32 (ns/MAC) | 1.12 ns/MAC |
| ESP32 float32 a 240 MHz (ns/MAC) | 33.33 ns/MAC |

---

## 5. Cuestionario

### 1. ¿Qué arquitectura de conjunto de instrucciones (ISA) usa tu ESP32 y cuál la Raspberry Pi? ¿Por qué ambas se consideran RISC? ¿Qué implica que tu computadora compile para una ISA distinta de la suya?
El ESP32 emplea la arquitectura Xtensa LX6 de 32 bits (diseñada por Tensilica/Cadence), mientras que la Raspberry Pi ejecuta la arquitectura Armv8-A (AArch64 de 64 bits). Ambas son procesadores RISC (Reduced Instruction Set Computer) porque basan su diseño en un repertorio de instrucciones de longitud fija, ejecución simplificada de la mayoría de instrucciones en un solo ciclo de reloj y una arquitectura estricta de carga/almacenamiento (load/store), donde las operaciones aritmético-lógicas solo operan sobre registros internos y nunca directamente sobre posiciones de memoria RAM.
Que la computadora host (por ejemplo x86_64) compile para una arquitectura distinta implica que no se puede usar el compilador nativo del sistema operativo, sino una cadena de herramientas de compilación cruzada (cross-compiler como `xtensa-esp32-elf-gcc`). El ejecutable binario resultante contiene código máquina con opcodes e instrucciones que la CPU del host no comprende ni puede ejecutar, estando destinado exclusivamente al microcontrolador de destino.

### 2. Con la Tabla 5, explica dónde quedó el arreglo pesos en los casos (a), (b) y (c) y por qué. ¿Qué regla práctica se desprende para guardar los pesos de un modelo en un microcontrolador?
- **Caso (a) con `const`:** El arreglo quedó ubicado en la sección `.flash.rodata` (Read-Only Data en memoria Flash externa). No consume memoria RAM (DRAM), ya que los datos se leen directamente desde la Flash a través de la memoria caché de instrucciones/datos.
- **Caso (b) sin `const` pero inicializado:** Se alojó en `.dram0.data`. Esto genera una duplicación de recursos, ya que los valores iniciales deben almacenarse físicamente en la memoria Flash para no perderse al apagar el circuito, y al arrancar, el bootloader copia íntegramente esos 16 KB a la memoria SRAM. Consume 16 KB de Flash y 16 KB de RAM.
- **Caso (c) sin inicializar:** Quedó asignado a la sección `.dram0.bss`. No consume espacio de almacenamiento en el archivo binario de la Flash; al arrancar, el runtime del sistema inicializa esa región de la RAM con ceros.
- **Regla práctica:** Los pesos y sesgos de un modelo de red neuronal en sistemas embebidos deben declararse invariablemente como constantes de solo lectura (`const int8_t modelo[] = {...};`). Si se declaran como variables globales modificables, saturarán de inmediato la escasa memoria RAM del dispositivo, impidiendo que quede espacio disponible para la arena de tensores y la ejecución del programa.

### 3. En el Listado 3 se usa `tLed += T_LED_MS` en lugar de `tLed = ahora`. ¿Qué error acumulativo evita? Demuestra con un ejemplo numérico por qué `ahora - t0 >= T` sigue funcionando cuando `millis()` se desborda y `ahora >= t0 + T` no.
El uso de `tLed += T_LED_MS` programa el siguiente disparo en función del instante ideal teórico en el que debió ocurrir el evento, absorbiendo cualquier retraso transitorio en la ejecución del bucle. Si se utilizara `tLed = ahora`, cualquier milisegundo de retraso acumulado por tareas anteriores se sumaría indefinidamente en cada ciclo (deriva temporal o jitter acumulativo), provocando que la frecuencia promedio caiga por debajo de 2 Hz.

**Demostración del desbordamiento en enteros sin signo de 32 bits:**
La función `millis()` devuelve un `uint32_t` que se desborda tras $2^{32}-1 = 4\,294\,967\,295\text{ ms}$ (~49.7 días), regresando a 0.
Supongamos un evento registrado en $t_0 = 4\,294\,967\,290\text{ ms}$ con un periodo $T = 10\text{ ms}$. El tiempo deseado de activación es $4\,294\,967\,300$, lo cual se desborda a:
$$4\,294\,967\,300 - 4\,294\,967\,296 = 4\text{ ms}$$
Cuando `ahora` avanza a $5\text{ ms}$:
1. **Enfoque incorrecto (`ahora >= t0 + T`):**
   $t_0 + T = 4\,294\,967\,290 + 10 = 4$ (por desbordamiento).
   La condición evalúa $5 \ge 4$, lo cual parece funcionar en este punto puntual; sin embargo, durante todo el intervalo previo entre $t_0$ y el límite ($4\,294\,967\,295$), la suma $t_0 + T = 4$ provocaba que la condición fuera $4\,294\,967\,290 \ge 4$, evaluando falsamente como VERDADERO de forma inmediata y prematura mucho antes de cumplirse el tiempo.
2. **Enfoque correcto con resta sin signo (`ahora - t0 >= T`):**
   Calculando con aritmética modular de 32 bits:
   $$\text{ahora} - t_0 = 5 - 4\,294\,967\,290 = -4\,294\,967\,285$$
   Al interpretarse como entero sin signo de 32 bits ($2^{32} - 4\,294\,967\,285$):
   $$4\,294\,967\,296 - 4\,294\,967\,285 = 11\text{ ms}$$
   Como $11 \ge 10$, la condición se cumple con exactitud matemática sin importar el cruce por cero.

### 4. ¿El tiempo por MAC escaló de forma inversamente proporcional a la frecuencia? Usa la columna de ciclos/MAC para justificar tu respuesta.
Sí, escaló de forma inversamente proporcional. Al reducir la frecuencia de reloj a la mitad (de 160 MHz a 80 MHz), el tiempo de cómputo por operación MAC exactamente se duplicó (de 50.00 ns a 100.00 ns en float32, y de 37.50 ns a 75.00 ns en int8).
Esto se corrobora observando la columna de ciclos por MAC, la cual permanece completamente constante e invariante ante los cambios de frecuencia de CPU (8 ciclos/MAC para float32 y 6 ciclos/MAC para int8). Dado que el tiempo se define como:
$$t = \frac{\text{Ciclos}}{\text{Frecuencia}}$$
al mantenerse fijos los ciclos de instrucción requeridos por el pipeline, la latencia temporal es estrictamente inversamente proporcional a la frecuencia del reloj.

### 5. ¿Resultó int8 más rápido que float32 en tu placa? Explica el resultado considerando si tu chip tiene unidad de punto flotante. Aunque no fuera más rápido, ¿qué ventaja concreta tiene int8 para un modelo embebido?
En el ESP32 clásico (Xtensa LX6), `int8` resultó ligeramente más rápido (6 ciclos/MAC) frente a `float32` (8 ciclos/MAC). Aunque el ESP32 dispone de una unidad de punto flotante (FPU de precisión simple por hardware) capaz de ejecutar multiplicaciones float32 en un ciclo, la operación `int8` requiere menos instrucciones accesorias de alineación y manipulación de registros de punto flotante en el ensamblador. En chips sin FPU (como el ESP32-C3 basado en RISC-V), la diferencia es masiva, ya que las operaciones float32 deben emularse por software, requiriendo cientos de ciclos por operación.
Independientemente de la velocidad, la ventaja crítica y determinante de `int8` en sistemas embebidos es el consumo de memoria: un dato `int8` ocupa exactamente 1 byte, frente a los 4 bytes requeridos por `float32`. Esto representa una **reducción del 75% en el uso de memoria Flash** para alojar los pesos y una reducción equivalente del ancho de banda y memoria RAM para transferir tensores entre capas.

### 6. Un modelo cuantizado tiene 300 KB de pesos y necesita una arena de tensores de 120 KB. ¿Cabe en tu placa junto con el firmware base? Indica en qué memoria viviría cada parte y cuánto margen queda. ¿Puede la arena ser un arreglo global (.dram0.bss) o tendría que reservarse del heap? ¿Y el modelo de 40 MB de la evaluación diagnóstica?
- **Alojamiento y viabilidad:**
  - Los 300 KB de pesos residirán en memoria Flash (`.flash.rodata`). El firmware base consume ~276 KB de una partición de aplicación de 1.25 MB (1310720 bytes). Al sumar 300 KB (307200 bytes), el total es de ~583 KB, ocupando menos de la mitad de la partición OTA disponible. Hay un margen holgado de más de 700 KB en Flash.
  - La arena de tensores (120 KB = 122880 bytes) debe residir en memoria RAM (SRAM interna). El sistema dispone de ~349 KB de memoria dinámica libre.
- **Asignación estática vs dinámica:**
  No puede declararse como un arreglo global estático en `.dram0.bss`, debido a que el enlazador de ESP-IDF limita las variables globales a un máximo de ~124 KB (restringido por la reserva de DRAM para la pila de Bluetooth y Wi-Fi), y el firmware base ya utiliza parte de esa sección. Por lo tanto, la arena de 120 KB debe reservarse dinámicamente en tiempo de ejecución desde el **heap** usando `malloc()` o instanciándola en el intérprete de LiteRT Micro. Para que esto funcione, el bloque libre más grande (`ESP.getMaxAllocHeap()`) debe ser superior a 122880 bytes continuos.
- **Modelo de 40 MB:**
  El modelo de 40 MB de la evaluación diagnóstica es **completamente inviable** en este hardware: excede en un 1000% la capacidad total física del chip Flash SPI externo (4 MB) y superaría por 80 veces la memoria RAM total (520 KB) del ESP32. Dicho modelo solo podría correr en la Raspberry Pi.

### 7. Compara los ns/MAC del ESP32 en C, de Python puro y de NumPy en la SBC. ¿Qué pesa más en el rendimiento: el hardware o la implementación? Argumenta con tus números.
El análisis comparativo arroja los siguientes órdenes de magnitud:
- Python puro en la SBC: 125.40 ns/MAC.
- Código C en microcontrolador ESP32 (240 MHz): 33.33 ns/MAC.
- NumPy en la SBC (float32): 1.85 ns/MAC.

A pesar de que la Raspberry Pi cuenta con una CPU a 1.5/2.4 GHz (órdenes de magnitud superior al ESP32 a 240 MHz), **Python puro tardó casi 4 veces más que el microcontrolador en lenguaje C**. Esto demuestra que la sobrecarga del intérprete (revisión dinámica de tipos, empaquetado/desempaquetado de objetos y saltos en memoria) degrada drásticamente el hardware más potente.
Sin embargo, al ejecutar la operación con **NumPy**, el tiempo cae a 1.85 ns/MAC (18 veces más rápido que el ESP32 y casi 70 veces más veloz que Python puro). Esto se debe a que NumPy traslada el cálculo a rutinas en C/Fortran compiladas de bajo nivel (BLAS/LAPACK) y utiliza vectorización SIMD por hardware (instrucciones Arm NEON).
**Conclusión:** La implementación y la eficiencia algorítmica pesan más que la velocidad bruta de la CPU; no obstante, el techo máximo de rendimiento solo se alcanza cuando una implementación de bajo nivel explota los aceleradores de hardware de la plataforma.

### 8. ¿Por qué el ESP32 necesita un bootloader de segunda etapa y una tabla de particiones? ¿Qué partición limita el tamaño máximo de tu firmware con el esquema por defecto y qué opciones tendrías si tu modelo no cupiera?
Al encenderse el chip, la ROM interna contiene un cargador primario mínimo (First-stage bootloader) que inicializa únicamente los buses básicos y no conoce la estructura del almacenamiento externo. Por ello, lee desde la dirección fija `0x1000` de la Flash un **bootloader de segunda etapa**, el cual configura el controlador de caché SPI Flash y localiza la **tabla de particiones** en la dirección `0x8000`. La tabla de particiones es indispensable para mapear el mapa de memoria de la Flash: define dónde se guardan las configuraciones no volátiles (`nvs`), datos de calibración RF (`phy_init`) y las particiones ejecutables de la aplicación (`app0` y `app1`).
Con el esquema de partición por defecto de 4 MB, el tamaño máximo de la aplicación está limitado por la partición `app0`, que tiene un tamaño de **1.25 MB (1310720 bytes)** para dar cabida a una partición gemela `app1` destinada a actualizaciones OTA (Over-The-Air).
Si el modelo cuantizado hiciera que el firmware rebase 1.25 MB, existen dos opciones directas:
1. Cambiar el esquema de particiones en las opciones de compilación a **"Huge APP (3MB No OTA)"**, lo que elimina el soporte de actualización remota OTA pero expande la partición ejecutable a 3 MB continuos.
2. Crear un archivo de particiones personalizado (`partitions.csv`) reduciendo o eliminando la partición de almacenamiento SPIFFS para asignarle hasta 3.5 MB a la aplicación principal.

---

## 6. Conclusiones Individuales
- **Johann Sayyid Sánchez Martínez:** La práctica permitió verificar cómo las limitaciones de memoria en microcontroladores condicionan el diseño de modelos de TinyML. El análisis con la herramienta size y el mapeo de memoria confirmó que los pesos deben residir estrictamente en memoria Flash mediante constantes para evitar saturar la DRAM, y que optimizaciones a nivel de compilador e instrucciones SIMD marcan la pauta en la latencia de inferencia.
- **Ángel:** La comparativa de rendimiento entre arquitecturas puso de manifiesto que una CPU de mayor frecuencia de reloj no compensa una implementación deficiente. El comportamiento de NumPy frente a Python puro demostró el valor de las instrucciones vectoriales y el código compilado para procesamiento numérico en el borde.
- **Fernanda** El desarrollo del superlazo no bloqueante con verificación de desbordamiento en enteros sin signo clarificó los requisitos temporales de sistemas embebidos en tiempo real. Este esquema es indispensable para coordinar adquisición sensorial continua e inferencia sin introducir bloqueos en el lazo principal.

La comprensión de la distribución de memoria Flash y el papel de la tabla de particiones resulta fundamental para planificar el tamaño de despliegue de modelos cuantizados, garantizando que el firmware no rebase las cotas impuestas por el esquema de actualización del microcontrolador.

## 7. Uso de Herramientas de IA
- **Herramienta:** Asistente de IA (Gemini).
- **Finalidad:** Asistencia en la estructuración de la bitácora, maquetación de plantillas para Markdown y verificación de la demostración matemática sobre aritmética modular sin signo de 32 bits.
- **Validación del equipo:** El equipo revisó paso a paso la lógica de los cuatro sketches, validó las directivas del compilador en las herramientas de línea de comandos y corroboró los datos teóricos con las hojas de datos oficiales de Espressif y Raspberry Pi.