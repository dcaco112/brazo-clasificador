#pragma once
#include <Arduino.h>

// ---------- Pines ----------
constexpr uint8_t PIN_BOTON = 2;  

constexpr uint8_t PIN_SENSOR_S0 = 4;
constexpr uint8_t PIN_SENSOR_S1 = 5;
constexpr uint8_t PIN_SENSOR_S2 = 6;
constexpr uint8_t PIN_SENSOR_S3 = 7;
constexpr uint8_t PIN_SENSOR_OUT = 8;

constexpr uint8_t PIN_LED_ROJO = 10;
constexpr uint8_t PIN_LED_VERDE = 11;
constexpr uint8_t PIN_LED_AZUL = 12;
constexpr uint8_t PIN_LED_AMARILLO = 13;  // Color no reconocido

constexpr uint8_t PIN_LCD_SDA = SDA;
constexpr uint8_t PIN_LCD_SCL = SCL; 

constexpr uint8_t PIN_SCL_DRIVER = SDA;
constexpr uint8_t PIN_SDA_DRIVER = SCL;

// ---------- Servos (SG90, 180 grados) ----------  
constexpr uint16_t FRECUENCIA_SERVO_HZ = 50;
constexpr uint16_t PULSO_MIN = 600;   // Pulso para 0 grados.
constexpr uint16_t PULSO_MAX = 2400;  // Pulso para 180 grados.

// El numero de cada servo (CON NOMBRE DE ARTICULACIÓN)
enum Articulacion : uint8_t {
  ART_BASE = 0,
  ART_HOMBRO,
  ART_CODO,
  ART_PINZA
};
constexpr uint8_t NUM_SERVOS = 4;

// Limites seguros por articulacion
constexpr uint8_t ANGULO_MIN[NUM_SERVOS] = {0, 0, 0, 0};
constexpr uint8_t ANGULO_MAX[NUM_SERVOS] = {180, 180, 180, 180};
constexpr uint8_t POS_INICIAL[NUM_SERVOS] = {90, 90, 170, 160};

// Pinza.
constexpr uint8_t PINZA_ABIERTA_GRADOS = 140;
constexpr uint8_t PINZA_CERRADA_GRADOS = 160;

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
 {{35, POS_INICIAL[ART_HOMBRO], POS_INICIAL[ART_CODO]}},   // SOBRE_RECOGIDA
 {{35, POS_INICIAL[ART_HOMBRO], 90}},   // RECOGIDA
 {{160, POS_INICIAL[ART_HOMBRO], POS_INICIAL[ART_CODO]}},   // SOBRE_ROJO
 {{160, POS_INICIAL[ART_HOMBRO], 90}},   // ROJO
 {{130, POS_INICIAL[ART_HOMBRO], POS_INICIAL[ART_CODO]}},  // SOBRE_AZUL
 {{130, POS_INICIAL[ART_HOMBRO], 90}},  // AZUL
 {{70, POS_INICIAL[ART_HOMBRO], POS_INICIAL[ART_CODO]}},  // SOBRE_VERDE
 {{70, POS_INICIAL[ART_HOMBRO], 90}}  // VERDE
};


// Valores de cada unos de los colores (SENSOR TCS320)

enum idColores : uint8_t {
  ROJO = 0,
  AZUL,
  VERDE,
  NINGUNO
};

struct Colores {
  uint8_t valores[NINGUNO];
};

constexpr Colores COLORES[NINGUNO] = {
  {{0, 0, 0}},
  {{1, 1, 1}},
  {{2, 2, 2}}
};

struct RangoColor {
    uint16_t rMin, rMax, aMin, aMax, vMin, vMax;
};

//                                  r        a        v
// Clasificación por proporciones (valores x100). Funciona aunque cambie la luz.
constexpr uint16_t AZUL_AR_MAX  = 115;  // a/r <= 1.15  (azul 1.00, resto >= 1.29)
constexpr uint16_t AZUL_VA_MIN  = 85;   // v/a >= 0.85  (azul 0.92, resto <= 0.82)
constexpr uint16_t ROJO_AR_MIN  = 150;  // a/r >= 1.50  (rojo 1.63-1.67, ninguno <= 1.37)
constexpr uint16_t VERDE_AR_MIN = 120;  // a/r >= 1.20
constexpr uint16_t VERDE_AR_MAX = 132;  // a/r <= 1.32  (verde 1.29, ninguno >= 1.35)

static uint8_t clasificar(uint16_t r, uint16_t a, uint16_t v) {
    if (r == 0 || a == 0) return NINGUNO;                       // pulseIn agotó el tiempo
    if (r > 2000 || a > 2000 || v > 2000) return NINGUNO;       // sensor apagado o sin señal

    long ar = (long)a * 100 / r;
    long va = (long)v * 100 / a;

    if (ar <= AZUL_AR_MAX && va >= AZUL_VA_MIN) return AZUL;
    if (ar >= ROJO_AR_MIN) return ROJO;
    if (ar >= VERDE_AR_MIN && ar <= VERDE_AR_MAX) return VERDE;
    return NINGUNO;
}

// ---------- Parametros de tiempo ----------
constexpr unsigned long ESPERA_SIN_COLOR_MS = 1000;  // Espera entre intentos si no hay cubo
constexpr unsigned long ASENTAR_PINZA_MS = 500;     // Tiempo para que la pinza termine de cerrar/abrir
constexpr unsigned long ANTIREBOTE_MS = 50;         // Antirrebote del boton
