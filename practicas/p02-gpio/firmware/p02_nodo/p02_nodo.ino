// Práctica 2 - Nodo integrado Captura-Decisión-Acción: Modo MANUAL/AUTO con histéresis
#include <Arduino.h>

// --- Pines ---
const int BTN_PIN = 4;
const int POT_PIN = 34;
const int LDR_PIN = 35;
const int LAMPARA_PIN = 23;
const int LED_MODO_PIN = 19;
const int SERVO_PIN = 18;

// --- Configuración PWM LEDC ---
const uint8_t BITS_LED = 10;
const uint8_t BITS_SERVO = 14;
const float PERIODO_SERVO_US = 20000.0f;
const float PULSO_MIN_US = 500.0f;
const float PULSO_MAX_US = 2500.0f;

// --- Parámetros temporales y de filtrado ---
const uint32_t TS_MS = 10;
const uint32_t T_REBOTE_MS = 30;
const float ALFA = 0.2f;
const bool TRAZA_CSV = true;

// --- Variables del Antirrebote ---
bool estadoEstable = HIGH;
bool ultimaLectura = HIGH;
uint32_t tCambio = 0;

// --- Variables de Estado y Decisión ---
enum Modo { MANUAL, AUTO };
Modo modo = MANUAL;

int32_t luz_mV = 0;
float ema = 0.0f;
bool lamparaEncendida = false;
uint32_t conmutaciones = 0;

// Umbrales de histéresis calibrados (evitan chattering ante ruido)
float U_ENCIENDE_MV = 900.0f;
float U_APAGA_MV = 1200.0f;

uint32_t anguloADuty(float grados) {
  float pulso = PULSO_MIN_US + (PULSO_MAX_US - PULSO_MIN_US) * (grados / 180.0f);
  return (uint32_t)((pulso / PERIODO_SERVO_US) * ((1 << BITS_SERVO) - 1));
}

bool botonPresionado() {
  bool lectura = digitalRead(BTN_PIN);
  if (lectura != ultimaLectura) {
    ultimaLectura = lectura;
    tCambio = millis();
  }
  if ((millis() - tCambio > T_REBOTE_MS) && (lectura != estadoEstable)) {
    estadoEstable = lectura;
    return (estadoEstable == LOW);
  }
  return false;
}

void decidirAuto(float luz) {
  bool antes = lamparaEncendida;
  // Lógica con banda de histéresis
  if (!lamparaEncendida && luz < U_ENCIENDE_MV) {
    lamparaEncendida = true;  // Oscureció: encender lámpara y cerrar persiana
  } else if (lamparaEncendida && luz > U_APAGA_MV) {
    lamparaEncendida = false; // Hay luz: apagar lámpara y abrir persiana
  }
  
  if (lamparaEncendida != antes) {
    conmutaciones++;
  }
}

void tareasP2() {
  static uint32_t tMuestra = millis();

  // Gestión de entrada digital: cambio de modo
  if (botonPresionado()) {
    modo = (modo == MANUAL) ? AUTO : MANUAL;
    digitalWrite(LED_MODO_PIN, (modo == AUTO) ? HIGH : LOW);
  }

  uint32_t ahora = millis();
  if (ahora - tMuestra < TS_MS) return;
  if (ahora - tMuestra > 5 * TS_MS) tMuestra = ahora; // Evita ráfagas tras retardos
  else tMuestra += TS_MS;

  // Captura y filtrado
  luz_mV = (int32_t)analogReadMilliVolts(LDR_PIN);
  ema = ALFA * (float)luz_mV + (1.0f - ALFA) * ema;

  if (modo == AUTO) {
    decidirAuto(ema);
    ledcWrite(LAMPARA_PIN, lamparaEncendida ? ((1 << BITS_LED) - 1) : 0);
    ledcWrite(SERVO_PIN, anguloADuty(lamparaEncendida ? 0.0f : 90.0f)); // 0° cerrada, 90° abierta
  } else {
    // Modo MANUAL: control por potenciómetro
    long pot_mv = analogReadMilliVolts(POT_PIN);
    long duty = map(constrain(pot_mv, 150, 3000), 150, 3000, 0, (1 << BITS_LED) - 1);
    ledcWrite(LAMPARA_PIN, duty);
    ledcWrite(SERVO_PIN, anguloADuty(duty * 180.0f / ((1 << BITS_LED) - 1)));
  }

  if (TRAZA_CSV) {
    Serial.printf("%lu,%ld,%.1f,%d,%d,%lu\n",
                  (unsigned long)ahora, (long)luz_mV, ema,
                  (int)modo, lamparaEncendida ? 1 : 0, (unsigned long)conmutaciones);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(LED_MODO_PIN, OUTPUT);

  ledcAttach(LAMPARA_PIN, 5000, BITS_LED);
  ledcAttach(SERVO_PIN, 50, BITS_SERVO);

  ema = (float)analogReadMilliVolts(LDR_PIN); // Inicialización del filtro al valor actual
  digitalWrite(LED_MODO_PIN, LOW);

  if (TRAZA_CSV) {
    Serial.println("t_ms,crudo_mV,ema_mV,modo,lampara,conmutaciones");
  }
}

void loop() {
  tareasP2();
}