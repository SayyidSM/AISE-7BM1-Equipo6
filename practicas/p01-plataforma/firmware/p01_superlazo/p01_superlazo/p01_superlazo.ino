// Práctica 1 - Superlazo no bloqueante con dos tareas periódicas
#include <Arduino.h>

const int LED_PIN = 2; // GPIO 2 para DevKit clásico. Cambiar si se usa LED externo
const uint32_t T_LED_MS = 250;       // 2 Hz: conmuta cada 250 ms (ciclo de 500 ms)
const uint32_t T_REPORTE_MS = 1000;  // 1 Hz: reporte cada 1000 ms

uint32_t tLed = 0, tReporte = 0;
uint32_t iteraciones = 0;
bool ledEncendido = false;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  uint32_t ahora = millis();
  iteraciones++;

  // Tarea 1: Conmutar el estado del LED (2 Hz)
  if (ahora - tLed >= T_LED_MS) {
    tLed += T_LED_MS;
    ledEncendido = !ledEncendido;
    digitalWrite(LED_PIN, ledEncendido ? HIGH : LOW);
  }

  // Tarea 2: Reporte de métricas cada 1000 ms
  if (ahora - tReporte >= T_REPORTE_MS) {
    tReporte += T_REPORTE_MS;
    Serial.printf("t: %lu ms | Iteraciones/s: %lu | Heap libre: %lu bytes\n",
                  (unsigned long)ahora, 
                  (unsigned long)iteraciones, 
                  (unsigned long)ESP.getFreeHeap());
    iteraciones = 0;
  }
}