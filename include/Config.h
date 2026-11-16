#pragma once
#include <Arduino.h>

// ---------- Pines ----------
constexpr uint8_t PIN_BOTON = 2;  

constexpr uint8_t PIN_SENSOR_S0 = 4;
constexpr uint8_t PIN_SENSOR_S1 = 5;
constexpr uint8_t PIN_SENSOR_S2 = 6;
constexpr uint8_t PIN_SENSOR_S3 = 7;
constexpr uint8_t PIN_SENSOR_OUT = 8;
constexpr uint8_t PIN_SENSOR_LED = 9;  // LED de iluminacion del propio sensor

constexpr uint8_t PIN_LED_ROJO = 10;
constexpr uint8_t PIN_LED_VERDE = 11;
constexpr uint8_t PIN_LED_AZUL = 12;
constexpr uint8_t PIN_LED_AMARILLO = 13;  // Color no reconocido

// ---------- I2C ----------
constexpr uint8_t DIRECCION_PCA9685 = 0x40;
constexpr uint8_t DIRECCION_LCD = 0x27;
constexpr uint8_t LCD_COLUMNAS = 16;
constexpr uint8_t LCD_FILAS = 2;

// ---------- Servos (SG90, 180 grados) ----------
constexpr uint16_t FRECUENCIA_SERVO_HZ = 50;
constexpr uint16_t PULSO_MIN = 600;   // Pulso para 0 grados.
constexpr uint16_t PULSO_MAX = 2400;  // Pulso para 180 grados.
constexpr uint8_t RANGO_SERVO_GRADOS = 180; 
constexpr uint8_t PASO_GRADOS = 1;            

// El numero de cada servo (CON NOMBRE DE ARTICULACIÓN)
enum Articulacion : uint8_t {
  ART_BASE = 0,
  ART_HOMBRO,
  ART_CODO,
  ART_PINZA
};
constexpr uint8_t NUM_SERVOS = 4;

// Limites seguros por articulacion
constexpr uint8_t ANGULO_MIN[NUM_SERVOS] = {10, 20, 20, 10};
constexpr uint8_t ANGULO_MAX[NUM_SERVOS] = {170, 160, 160, 170};
constexpr uint8_t POS_INICIAL[NUM_SERVOS] = {90, 90, 90, 90};

// Pinza.
constexpr uint8_t PINZA_ABIERTA_GRADOS = 80;
constexpr uint8_t PINZA_CERRADA_GRADOS = 100;

// ---------- Poses ----------

enum IdPose : uint8_t {
  POSE_REPOSO = 0,
  POSE_SOBRE_RECOGIDA,
  POSE_RECOGIDA,
  POSE_SOBRE_ROJO,
  POSE_ROJO,
  POSE_SOBRE_AZUL,
  POSE_AZUL,
  POSE_SOBRE_VERDE,
  POSE_VERDE,
  NUM_POSES
};

struct Pose {
  uint8_t angulos[ART_PINZA];  // Orden: base, hombro, codo
};

constexpr Pose POSES[NUM_POSES] = {
  {{POS_INICIAL[ART_BASE], POS_INICIAL[ART_HOMBRO], POS_INICIAL[ART_CODO]}},
  {{90, 70, 110}},   // SOBRE_RECOGIDA
  {{90, 110, 70}},   // RECOGIDA
  {{40, 70, 110}},   // SOBRE_ROJO
  {{40, 110, 70}},   // ROJO
  {{140, 70, 110}},  // SOBRE_AZUL
  {{140, 110, 70}},  // AZUL
  {{0, 0, 0}},  // SOBRE_VERDE
  {{0, 0, 0}},  // VERDE
};