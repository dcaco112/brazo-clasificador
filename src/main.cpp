#include <Arduino.h>
#include "Config.h"
#include "Brazo.h"

Brazo brazo;

void setup() {
  Serial.begin(9600);
  brazo.iniciar();
}

void loop() {
  brazo.moveTo(ART_BASE, 50);
  delay(1000);
}