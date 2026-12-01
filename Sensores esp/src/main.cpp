
// Sensor 1 -> GPIO 25 | Sensor 2 -> GPIO 27

#include <Arduino.h>

const int SENSOR1 = 25;
const int SENSOR2 = 27;
// NPN: detecta = LOW  (use INPUT_PULLUP)
// PNP com divisor de tensão: detecta = HIGH (use INPUT)
const bool SENSOR_NPN = false;

bool ultimo1 = false;
bool ultimo2 = false;

bool detectado(int pino) {
  int leitura = digitalRead(pino);
  return SENSOR_NPN ? (leitura == LOW) : (leitura == HIGH);
}

void setup() {
  Serial.begin(115200);
  pinMode(SENSOR1, SENSOR_NPN ? INPUT_PULLUP : INPUT);
  pinMode(SENSOR2, SENSOR_NPN ? INPUT_PULLUP : INPUT);
  Serial.println("Teste iniciado. Aproxime o trem dos sensores.");
}

void loop() {
  bool s1 = detectado(SENSOR1);
  bool s2 = detectado(SENSOR2);

  if (s1 != ultimo1) {
    Serial.println(s1 ? "Parada 1: DETECTADO" : "Parada 1: livre");
    ultimo1 = s1;
  }
  if (s2 != ultimo2) {
    Serial.println(s2 ? "Parada 2: DETECTADO" : "Parada 2: livre");
    ultimo2 = s2;
  }

  delay(50);
}
