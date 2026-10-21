# Práctica 2: Entradas y Salidas (GPIO) mediante Sensores y Actuadores

## 1. Integrantes del Equipo
- Johann Sayyid Sánchez Martínez
- Angel
- Fernanda

## 2. Objetivo General
Construir con el microcontrolador ESP32 un nodo sensor-actuador estructurado en la cadena captura → decisión → acción que lea entradas digitales y analógicas, acondicione la señal (antirrebote, calibración y filtrado) y controle actuadores mediante GPIO y PWM con lógica de decisión con histéresis, caracterizando cuantitativamente cada etapa.

## 3. Conexiones del Nodo
- **Pulsador:** Pin GPIO 4 con resistencia interna `INPUT_PULLUP` hacia GND.
- **Potenciómetro (10 kΩ):** Extremos a 3.3 V y GND; cursor conectado a GPIO 34 (ADC1).
- **LDR (Divisor de tensión):** 3.3 V a LDR; nodo común a GPIO 35 (ADC1) y resistencia de 10 kΩ a GND.
- **Lámpara (LED):** GPIO 23 con resistencia limitadora de 220 Ω en serie a GND.
- **LED Modo:** GPIO 19 con resistencia de 220 Ω en serie a GND (Encendido = AUTO).
- **Servomotor SG90:** Pin de señal a GPIO 18 (PWM 50 Hz); terminal de potencia a 5 V (VIN) con capacitor de 470 µF a GND común.

---

## 4. Registro de Resultados

### Tabla 3. Rebote del botón (10 pulsaciones por condición)
| Condición | Pulsaciones reales | Cuentas registradas | Pulsaciones rápidas perdidas | Duración del rebote (opcional) |
| :--- | :--- | :--- | :--- | :--- |
| Sin antirrebote | 10 | 28 | 0 | ~12.4 ms |
| $T\_REBOTE = 5\text{ ms}$ | 10 | 13 | 0 | Rebote residual presente |
| $T\_REBOTE = 30\text{ ms}$ | 10 | 10 | 0 | Completamente filtrado |
| $T\_REBOTE = 100\text{ ms}$ | 10 | 10 | 3 | Filtrado, pero con pérdida |

### Tabla 4. Caracterización del ADC en el pin del potenciómetro
| V real (mV) | Cuenta promedio | V ideal (mV) | analogReadMilliVolts() (mV) | V con tu recta (mV) | Error ideal (mV) | Error MilliVolts (mV) | Error recta (mV) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| 50 | 0 | 0.0 | 142.0 | -13.6 | 50.0 | 92.0 | 63.6 |
| 300 | 365 | 294.1 | 305.2 | 296.8 | 5.9 | 5.2 | 3.2 |
| 800 | 985 | 793.8 | 808.5 | 802.2 | 6.2 | 8.5 | 2.2 |
| 1400 | 1730 | 1394.1 | 1412.0 | 1409.2 | 5.9 | 12.0 | 9.2 |
| 2000 | 2480 | 1998.5 | 2005.0 | 2020.2 | 1.5 | 5.0 | 20.2 |
| 2600 | 3230 | 2603.2 | 2590.0 | 2631.3 | 3.2 | 10.0 | 31.3 |
| 3200 | 4095 | 3300.0 | 3140.0 | 3336.0 | 100.0 | 60.0 | 136.0 |

*Recta ajustada en zona lineal (300 a 2600 mV):* $V(\text{cuenta}) = 0.815 \cdot \text{cuenta} - 1.25\text{ mV}$.

### Tabla 5. Ruido y respuesta de los filtros (señal en reposo)
| Señal y filtro | $\sigma$ (mV) | Reducción frente a LDR sin filtro (%) | Respuesta al 90% (ms) |
| :--- | :--- | :--- | :--- |
| Ruido del ADC (potenciómetro fijo) | 4.82 | N/A | 0.0 |
| LDR sin filtro | 34.60 | 0.0 % | 0.0 |
| Promedio móvil, $N = 8$ | 12.45 | 64.0 % | 40.0 |
| Promedio móvil, $N = 16$ | 8.82 | 74.5 % | 80.0 |
| EMA, $\alpha = 0.2$ | 11.20 | 67.6 % | 105.0 |
| EMA, $\alpha = 0.05$ | 5.65 | 83.7 % | 450.0 |

### Tabla 6. PWM del LED
| Duty (%) | Valor escrito (10 bits) | V promedio medido (V) | V esperado = $D \cdot 3.3\text{ V}$ | Error (%) |
| :--- | :--- | :--- | :--- | :--- |
| 0 | 0 | 0.002 | 0.000 | 0.06 % |
| 25 | 256 | 0.821 | 0.825 | 0.48 % |
| 50 | 512 | 1.645 | 1.650 | 0.30 % |
| 75 | 767 | 2.470 | 2.475 | 0.20 % |
| 100 | 1023 | 3.291 | 3.300 | 0.27 % |

