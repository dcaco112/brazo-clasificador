#include <Arduino.h>

#include "Config.h"
#include "Brazo.h"
#include "SensorColor.h"
#include "interfaz.h"

Brazo brazo;
Interfaz interfaz;
SensorColor sensorColor;

void setup() {
  Serial.begin(9600);
  pinMode(PIN_SENSOR_S0, OUTPUT);
  pinMode(PIN_SENSOR_S1, OUTPUT);
  pinMode(PIN_SENSOR_S2, OUTPUT);
  pinMode(PIN_SENSOR_S3, OUTPUT);
  pinMode(PIN_SENSOR_OUT, INPUT);

  digitalWrite(PIN_SENSOR_S0, HIGH);
  digitalWrite(PIN_SENSOR_S1, LOW);

  interfaz.iniciar();
  brazo.iniciar();
  interfaz.mostrarLCD(F("Brazo robotico"), F("Listo"));
}

void loop() {
  uint8_t color = sensorColor.medirColor();
  if (color = 0) {Serial.println(F("Rojo"));}
  else if (color = 1) {Serial.println(F("Azul"));}
  else if (color = 2) {Serial.println(F("Verde"));}
  else {Serial.println(F("No hay color detectado"));}
}