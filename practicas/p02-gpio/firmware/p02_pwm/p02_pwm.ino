// Práctica 2 - PWM con LEDC (API núcleo 3.x): brillo de LED y posición de servomotor
#include <Arduino.h>

const int POT_PIN = 34;
const int LAMPARA_PIN = 23;
const int SERVO_PIN = 18;

const uint8_t BITS_LED = 10;               // Duty de 0 a 1023
const uint8_t BITS_SERVO = 14;             // Duty de 0 a 16383
const float PERIODO_SERVO_US = 20000.0f;   // 50 Hz -> 20 ms
const float PULSO_MIN_US = 500.0f;         // 0 grados
const float PULSO_MAX_US = 2500.0f;        // 180 grados

uint32_t anguloADuty(float grados) {
  float pulso = PULSO_MIN_US + (PULSO_MAX_US - PULSO_MIN_US) * (grados / 180.0f);
  return (uint32_t)((pulso / PERIODO_SERVO_US) * ((1 << BITS_SERVO) - 1));
}

void setup() {
  // En núcleo 3.3+, ledcAttach maneja los temporizadores de forma independiente
  ledcAttach(LAMPARA_PIN, 5000, BITS_LED);   // 5 kHz para iluminación sin parpadeo
  ledcAttach(SERVO_PIN, 50, BITS_SERVO);     // 50 Hz para servomotor
}

void loop() {
  long mv = analogReadMilliVolts(POT_PIN);
  long duty = map(constrain(mv, 150, 3000), 150, 3000, 0, (1 << BITS_LED) - 1);
  
  ledcWrite(LAMPARA_PIN, duty);
  ledcWrite(SERVO_PIN, anguloADuty(duty * 180.0f / ((1 << BITS_LED) - 1)));
  
  delay(20); // Solo para esta prueba básica
}