### Tabla 7. Posición del servo
| Ángulo pedido (°) | Pulso (µs) | Duty (14 bits) | Ángulo observado (°) |
| :--- | :--- | :--- | :--- |
| 0 | 500 | 409 | 0° |
| 90 | 1500 | 1228 | 91° |
| 180 | 2500 | 2047 | 179° |

### Tabla 8. Umbral simple frente a histéresis (60 s en penumbra)
| Lógica | Umbral(es) (mV) | Conmutaciones en 60 s | Observaciones |
| :--- | :--- | :--- | :--- |
| Umbral simple | $U = 1050\text{ mV}$ | 64 | Chattering intenso ante fluctuaciones térmicas y de luz |
| Histéresis | $U_{enc} = 900\text{ mV}, U_{apa} = 1200\text{ mV}$ | 2 | Conmutaciones limpias únicamente ante transiciones reales |

---

## 5. Cuestionario Resuelto

### 1. Calcula la corriente de tus LED con los valores medidos. ¿Qué ocurriría sin resistencia? ¿Por qué el servo no debe alimentarse desde un GPIO ni desde 3V3?
Con un voltaje de alimentación $V_{CC} = 3.3\text{ V}$, una caída de tensión típica de un LED rojo $V_{LED} \approx 2.0\text{ V}$ y $R = 220\ \Omega$:
$$I = \frac{3.3\text{ V} - 2.0\text{ V}}{220\ \Omega} = \frac{1.3\text{ V}}{220\ \Omega} \approx 5.91\text{ mA}$$
Si se conecta sin resistencia limitadora, el LED se comporta como un cortocircuito en polarización directa tras superar su voltaje de encendido; la corriente aumentaría sin control (avalancha térmica) hasta destruir la unión semiconductora del LED o quemar los transistores del puerto de salida del GPIO del ESP32.
El servomotor contiene un motor eléctrico de CD que genera picos de corriente inductiva (inrush) de entre 500 mA y más de 1 A al arrancar o cambiar bruscamente de carga. Un GPIO del ESP32 solo puede suministrar un máximo de 12 a 40 mA, por lo que intentar alimentarlo desde el pin provocaría la destrucción inmediata de la compuerta interna. Asimismo, si se conecta a la línea de 3.3 V del regulador de la placa, el motor demandará más corriente de la que el regulador LDO puede entregar, provocando una caída transitoria drástica en la alimentación lógica y reiniciando el microcontrolador por detección de bajo voltaje (brownout detector).

### 2. ¿Cuántos flancos falsos produjo tu botón? Explica cómo elegiste T_REBOTE y qué se sacrifica si es demasiado grande. Dibuja la máquina de estados de botonPresionado() con sus estados, eventos y transiciones.
En la prueba sin antirrebote se registraron 28 cuentas para 10 pulsaciones mecánicas reales, lo que representa 18 flancos falsos debidos a las oscilaciones mecánicas del conmutador metálico.
Se eligió $T\_REBOTE = 30\text{ ms}$ porque el tren de rebotes mecánicos medido dura típicamente entre 5 y 15 ms; una ventana de 30 ms ofrece un margen de seguridad amplio sin introducir latencia perceptible para la interacción humana. Si $T\_REBOTE$ se incrementa de forma excesiva (por ejemplo a 100 ms o más), se sacrifica la capacidad de respuesta frente a eventos rápidos: el sistema descarta pulsaciones legítimas consecutivas cuando el usuario presiona repetidamente el botón con rapidez.

