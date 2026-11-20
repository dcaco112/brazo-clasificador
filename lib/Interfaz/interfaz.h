#pragma once

#include "Config.h"
#include <LiquidCrystal_I2C.h>

class Interfaz {
    public:
    Interfaz();

    void iniciar();

    void mostrarLCD(const __FlashStringHelper* linea1, const __FlashStringHelper* linea2 = nullptr);
    
    private:
    LiquidCrystal_I2C lcd;
};