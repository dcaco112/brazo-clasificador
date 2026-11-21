#pragma once

#include "Config.h"

class SensorColor {
    public:
    SensorColor();

    uint8_t medirColor();

    private:
    uint16_t medirRojo();

    uint16_t medirAzul();

    uint16_t medirVerde();
};