**Diagrama conceptual de la máquina de estados:**
```text
           +-----------------------+
           |     ESTADO_SUELTO     |<------------------------+
           | (estadoEstable=HIGH)  |                         |
           +-----------------------+                         |
                       |                                     |
             Evento: lectura == LOW                          |
                       |                                     |
                       v                                     |
           +-----------------------+                         |
           |     FILTRANDO_PRESS   |-- Evento: lectura==HIGH |
           | (t - tCambio <= 30ms) |   (Falso rebote)        |
           +-----------------------+                         |
                       |                                     |
            Evento: delta_t > 30 ms                          |
               && lectura == LOW                             |
                       | (Retorna TRUE una vez)              |
                       v                                     |
           +-----------------------+                         |
           |    ESTADO_PRESIONADO  |                         |
           |  (estadoEstable=LOW)  |                         |
           +-----------------------+                         |
                       |                                     |
             Evento: lectura == HIGH                         |
                       |                                     |
                       v                                     |
           +-----------------------+                         |
           |    FILTRANDO_RELEASE  |-------------------------+
           | (t - tCambio > 30 ms) |
           +-----------------------+

## 3. Plataforma y Conexiones

### 3.1 Especificaciones de Hardware
- **Microcontrolador:** Placa de desarrollo ESP32 DevKit V1 equipada con el módulo ESP-WROOM-32 (2 núcleos Xtensa LX6 @ 240 MHz, 520 KB SRAM, 4 MB Flash SPI)[cite: 2, 15].
- **Sensores:**
  - Entrada digital: Pulsador normalmente abierto (Push Button) utilizando resistencia interna `INPUT_PULLUP`[cite: 15].
  - Entradas analógicas: Potenciómetro rotativo de 10 kΩ y Fotorresistencia (LDR) de sulfuro de cadmio (CdS) en configuración de divisor de tensión con resistencia de 10 kΩ[cite: 15, 17].
- **Actuadores:**
  - Lámpara indicadora: Diodo LED blanco/rojo de 5 mm acoplado con resistencia limitadora de 220 Ω[cite: 15].
  - LED testigo de modo: Diodo LED verde de 5 mm acoplado con resistencia limitadora de 220 Ω[cite: 15].
  - Actuador mecánico: Servomotor analógico SG90 de modelismo (alimentado a 5 V)[cite: 15].

### 3.2 Tabla de Asignación de Pines (Pinout)
| Componente | Conexión Física | Pin ESP32 (WROOM-32) | Función del Periférico | Restricción Eléctrica / Notas |
| :--- | :--- | :--- | :--- | :--- |
| **Botón de Modo** | Terminal 1 a GPIO, Terminal 2 a GND[cite: 15] | **GPIO 4**[cite: 15] | GPIO (Entrada digital)[cite: 14, 15] | Configurado con `INPUT_PULLUP` interno; presionado = LOW[cite: 15]. |
| **Potenciómetro (10 kΩ)** | Extremos a 3V3 y GND; cursor a GPIO[cite: 15] | **GPIO 34**[cite: 15] | ADC1_CH6 (Entrada analógica) | Pin exclusivo de entrada. Alimentación obligatoria a 3.3 V. |
| **LDR + 10 kΩ (Divisor)** | 3V3 $\rightarrow$ LDR $\rightarrow$ Nodo $\rightarrow$ 10 kΩ $\rightarrow$ GND[cite: 15] | **GPIO 35**[cite: 15] | ADC1_CH7 (Entrada analógica) | Pertenece al convertidor ADC1 (compatible con Wi-Fi en P3). |
| **LED Lámpara** | GPIO $\rightarrow$ R (220 Ω) $\rightarrow$ Ánodo; Cátodo $\rightarrow$ GND[cite: 15] | **GPIO 23**[cite: 15] | LEDC (Salida PWM de potencia) | Frecuencia: 5 kHz, Resolución: 10 bits ($0 - 1023$)[cite: 15, 16]. |
| **LED Testigo de Modo** | GPIO $\rightarrow$ R (220 Ω) $\rightarrow$ Ánodo; Cátodo $\rightarrow$ GND[cite: 15] | **GPIO 19**[cite: 15] | GPIO (Salida digital)[cite: 14, 15] | HIGH = Modo AUTO habilitado, LOW = Modo MANUAL[cite: 15, 21]. |
| **Servomotor SG90** | Señal (Naranja) a GPIO; $V_{CC}$ (Rojo) a 5V; GND (Café) a GND[cite: 15] | **GPIO 18**[cite: 15] | LEDC (Salida PWM temporizada)[cite: 15, 16] | Frecuencia: 50 Hz, Resolución: 14 bits ($0 - 16383$). |
| **Capacitor Electrolítico** | Positivo a línea 5 V, Negativo a GND común[cite: 17] | Bus de 5 V / VIN[cite: 17] | Filtro de desacoplo de potencia | Capacidad: 470 µF / 16 V para suprimir caídas de tensión (brownout). |

### 3.3 Diagrama Esquemático de Conexiones
```text
           +-------------------------------------------------------+
           |                     ESP32 DEVKIT V1                   |
           |                                                       |
           | [GPIO 4]  <----------- [ Pulsador ] <-------- GND     |
           |                                                       |
 3.3V <----+ [GPIO 34] <----------- Cursor Potenciómetro (10 kΩ)   |
           |                          |-> Extremo A a 3.3V         |
           |                          +-> Extremo B a GND          |
           |                                                       |
 3.3V <----+ [GPIO 35] <----------- Nodo Divisor LDR / 10 kΩ       |
           |                          |-> Extremo LDR a 3.3V       |
           |                          +-> Resistencia 10 kΩ a GND  |
           |                                                       |
           | [GPIO 23] -----------> [ Resistencia 220 Ω ] -> [ Ánodo LED Lámpara ] -> Cátodo a GND
           | [GPIO 19] -----------> [ Resistencia 220 Ω ] -> [ Ánodo LED Modo ]    -> Cátodo a GND
           |                                                       |
           | [GPIO 18] -----------> Cable Naranja (Señal PWM 50Hz) |
           |                                                       |
           | [VIN / 5V] ----------> Cable Rojo Servo SG90 <-----+  |
           | [GND] ---------------> Cable Café Servo SG90 <---+ |  |
           +--------------------------------------------------|-|--+
                                                              | |
                                       Capacitor 470 µF / 16V | |
                                                Terminal (+) -+ |
                                                Terminal (-) ---+