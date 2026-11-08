#pragma once
#include <Arduino.h>

// ---------- Sensor TCS3200 ----------
constexpr uint8_t PIN_TCS_S0  = 4;
constexpr uint8_t PIN_TCS_S1  = 5;
constexpr uint8_t PIN_TCS_S2  = 6;
constexpr uint8_t PIN_TCS_S3  = 7;
constexpr uint8_t PIN_TCS_OUT = 8;

// ---------- PCA9685 (I2C: A4 = SDA, A5 = SCL) ----------
constexpr uint8_t  PCA_DIRECCION   = 0x40;
constexpr uint16_t SERVO_FREQ_HZ   = 50;
constexpr uint16_t SERVO_PULSO_MIN = 500;    // µs, ajustar según tu servo
constexpr uint16_t SERVO_PULSO_MAX = 2500;   // µs, ajustar según tu servo

// Canales del PCA9685 asignados a cada articulación
constexpr uint8_t CH_BASE      = 0;
constexpr uint8_t CH_HOMBRO    = 1;
constexpr uint8_t CH_CODO      = 2;
constexpr uint8_t CH_MUNECA_V  = 3;
constexpr uint8_t CH_MUNECA_R  = 4;
constexpr uint8_t CH_PINZA     = 5;

// ---------- LCD ----------
constexpr uint8_t LCD_COLUMNAS = 16;
constexpr uint8_t LCD_FILAS    = 2;