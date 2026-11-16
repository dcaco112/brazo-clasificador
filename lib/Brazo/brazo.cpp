#include "Brazo.h"


Brazo::Brazo() : servo1(DIRECCION_PCA9685) {
}

void Brazo::iniciar() {
  // Realiza los calculos para hacer PWM 
  uint16_t periodo = 1000000UL / FRECUENCIA_SERVO_HZ;

  ticks_min = (uint32_t)PULSO_MIN * 4096 / periodo;
  ticks_max = (uint32_t)PULSO_MAX * 4096 / periodo;

  servo1.begin();
  servo1.setPWMFreq(FRECUENCIA_SERVO_HZ);
  
  for (uint8_t i = 0; i < NUM_SERVOS; i++) {
    angulos[i] = limitarAngulo(i, POS_INICIAL[i]);
    escribir(i, angulos[i]);
  }
}

void Brazo::moveTo(uint8_t s, uint8_t g) {
  if (s >= NUM_SERVOS) {return;}

  uint8_t destino = limitarAngulo(s, g);
  while (angulos[s] != destino) {
    uint8_t nuevo_angulo;
    if (destino > angulos[s]) { nuevo_angulo = angulos[s] + PASO_GRADOS;}
    else { nuevo_angulo = angulos[s] - PASO_GRADOS;}

    angulos[s] = nuevo_angulo;
    Serial.println(F("Angulo actual: "));
    Serial.println(angulos[s]);
    escribir(s, nuevo_angulo);
    delay(15);
  }
}

void Brazo::irAPose(IdPose id) {
  if (id >= NUM_POSES) {return;}

  Serial.print(F("Yendo a pose "));
  Serial.println((uint8_t)id);

  for (uint8_t i = 0; i < ART_PINZA; i++) {
    moveTo(i, POSES[i].angulos[i]);
  }
}

void Brazo::abrirPinza() {
  moveTo(ART_PINZA, PINZA_ABIERTA_GRADOS);
}

void Brazo::cerrarPinza() {
  moveTo(ART_PINZA, PINZA_CERRADA_GRADOS);
}

uint8_t Brazo::limitarAngulo(uint8_t s, uint8_t g) {
  return constrain(g, ANGULO_MIN[s], ANGULO_MAX[s]);
}

void Brazo::escribir(uint8_t s, uint8_t g) {

  uint16_t ticks = map(g, 0, 180, ticks_min, ticks_max);
  servo1.setPWM(s, 0, ticks);
  Serial.print(F("Moviendo servo "));
  Serial.println(s);
  Serial.println(F("Moviendo a: "));
  Serial.println(g);
}

