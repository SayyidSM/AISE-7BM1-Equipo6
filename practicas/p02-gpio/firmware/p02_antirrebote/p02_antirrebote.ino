// Práctica 2 - Antirrebote por tiempo como máquina de estados
#include <Arduino.h>

const int BTN_PIN = 4;
uint32_t T_REBOTE_MS = 30; // Probar con 5, 30 y 100 ms

bool estadoEstable = HIGH; // HIGH = suelto (por pull-up interno)
bool ultimaLectura = HIGH;
uint32_t tCambio = 0;

// Devuelve true una sola vez por pulsación (flanco de bajada confirmado)
bool botonPresionado() {
  bool lectura = digitalRead(BTN_PIN);
  
  if (lectura != ultimaLectura) {
    ultimaLectura = lectura;
    tCambio = millis();
  }
  
  if ((millis() - tCambio > T_REBOTE_MS) && (lectura != estadoEstable)) {
    estadoEstable = lectura;
    return (estadoEstable == LOW); // Confirma transición a presionado
  }
  
  return false;
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN, INPUT_PULLUP);
}

void loop() {
  static uint32_t pulsaciones = 0;
  if (botonPresionado()) {
    pulsaciones++;
    Serial.printf("Pulsaciones: %lu\n", (unsigned long)pulsaciones);
  }
}