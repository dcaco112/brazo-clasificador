#include "SensorColor.h"

SensorColor::SensorColor() {};

uint8_t SensorColor::medirColor() {
    uint16_t r = medirRojo();
    delay(15);
    uint16_t a = medirAzul();
    delay(15);
    uint16_t v = medirVerde();
    delay(15);

    Serial.print(F("r "));
    Serial.print(r);
    Serial.print(F("--- a "));
    Serial.print(a);
    Serial.print(F("--- v "));
    Serial.println(v);

    if (coincide(r, a, v, RANGO_ROJO))  return ROJO;
    if (coincide(r, a, v, RANGO_AZUL))  return AZUL;
    if (coincide(r, a, v, RANGO_VERDE)) return VERDE;
    return NINGUNO;
}

uint16_t SensorColor::medirRojo() {
    long suma = 0;
    uint8_t muestras = 10;

    digitalWrite(PIN_SENSOR_S2, LOW);
    digitalWrite(PIN_SENSOR_S3, LOW);

    for(uint8_t i = 0; i < muestras; i++) {
        suma += pulseIn(PIN_SENSOR_OUT, LOW);
        delay(1);
    }

    return (uint16_t)(suma / muestras);
}

uint16_t SensorColor::medirAzul() {
    long suma = 0;
    uint8_t muestras = 10;

    digitalWrite(PIN_SENSOR_S2, LOW);
    digitalWrite(PIN_SENSOR_S3, HIGH);

    for(uint8_t i = 0; i < muestras; i++) {
        suma += pulseIn(PIN_SENSOR_OUT, LOW);
        delay(1);
    }

    return (uint16_t) (suma / muestras);
}

uint16_t SensorColor::medirVerde() {
    long suma = 0;
    uint8_t muestras = 10;

    digitalWrite(PIN_SENSOR_S2, HIGH);
    digitalWrite(PIN_SENSOR_S3, HIGH);

    for(uint8_t i = 0; i < muestras; i++) {
        suma += pulseIn(PIN_SENSOR_OUT, LOW);
        delay(1);
    }

    return (uint16_t) (suma / muestras);
}
