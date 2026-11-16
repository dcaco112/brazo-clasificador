#include <Arduino.h>

#include "Config.h"
#include "Brazo.h"
#include "interfaz.h"

Brazo brazo;
Interfaz interfaz;

void setup() {
  Serial.begin(9600);
  interfaz.iniciar();
  brazo.iniciar();

  interfaz.mostrar(F("Brazo robotico"), F("Listo"));
  Serial.println(F("LCD Iniciado"));
  Serial.println(F("==================================="));
}

void loop() {
  brazo.irAPose(POSE_REPOSO);
  brazo.irAPose(POSE_SOBRE_RECOGIDA);
  delay(20000);
}