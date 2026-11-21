#pragma once
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "Config.h"

class Interfaz {
public:
    Interfaz();
    void iniciar();

    // linea2 es opcional
    void mostrarLCD(const __FlashStringHelper* linea1,
                    const __FlashStringHelper* linea2 = nullptr);

    // Enciende solo el LED del color indicado (ROJO, AZUL o VERDE)
    void encenderLed(uint8_t color);
    void apagarLeds();

private:
    LiquidCrystal_I2C lcd;
};