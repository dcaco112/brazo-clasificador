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
}

void loop() {
  brazo.abrirPinza();
  brazo.cerrarPinza();
  delay(5000);
}