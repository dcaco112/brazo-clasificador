#pragma once
#include <Arduino.h>
#include <Adafruit_PWMServoDriver.h>
#include "Config.h"

class Brazo {
  public:
  // Constructor
    Brazo();
    // Inicia el driver PCA9685 y deja cada servo en su angulo inicial
    void iniciar();

    void moveTo(uint8_t s, uint8_t g);

    uint8_t getAngulo(uint8_t s);

    void irAPose(IdPose id);

    void abrirPinza();

    void cerrarPinza();

  private:
    uint8_t limitarAngulo(uint8_t s, uint8_t g);
    void escribir(uint8_t s, uint8_t g);

    uint16_t ticks_min;
    uint16_t ticks_max;
    Adafruit_PWMServoDriver servo1;
    uint8_t angulos[NUM_SERVOS];
};