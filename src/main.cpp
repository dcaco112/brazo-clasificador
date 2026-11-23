#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

#include "Config.h"
#include "Brazo.h"
#include "SensorColor.h"
#include "interfaz.h"

Brazo brazo;
Interfaz interfaz;
SensorColor sensorColor;

// ---------- Parametros de tiempo ----------
constexpr unsigned long ESPERA_SIN_COLOR_MS = 500;  // Espera entre intentos si no hay cubo
constexpr unsigned long ASENTAR_PINZA_MS = 300;     // Tiempo para que la pinza termine de cerrar/abrir
constexpr unsigned long ANTIREBOTE_MS = 50;         // Antirrebote del boton

// ---------- Estado del sistema ----------
// encendidoSolicitado lo cambia el boton (interrupcion).
// sistemaEncendido es el estado real; solo cambia entre ciclos.
volatile bool encendidoSolicitado = false;
volatile unsigned long ultimoCambioBoton = 0;
bool sistemaEncendido = false;

// ---------- Boton (interrupcion) ----------
// Boton con resistencia externa: presionado = HIGH (5V), suelto = LOW (0V).
// Se usa interrupcion para no perder pulsaciones mientras el brazo esta
// moviendose (los movimientos son bloqueantes).
void botonISR() {
  unsigned long ahora = millis();
  if (ahora - ultimoCambioBoton < ANTIREBOTE_MS) return;  // Ignora rebotes
  ultimoCambioBoton = ahora;

  if (digitalRead(PIN_BOTON) == HIGH) {  // Solo cuenta al presionar, no al soltar
    encendidoSolicitado = !encendidoSolicitado;
  }
}

// ---------- Funciones auxiliares ----------
void imprimirColor(uint8_t c) {
  if (c == ROJO) {Serial.println(F("Rojo"));}
  else if (c == AZUL) {Serial.println(F("Azul"));}
  else if (c == VERDE) {Serial.println(F("Verde"));}
  else {Serial.println(F("No hay color detectado"));}
}

void actualizarPantalla(uint8_t c) {
  if (c == ROJO){interfaz.mostrarLCD(F("Color:"), F("Rojo"));}
  else if (c == AZUL){interfaz.mostrarLCD(F("Color:"), F("Azul"));}
  else if (c == VERDE){interfaz.mostrarLCD(F("Color:"), F("Verde"));}
  else {interfaz.mostrarLCD(F("Color:"), F("Ninguno"));}
}

// ---------- Encendido / apagado ----------
void encenderSistema() {
  Serial.println(F("Sistema ENCENDIDO"));
  interfaz.mostrarLCD(F("Sistema ON"), F("Iniciando..."));

  // Despierta el sensor (S0=H, S1=L -> escala de frecuencia 20%)
  digitalWrite(PIN_SENSOR_S0, HIGH);
  digitalWrite(PIN_SENSOR_S1, LOW);
  delay(100);

  brazo.irAPose(POSE_REPOSO);
  brazo.abrirPinza();

  sistemaEncendido = true;
  interfaz.mostrarLCD(F("Buscando cubo"), F("..."));
}

void apagarSistema() {
  Serial.println(F("Sistema en REPOSO"));
  interfaz.mostrarLCD(F("Apagando..."), F("Volviendo a inicio"));

  brazo.irAPose(POSE_REPOSO);
  interfaz.apagarLeds();

  // Sensor en power down (S0=L, S1=L): no mide nada
  digitalWrite(PIN_SENSOR_S0, LOW);
  digitalWrite(PIN_SENSOR_S1, LOW);

  sistemaEncendido = false;
  interfaz.mostrarLCD(F("Sistema en"), F("reposo"));
}

// ---------- Clasificacion ----------
// Recoge el cubo en el punto de recogida y lo deja en la zona del color.
void clasificarCubo(uint8_t c) {
  IdPose sobreDestino;
  IdPose destino;

  switch (c) {
    case ROJO:  sobreDestino = POSE_SOBRE_ROJO;  destino = POSE_ROJO;  break;
    case AZUL:  sobreDestino = POSE_SOBRE_AZUL;  destino = POSE_AZUL;  break;
    case VERDE: sobreDestino = POSE_SOBRE_VERDE; destino = POSE_VERDE; break;
    default: return;
  }

  interfaz.encenderLed(c);
  actualizarPantalla(c);

  // 1. Recoger
  brazo.abrirPinza();
  brazo.irAPose(POSE_SOBRE_RECOGIDA);
  brazo.irAPose(POSE_RECOGIDA);
  brazo.cerrarPinza();
  delay(ASENTAR_PINZA_MS);
  brazo.irAPose(POSE_SOBRE_RECOGIDA);

  // 2. Llevar a la zona de clasificacion
  brazo.irAPose(sobreDestino);
  brazo.irAPose(destino);

  // 3. Soltar
  brazo.abrirPinza();
  delay(ASENTAR_PINZA_MS);
  brazo.irAPose(sobreDestino);

  // 4. Regresar a la posicion inicial
  brazo.irAPose(POSE_REPOSO);

  interfaz.apagarLeds();
  interfaz.mostrarLCD(F("Buscando cubo"), F("..."));
}

// ---------- Setup / Loop ----------
void setup() {
  Serial.begin(115200);
  pinMode(PIN_SENSOR_S0, OUTPUT);
  pinMode(PIN_SENSOR_S1, OUTPUT);
  pinMode(PIN_SENSOR_S2, OUTPUT);
  pinMode(PIN_SENSOR_S3, OUTPUT);
  pinMode(PIN_SENSOR_OUT, INPUT);

  // El sensor inicia apagado (power down) hasta que se presione el boton
  digitalWrite(PIN_SENSOR_S0, LOW);
  digitalWrite(PIN_SENSOR_S1, LOW);

  // Boton con resistencia pull-down externa
  pinMode(PIN_BOTON, INPUT);
  attachInterrupt(digitalPinToInterrupt(PIN_BOTON), botonISR, CHANGE);

  interfaz.iniciar();
  brazo.iniciar();  // Deja el brazo en la posicion inicial
  interfaz.mostrarLCD(F("Brazo robotico"), F("Listo"));
  delay(1000);
  interfaz.mostrarLCD(F("Sistema en"), F("reposo"));
}

void loop() {
  // 1. Atiende cambios de estado pedidos por el boton (solo entre ciclos)
  if (encendidoSolicitado != sistemaEncendido) {
    if (encendidoSolicitado) {
      encenderSistema();
    } else {
      apagarSistema();
    }
  }

  // 2. En reposo no se mide ni se mueve nada
  if (!sistemaEncendido) {
    return;
  }

  // 3. Un ciclo: leer color en el punto de recogida (brazo en posicion inicial)
  uint8_t detectado = sensorColor.medirColor();
  imprimirColor(detectado);

  if (detectado == NINGUNO) {
    // Evita parpadeo del LCD: solo lo reescribe si cambio
    static bool pantallaNinguno = false;
    if (!pantallaNinguno) {
      actualizarPantalla(NINGUNO);
      pantallaNinguno = true;
    }
    delay(ESPERA_SIN_COLOR_MS);
    return;
  }

  clasificarCubo(detectado);
  // (el ciclo termina con el brazo en reposo; si se pidio apagar, el
  //  siguiente loop() lo atiende)
}