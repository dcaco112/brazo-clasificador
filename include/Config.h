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

// El numero de cada articulacion coincide con su canal en el PCA9685
enum Articulacion : uint8_t {
  ART_BASE = 0,
  ART_HOMBRO,
  ART_CODO,
  ART_MUNECA_VERTICAL,
  ART_MUNECA_ROTACION,
  ART_PINZA
};
constexpr uint8_t NUM_SERVOS = 6;

// Limites seguros por articulacion, en el mismo orden que la enumeracion. PROVISIONALES
constexpr uint8_t ANGULO_MIN[NUM_SERVOS] = {10, 20, 20, 10, 0, 60};
constexpr uint8_t ANGULO_MAX[NUM_SERVOS] = {170, 160, 160, 170, 180, 120};
constexpr uint8_t POS_INICIAL[NUM_SERVOS] = {90, 90, 90, 90, 90, 90};

// Pinza. PROVISIONAL: calibrar sin caja antes de cerrarla sobre una
constexpr uint8_t PINZA_ABIERTA_GRADOS = 80;
constexpr uint8_t PINZA_CERRADA_GRADOS = 100;