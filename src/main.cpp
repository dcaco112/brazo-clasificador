#include <Arduino.h>
#include "Brazo.h"

Brazo brazo;

void setup() {
  Serial.begin(9600);
  brazo.iniciar();
}

void loop() {}