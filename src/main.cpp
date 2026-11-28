#include <Arduino.h>

#include "Config.h"
#include "Brazo.h"
#include "SensorColor.h"

Brazo brazo;
SensorColor sensorColor;
uint8_t contador_rojo = 0;
uint8_t contador_azul = 0;
uint8_t contador_verde = 0;

uint8_t contador_rojo_total = 0;
uint8_t contador_azul_total = 0;
uint8_t contador_verde_total = 0;


// ---------- LEDs ----------
void apagarLeds() {
  digitalWrite(PIN_LED_ROJO, LOW);
  digitalWrite(PIN_LED_VERDE, LOW);
  digitalWrite(PIN_LED_AZUL, LOW);
  digitalWrite(PIN_LED_AMARILLO, LOW);
}

void encenderLed(uint8_t color) {
  apagarLeds();
  if (color == ROJO)       digitalWrite(PIN_LED_ROJO, HIGH);
  else if (color == AZUL)  digitalWrite(PIN_LED_AZUL, HIGH);
  else if (color == VERDE) digitalWrite(PIN_LED_VERDE, HIGH);
  else if (color == NINGUNO) digitalWrite(PIN_LED_AMARILLO, HIGH);
}

// Delay

void moverAPose(IdPose pose) {
  brazo.irAPose(pose);
  delay(PAUSA_ENTRE_POSES_MS);
}

// ---------- Clasificacion ----------

void clasificarCubo(uint8_t c) {
  IdPose sobreDestino;
  IdPose destino;

    switch (c) {
    case ROJO:
      sobreDestino = POSE_SOBRE_ROJO; //Define sobreDestino como la pose correspondiente
      destino = DESTINOS_ROJO[contador_rojo]; // Actualiza destino a la pose correspondiente
      contador_rojo = (contador_rojo + 1) % POSICIONES_POR_ZONA; // Actualiza el contador de cubos
      contador_rojo_total += 1;
      Serial.println(F("ROJO"));
      Serial.println();
      delay(PAUSA_ENTRE_POSES_MS);
      break;
    case AZUL:
      sobreDestino = POSE_SOBRE_AZUL;
      destino = DESTINOS_AZUL[contador_azul];
      contador_azul = (contador_azul + 1) % POSICIONES_POR_ZONA;
      contador_azul_total += 1;
      Serial.println(F("AZUL"));
      Serial.println();
      delay(PAUSA_ENTRE_POSES_MS);
      break;
    case VERDE:
      sobreDestino = POSE_SOBRE_VERDE;
      destino = DESTINOS_VERDE[contador_verde];
      contador_verde = (contador_verde + 1) % POSICIONES_POR_ZONA;
      contador_verde_total += 1;
      Serial.println(F("VERDE"));
      Serial.println();
      delay(PAUSA_ENTRE_POSES_MS);
      break;
    default: return;
  }

  encenderLed(c);

  // 1. Recoger
  brazo.abrirPinza();
  moverAPose(POSE_SOBRE_RECOGIDA);
  delay(PAUSA_ENTRE_POSES_MS);
  moverAPose(POSE_RECOGIDA);
  brazo.cerrarPinza();
  delay(ASENTAR_PINZA_MS);
  delay(PAUSA_ENTRE_POSES_MS);
  moverAPose(POSE_SOBRE_RECOGIDA);

  // 2. Llevar a la zona de clasificacion
  moverAPose(sobreDestino);
  delay(PAUSA_ENTRE_POSES_MS);
  moverAPose(destino);
  delay(PAUSA_ENTRE_POSES_MS);

  // 3. Soltar
  brazo.abrirPinza();
  delay(ASENTAR_PINZA_MS);
  moverAPose(sobreDestino);

  // 4. Regresar a la posicion inicial
  brazo.irAPose(POSE_REPOSO);

  apagarLeds();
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

  pinMode(PIN_LED_ROJO, OUTPUT);
  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_AZUL, OUTPUT);
  pinMode(PIN_LED_AMARILLO, OUTPUT);
  apagarLeds();

  brazo.iniciar();      // Brazo en posicion inicial
  brazo.abrirPinza();
  delay(100);

  Serial.println(F("Sistema listo: buscando cubos"));
}

void loop() {
 // Leer color en el punto de recogida (brazo esperando en posicion inicial)
  uint8_t detectado = sensorColor.medirColor();

  Serial.println();
  Serial.println(F("CUBOS ROJOS:"));
  Serial.println(contador_rojo_total);
  Serial.println(F("CUBOS AZULES:"));
  Serial.println(contador_azul_total);
  Serial.println(F("CUBOS VERDE:"));
  Serial.println(contador_verde_total);
  Serial.println();

  if (detectado == NINGUNO) {
    Serial.println(F("============"));
    Serial.println(F("COLOR DETECTADO:"));
    Serial.println(F("NINGUNO"));
    encenderLed(NINGUNO);
    delay(ESPERA_SIN_COLOR_MS);
    return;
  }
  else {
    Serial.println(F("============"));
    Serial.println(F("COLOR DETECTADO:"));
    clasificarCubo(detectado);
    return;
  } 
}