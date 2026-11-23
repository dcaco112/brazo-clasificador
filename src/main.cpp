#include <Arduino.h>

#include "Config.h"
#include "Brazo.h"
#include "SensorColor.h"

Brazo brazo;
SensorColor sensorColor;

// ---------- Parametros de tiempo ----------
constexpr unsigned long ESPERA_SIN_COLOR_MS = 1000;  // Espera entre intentos si no hay cubo
constexpr unsigned long ASENTAR_PINZA_MS = 1000;     // Tiempo para que la pinza termine de cerrar/abrir

// ---------- Funciones auxiliares ----------
void imprimirColor(uint8_t c) {
  if (c == ROJO)       { Serial.println(F("Rojo")); }
  else if (c == AZUL)  { Serial.println(F("Azul")); }
  else if (c == VERDE) { Serial.println(F("Verde")); }
  else                 { Serial.println(F("No hay color detectado")); }
}

// Recoge el cubo en el punto de recogida y lo deja en la zona del color.
void clasificarCubo(uint8_t c) {
  IdPose sobreDestino;
  IdPose destino;

  switch (c) {
    case ROJO:  sobreDestino = POSE_SOBRE_ROJO; delay(1000); destino = POSE_ROJO;  break;
    case AZUL:  sobreDestino = POSE_SOBRE_AZUL; delay(1000); destino = POSE_AZUL;  break;
    case VERDE: sobreDestino = POSE_SOBRE_VERDE; delay(1000); destino = POSE_VERDE; break;
    default: return;
  }

  // 1. Recoger
  brazo.abrirPinza();
  brazo.irAPose(POSE_SOBRE_RECOGIDA);
  delay(2000);
  brazo.irAPose(POSE_RECOGIDA);
  brazo.cerrarPinza();
  delay(2000);
  delay(ASENTAR_PINZA_MS);
  brazo.irAPose(POSE_SOBRE_RECOGIDA);
  delay(2000);

  // 2. Llevar a la zona de clasificacion
  brazo.irAPose(sobreDestino);
  delay(2000);
  brazo.irAPose(destino);
  delay(2000);

  // 3. Soltar
  brazo.abrirPinza();
  delay(ASENTAR_PINZA_MS);
  brazo.irAPose(sobreDestino);
  delay(2000);

  // 4. Regresar a la posicion inicial
  brazo.irAPose(POSE_REPOSO);
}

// ---------- Setup / Loop ----------
void setup() {
  Serial.begin(115200);

  pinMode(PIN_SENSOR_S0, OUTPUT);
  pinMode(PIN_SENSOR_S1, OUTPUT);
  pinMode(PIN_SENSOR_S2, OUTPUT);
  pinMode(PIN_SENSOR_S3, OUTPUT);
  pinMode(PIN_SENSOR_OUT, INPUT);

  // Sensor activo (S0=H, S1=L -> escala de frecuencia 20%)
  digitalWrite(PIN_SENSOR_S0, HIGH);
  digitalWrite(PIN_SENSOR_S1, LOW);

  brazo.iniciar();            // Brazo en posicion inicial
  brazo.abrirPinza();
  delay(100);

  Serial.println(F("Sistema listo: buscando cubos"));
}

void loop() {
  // Leer color en el punto de recogida (brazo esperando en posicion inicial)
  uint8_t detectado = sensorColor.medirColor();
  imprimirColor(detectado);
  delay(1000);
  
  if (detectado == NINGUNO) {
   delay(ESPERA_SIN_COLOR_MS);
   return;
 }
 clasificarCubo(detectado);
}