/*
 * Sesión 20 · Ejercicio 4: inversión de prioridad en simulación
 * IA en Sistemas Embebidos · 7BM1 · ESCOM-IPN · Equipo 6
 *
 * Tres tareas en el mismo núcleo, cada 200 ms:
 *   t = 0 ms : Baja (1) toma el recurso y lo usa 10 ms
 *   t = 2 ms : Alta (3) intenta tomar el recurso
 *   t = 4 ms : Media (2) despierta y calcula 50 ms (no usa el recurso)
 *
 * USAR_MUTEX = 0 -> recurso protegido con semáforo binario
 * USAR_MUTEX = 1 -> recurso protegido con mutex (herencia de prioridad)
 *
 * Se mide cuánto espera Alta para obtener el recurso y con qué prioridad
 * terminó Baja su sección crítica. Se repite 5 veces.
 */
#include <Arduino.h>

#define USAR_MUTEX 0          // 0 = semáforo binario, 1 = mutex

static const int CICLOS = 5;
static const TickType_t PERIODO = pdMS_TO_TICKS(200);

static SemaphoreHandle_t recurso;
static TaskHandle_t hReporte = nullptr;
static TickType_t inicioComun;
static uint32_t esperaAlta[CICLOS];
static UBaseType_t prioBaja[CICLOS];

static void ocupar(uint32_t ms) {            // trabajo de CPU sin bloquearse
  uint32_t t = micros();
  while (micros() - t < ms * 1000) { }
}

void tareaBaja(void *arg) {
  TickType_t t = inicioComun;
  for (int c = 0; c < CICLOS; c++) {
    vTaskDelayUntil(&t, c == 0 ? pdMS_TO_TICKS(50) : PERIODO);
    xSemaphoreTake(recurso, portMAX_DELAY);
    ocupar(10);                              // sección crítica: 10 ms
    prioBaja[c] = uxTaskPriorityGet(nullptr);
    xSemaphoreGive(recurso);
  }
  vTaskDelete(nullptr);
}

void tareaAlta(void *arg) {
  TickType_t t = inicioComun;
  for (int c = 0; c < CICLOS; c++) {
    vTaskDelayUntil(&t, c == 0 ? pdMS_TO_TICKS(52) : PERIODO);
    uint32_t pedido = micros();
    xSemaphoreTake(recurso, portMAX_DELAY);
    esperaAlta[c] = micros() - pedido;
    ocupar(1);
    xSemaphoreGive(recurso);
  }
  xTaskNotifyGive(hReporte);
  vTaskDelete(nullptr);
}

void tareaMedia(void *arg) {
  TickType_t t = inicioComun;
  for (int c = 0; c < CICLOS; c++) {
    vTaskDelayUntil(&t, c == 0 ? pdMS_TO_TICKS(54) : PERIODO);
    ocupar(50);                              // cálculo largo, sin el recurso
  }
  vTaskDelete(nullptr);
}

void tareaReporte(void *arg) {
  ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
  vTaskDelay(pdMS_TO_TICKS(300));            // deja terminar a Media
  Serial.printf("\n# Ejercicio 4 · %s\n", USAR_MUTEX ? "MUTEX (herencia de prioridad)" : "SEMAFORO BINARIO");
  Serial.println("ciclo,espera_alta_us,prioridad_baja_en_seccion_critica");
  uint32_t suma = 0, mx = 0;
  for (int c = 0; c < CICLOS; c++) {
    Serial.printf("%d,%lu,%u\n", c, (unsigned long)esperaAlta[c], (unsigned)prioBaja[c]);
    suma += esperaAlta[c];
    if (esperaAlta[c] > mx) mx = esperaAlta[c];
  }
  Serial.printf("# espera promedio de Alta = %.1f ms\n", suma / 1000.0 / CICLOS);
  Serial.printf("# espera maxima de Alta   = %.1f ms\n", mx / 1000.0);
  vTaskDelete(nullptr);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
#if USAR_MUTEX
  recurso = xSemaphoreCreateMutex();
#else
  recurso = xSemaphoreCreateBinary();
  xSemaphoreGive(recurso);                   // el binario nace "tomado"
#endif
  inicioComun = xTaskGetTickCount();     // las tareas arrancan 50, 52 y 54 ms después
  xTaskCreatePinnedToCore(tareaReporte, "reporte", 4096, nullptr, 4, &hReporte, 1);
  xTaskCreatePinnedToCore(tareaBaja,    "baja",    2048, nullptr, 1, nullptr, 1);
  xTaskCreatePinnedToCore(tareaMedia,   "media",   2048, nullptr, 2, nullptr, 1);
  xTaskCreatePinnedToCore(tareaAlta,    "alta",    2048, nullptr, 3, nullptr, 1);
}

void loop() { vTaskDelay(portMAX_DELAY); }
