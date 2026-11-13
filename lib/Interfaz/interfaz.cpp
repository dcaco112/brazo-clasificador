#include "interfaz.h"
#include <LiquidCrystal_I2C.h>

Interfaz::Interfaz() : lcd (DIRECCION_LCD, LCD_COLUMNAS, LCD_FILAS) {}

void Interfaz::iniciar() {
    lcd.init();
    lcd.backlight();
    lcd.clear();
}

void Interfaz::mostrar(const __FlashStringHelper* linea1, const __FlashStringHelper* linea2 = nullptr) {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(linea1);
    if (linea2 != nullptr) {
        lcd.setCursor(0, 1);
        lcd.print(linea2);
  }
}