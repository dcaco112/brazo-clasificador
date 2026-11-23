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
constexpr uint8_t ANGULO_MIN[NUM_SERVOS] = {0, 30, 20, 10};
constexpr uint8_t ANGULO_MAX[NUM_SERVOS] = {180, 110, 160, 170};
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
constexpr uint16_t ROJO_AR_MIN  = 125;  // a/r >= 1.25  (rojo 1.33-1.35, nada 1.17)
constexpr uint16_t VERDE_VA_MAX = 106;  // v/a <= 1.06  (verde 1.02-1.03, nada >= 1.09)
constexpr uint16_t AZUL_AR_MAX  = 103;  // a/r <= 1.03  (azul 0.96, verde >= 1.09)
constexpr uint16_t AZUL_VA_MIN  = 113;  // v/a >= 1.13  (azul 1.16-1.17, nada <= 1.11)

static uint8_t clasificar(uint16_t r, uint16_t a, uint16_t v) {
    if (r == 0 || a == 0) return NINGUNO;      // pulseIn agotó el tiempo

    long ar = (long)a * 100 / r;
    long va = (long)v * 100 / a;

    if (ar >= ROJO_AR_MIN) return ROJO;
    if (va <= VERDE_VA_MAX) return VERDE;
    if (ar <= AZUL_AR_MAX && va >= AZUL_VA_MIN) return AZUL;
    return NINGUNO;
}

// ---------- Parametros de tiempo ----------
constexpr unsigned long ESPERA_SIN_COLOR_MS = 1000;  // Espera entre intentos si no hay cubo
constexpr unsigned long ASENTAR_PINZA_MS = 500;     // Tiempo para que la pinza termine de cerrar/abrir
constexpr unsigned long ANTIREBOTE_MS = 50;         // Antirrebote del boton
