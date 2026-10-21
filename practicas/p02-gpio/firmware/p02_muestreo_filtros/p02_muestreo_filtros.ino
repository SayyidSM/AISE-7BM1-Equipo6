// Práctica 2 - Muestreo a 100 Hz de la LDR con promedio móvil y EMA (salida CSV)
#include <Arduino.h>

const int LDR_PIN = 35;          // Canal ADC1 (GPIO 35)
const uint32_t TS_MS = 10;       // Periodo de muestreo: 10 ms (100 Hz)

// Parámetros de los filtros
const int NPM = 8;               // Tamaño de ventana del promedio móvil (probar 8 y 16)
int32_t ventana[NPM] = {0};
int32_t sumaVentana = 0;
int idx = 0;

const float ALFA = 0.2f;         // Factor de suavizado EMA (probar 0.2 y 0.05)
float ema = 0.0f;
bool primeraMuestra = true;
uint32_t tMuestra = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("t_ms,crudo_mV,pm_mV,ema_mV");
  tMuestra = millis();
}

void loop() {
  uint32_t ahora = millis();
  if (ahora - tMuestra < TS_MS) return;
  tMuestra += TS_MS;

  int32_t mv = (int32_t)analogReadMilliVolts(LDR_PIN);

  // 1. Promedio móvil en O(1) con búfer circular
  sumaVentana += mv - ventana[idx];
  ventana[idx] = mv;
  idx = (idx + 1) % NPM;
  float pm = (float)sumaVentana / NPM;

  // 2. Filtro exponencial (EMA)
  if (primeraMuestra) {
    ema = (float)mv;
    primeraMuestra = false;
  } else {
    ema = ALFA * (float)mv + (1.0f - ALFA) * ema;
  }

  Serial.printf("%lu,%ld,%.1f,%.1f\n", (unsigned long)ahora, (long)mv, pm, ema);
}