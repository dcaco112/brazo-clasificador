#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

#include "Config.h"
#include "Brazo.h"
#include "SensorColor.h"
#include "interfaz.h"

Brazo brazo;
Interfaz interfaz;
SensorColor sensorColor;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_SENSOR_S0, OUTPUT);
  pinMode(PIN_SENSOR_S1, OUTPUT);
  pinMode(PIN_SENSOR_S2, OUTPUT);
  pinMode(PIN_SENSOR_S3, OUTPUT);
  pinMode(PIN_SENSOR_OUT, INPUT);

  digitalWrite(PIN_SENSOR_S0, HIGH);
  digitalWrite(PIN_SENSOR_S1, LOW);

  interfaz.iniciar();
  Wire.begin();
  brazo.iniciar();
  interfaz.mostrarLCD(F("Brazo robotico"), F("Listo"));
  delay(2000);
  brazo.irAPose(POSE_SOBRE_RECOGIDA);
  brazo.abrirPinza();
  delay(2000);
  brazo.irAPose(POSE_RECOGIDA);
  brazo.cerrarPinza();
  delay(2000);
  brazo.irAPose(POSE_SOBRE_ROJO);
  delay(2000);
  brazo.irAPose(POSE_ROJO);
  brazo.abrirPinza();
  delay(2000);
  brazo.irAPose(POSE_SOBRE_ROJO);
  brazo.cerrarPinza();
  delay(2000);
  brazo.irAPose(POSE_SOBRE_AZUL);
  delay(2000);
  brazo.irAPose(POSE_AZUL);
  delay(2000);
  brazo.irAPose(POSE_SOBRE_AZUL);
  delay(2000);
  brazo.irAPose(POSE_SOBRE_VERDE);
  delay(2000);
  brazo.irAPose(POSE_VERDE);
  delay(2000);
  brazo.irAPose(POSE_SOBRE_VERDE);
  delay(2000);
  brazo.irAPose(POSE_REPOSO);

}

void color (uint8_t color) {
  if (color == ROJO) {Serial.println(F("Rojo"));}
  else if (color == AZUL) {Serial.println(F("Azul"));}
  else if (color == VERDE) {Serial.println(F("Verde"));}
  else {Serial.println(F("No hay color detectado"));}
}

void actualizarPantalla (uint8_t color) {
  if (color == ROJO){interfaz.mostrarLCD(F("Color:"), F("Rojo"));}
  else if (color == AZUL){interfaz.mostrarLCD(F("Color:"), F("Azul"));}
  else if (color == VERDE){interfaz.mostrarLCD(F("Color:"), F("Verde"));}
  else {interfaz.mostrarLCD(F("Color:"), F("Ninguno"));}
}

void loop() {
}
