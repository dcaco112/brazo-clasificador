#pragma once

#include "Config.h"

class SensorColor {
    public:
    SensorColor();

    uint8_t medirColor();

    private:
    uint8_t medirRojo();

    uint8_t medirAzul();

    uint8_t medirVerde();
};