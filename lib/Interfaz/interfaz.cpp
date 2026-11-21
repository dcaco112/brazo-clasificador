#include "interfaz.h"

Interfaz::Interfaz() : lcd(0x27, 16, 2) {}

void Interfaz::iniciar() {
    lcd.init();
    lcd.backlight();
    lcd.clear();

    pinMode(PIN_LED_ROJO, OUTPUT);
    pinMode(PIN_LED_AZUL, OUTPUT);
    pinMode(PIN_LED_VERDE, OUTPUT);
    apagarLeds();
}

void Interfaz::mostrarLCD(const __FlashStringHelper* linea1, const __FlashStringHelper* linea2) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(linea1);
    if (linea2 != nullptr) {
        lcd.setCursor(0, 1);
        lcd.print(linea2);
    }
}

void Interfaz::encenderLed(uint8_t color) {
    apagarLeds();
    if (color == ROJO)       digitalWrite(PIN_LED_ROJO, HIGH);
    else if (color == AZUL)  digitalWrite(PIN_LED_AZUL, HIGH);
    else if (color == VERDE) digitalWrite(PIN_LED_VERDE, HIGH);
}

void Interfaz::apagarLeds() {
    digitalWrite(PIN_LED_ROJO, LOW);
    digitalWrite(PIN_LED_AZUL, LOW);
    digitalWrite(PIN_LED_VERDE, LOW);
}