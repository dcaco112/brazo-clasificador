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

constexpr uint8_t PIN_SCL_DRIVER = SCL;
constexpr uint8_t PIN_SDA_DRIVER = SDA;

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
constexpr uint8_t POS_INICIAL[NUM_SERVOS] = {90, 85, 170, 160};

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
  POSE_ROJO2,
  POSE_ROJO3,
  POSE_SOBRE_AZUL,
  POSE_AZUL,
  POSE_AZUL2,
  POSE_AZUL3,
  POSE_SOBRE_VERDE,
  POSE_VERDE,
  POSE_VERDE2,
  POSE_VERDE3,
  NUM_POSES
};

// Posiciones de entrega por color. Se rotan para no encimar cubos.
constexpr uint8_t POSICIONES_POR_ZONA = 3;
constexpr IdPose DESTINOS_ROJO[POSICIONES_POR_ZONA]  = {POSE_ROJO,  POSE_ROJO2, POSE_ROJO3};
constexpr IdPose DESTINOS_AZUL[POSICIONES_POR_ZONA]  = {POSE_AZUL,  POSE_AZUL2, POSE_AZUL3};
constexpr IdPose DESTINOS_VERDE[POSICIONES_POR_ZONA] = {POSE_VERDE, POSE_VERDE2, POSE_VERDE3};

struct Pose {
  uint8_t angulos[ART_PINZA];  // Orden: base, hombro, codo
};

constexpr Pose POSES[NUM_POSES] = {
 {{POS_INICIAL[ART_BASE], POS_INICIAL[ART_HOMBRO], POS_INICIAL[ART_CODO]}}, // REPOSO
 {{35, POS_INICIAL[ART_HOMBRO], POS_INICIAL[ART_CODO]}},   // SOBRE_RECOGIDA
 {{35, 135, 98}},   // RECOGIDA
 {{150, POS_INICIAL[ART_HOMBRO], POS_INICIAL[ART_CODO]}},   // SOBRE_ROJO
 {{150, 110, 100}},   // ROJO 1
 {{150, 110, 98}},    // ROJO 2
 {{150, 110, 86}},   // ROJO 3
 {{110, POS_INICIAL[ART_HOMBRO], POS_INICIAL[ART_CODO]}},  // SOBRE_AZUL
 {{110, 135, 102}},   // AZUL 1
 {{110, 135, 100}},   // AZUL 2
 {{110, 135, 98}},    // AZUL 3
 {{70, POS_INICIAL[ART_HOMBRO], POS_INICIAL[ART_CODO]}},  // SOBRE_VERDE
 {{70, 135, 108}},  //VERDE 1
 {{70, 135, 106}},   // VERDE 2
 {{70, 135, 104}}   // VERDE 3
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


// Clasificación por caída respecto al fondo.
// Caída % = (fondo - lectura) * 100 / fondo.
constexpr uint8_t CAIDA_MIN_PCT   = 15;  // el canal que más cae debe caer al menos esto (negro ~8, colores >= 24)
constexpr uint8_t MARGEN_PCT      = 4;   // ventaja mínima sobre el 2º canal (mínimo observado: 7)
constexpr uint8_t CAIDA_FONDO_PCT = 3;   // si cae menos que esto, es vacío y el fondo sigue a la luz

static uint8_t clasificar(uint16_t r, uint16_t a, uint16_t v) {
    static uint16_t fondo[3] = {0, 0, 0};  // r, a, v con el punto vacío
    const uint16_t lectura[3] = {r, a, v};

    // Primera lectura = fondo. (Crea una referencia de fondo, para el resto de colores)
    if (fondo[0] == 0) {
        for (uint8_t i = 0; i < 3; i++) fondo[i] = lectura[i];
        return NINGUNO;
    }

    long caida[3];
    for (uint8_t i = 0; i < 3; i++) {
        caida[i] = ((long)fondo[i] - lectura[i]) * 100 / fondo[i];
    }

    uint8_t mejor = 0;
    for (uint8_t i = 1; i < 3; i++) if (caida[i] > caida[mejor]) mejor = i;

    long segundo = -1000;
    for (uint8_t i = 0; i < 3; i++) if (i != mejor && caida[i] > segundo) segundo = caida[i];

    if (caida[mejor] < CAIDA_MIN_PCT) {
        // Vacío o cubo negro. Solo si es claramente vacío, el fondo sigue a la luz.
        if (caida[mejor] < CAIDA_FONDO_PCT) {
            for (uint8_t i = 0; i < 3; i++) {
                fondo[i] = ((long)fondo[i] * 9 + lectura[i]) / 10;
            }
        }
        return NINGUNO;
    }

    if (caida[mejor] - segundo < MARGEN_PCT) return NINGUNO;    // empate: no adivinar

    return mejor;  // 0=r, 1=a, 2=v coincide con ROJO, AZUL, VERDE
}

// ---------- Parametros de tiempo ----------
constexpr unsigned long ESPERA_SIN_COLOR_MS = 1500;  
constexpr unsigned long ASENTAR_PINZA_MS = 700;     
constexpr unsigned long PAUSA_ENTRE_POSES_MS = 700;