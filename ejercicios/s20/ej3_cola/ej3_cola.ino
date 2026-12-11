/*
 * Sesión 20 · Ejercicio 3: análisis del ejemplo 4.4 en simulación
 * IA en Sistemas Embebidos · 7BM1 · ESCOM-IPN · Equipo 6
 *
 * Casos (cambiar CASO y volver a correr):
 *   0 = ejemplo 4.4 original: muestreo prio 3, filtro prio 2, cola de 16,
 *       filtro rápido (referencia)
 *   1 = inciso (a): filtro con MAYOR prioridad (4) que el muestreo (3)
 *       y un procesamiento largo de 25 ms
 *   2 = inciso (b): cola de longitud 1 y filtro (prio 2) que tarda 25 ms
 *
 * Mide 100 periodos de muestreo y cuenta, por segundo, cuántas muestras se
 * tomaron, cuántas se perdieron por cola llena y cuántas procesó el filtro.
 */
#include <Arduino.h>
#include <math.h>

#define CASO 2               // 0, 1 o 2

#if CASO == 0
  static const int PRIO_FILTRO = 2, LARGO_COLA = 16, TRABAJO_MS = 0;
#elif CASO == 1
  static const int PRIO_FILTRO = 4, LARGO_COLA = 16, TRABAJO_MS = 25;
#else
  static const int PRIO_FILTRO = 2, LARGO_COLA = 1,  TRABAJO_MS = 25;
#endif

static const int PIN_POT = 34;
static const int PIN_LED = 19;
static const int N = 100;
static const int DESCARTE = 10;

static QueueHandle_t cola;
static TaskHandle_t hReporte = nullptr;
static uint32_t periodos[N];
static volatile uint32_t tomadas = 0, perdidas = 0, procesadas = 0;
static volatile uint32_t tInicio = 0, tFin = 0;

void tareaMuestreo(void *arg) {
  TickType_t t0 = xTaskGetTickCount();
  uint32_t anterior = 0;
  int k = -DESCARTE;
  for (;;) {
    uint32_t ahora = micros();
    if (k == 0) { tInicio = ahora; tomadas = perdidas = procesadas = 0; }
    if (k >= 0 && k < N) periodos[k] = ahora - anterior;
    anterior = ahora;
    if (k == N) { tFin = ahora; xTaskNotifyGive(hReporte); }
    k++;

    uint16_t v = analogRead(PIN_POT);
    tomadas++;
    if (xQueueSend(cola, &v, 0) != pdTRUE) perdidas++;
    vTaskDelayUntil(&t0, pdMS_TO_TICKS(10));
  }
}

void tareaFiltro(void *arg) {
  float ema = 0; uint16_t v;
  for (;;) {
    if (xQueueReceive(cola, &v, portMAX_DELAY) == pdTRUE) {
      uint32_t t = micros();
      while (micros() - t < (uint32_t)TRABAJO_MS * 1000) { }   // trabajo largo
      ema = 0.2f * v + 0.8f * ema;
      digitalWrite(PIN_LED, ema > 2048 ? HIGH : LOW);
      procesadas++;
    }
  }
}

void tareaReporte(void *arg) {
  ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
  uint32_t t = tomadas, p = perdidas, q = procesadas;   // copia del instante
  double seg = (tFin - tInicio) / 1e6;

  double s = 0, s2 = 0; uint32_t mn = UINT32_MAX, mx = 0;
  for (int i = 0; i < N; i++) {
    s += periodos[i];
    if (periodos[i] < mn) mn = periodos[i];
    if (periodos[i] > mx) mx = periodos[i];
  }
  double media = s / N;
  for (int i = 0; i < N; i++) { double d = periodos[i] - media; s2 += d * d; }

  Serial.printf("\n# Ejercicio 3 · Caso %d (filtro prio %d, cola %d, trabajo %d ms)\n",
                CASO, PRIO_FILTRO, LARGO_COLA, TRABAJO_MS);
  Serial.printf("# tiempo medido = %.3f s\n", seg);
  Serial.printf("# periodo de muestreo: media = %.2f us, desv = %.2f us, min = %lu us, max = %lu us\n",
                media, sqrt(s2 / (N - 1)), (unsigned long)mn, (unsigned long)mx);
  Serial.printf("# muestras tomadas    = %.1f por segundo\n", t / seg);
  Serial.printf("# muestras perdidas   = %.1f por segundo (cola llena)\n", p / seg);
  Serial.printf("# muestras procesadas = %.1f por segundo\n", q / seg);
  vTaskDelete(nullptr);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(PIN_LED, OUTPUT);
  analogReadResolution(12);
  cola = xQueueCreate(LARGO_COLA, sizeof(uint16_t));
  // reporte con prioridad 5 para que pueda imprimir aunque el filtro sature la CPU
  xTaskCreatePinnedToCore(tareaReporte,  "reporte",  4096, nullptr, 5, &hReporte, 1);
  xTaskCreatePinnedToCore(tareaMuestreo, "muestreo", 2048, nullptr, 3, nullptr, 1);
  xTaskCreatePinnedToCore(tareaFiltro,   "filtro",   2048, nullptr, PRIO_FILTRO, nullptr, 1);
}

void loop() { vTaskDelay(portMAX_DELAY); }
