#include <ESP32Servo.h>

const int PIN_BASE = 18;
const int PIN_HOMBRO = 19;
const int PIN_CODO = 21;
const int PIN_PINZA = 22;

const int PULSO_MIN_US = 500;
const int PULSO_MAX_US = 2400;
const int POS_CENTRO = 90;

Servo servoBase;
Servo servoHombro;
Servo servoCodo;
Servo servoPinza;

int posBase = POS_CENTRO;
int posHombro = POS_CENTRO;
int posCodo = POS_CENTRO;
int posPinza = POS_CENTRO;

void setup() {
  Serial.begin(115200);
  delay(500);

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  servoBase.setPeriodHertz(50);
  servoHombro.setPeriodHertz(50);
  servoCodo.setPeriodHertz(50);
  servoPinza.setPeriodHertz(50);

  servoBase.attach(PIN_BASE, PULSO_MIN_US, PULSO_MAX_US);
  servoHombro.attach(PIN_HOMBRO, PULSO_MIN_US, PULSO_MAX_US);
  servoCodo.attach(PIN_CODO, PULSO_MIN_US, PULSO_MAX_US);
  servoPinza.attach(PIN_PINZA, PULSO_MIN_US, PULSO_MAX_US);

  centrarServos();

  Serial.println("Brazo robotico listo.");
  Serial.println("Pines: base=GPIO18, hombro=GPIO19, codo=GPIO21, pinza=GPIO22.");
  Serial.println("Comandos: b 60, h 100, c 100, p 135, t, z");
}

void loop() {
  if (Serial.available() > 0) {
    procesarComandoSerial();
  }
}

void procesarComandoSerial() {
  char comando = Serial.read();

  if (comando == '\n' || comando == '\r' || comando == ' ') {
    return;
  }

  if (comando == 't' || comando == 'T') {
    pruebaAutomatica();
    return;
  }

  if (comando == 'z' || comando == 'Z') {
    centrarServos();
    return;
  }

  int angulo = Serial.parseInt();
  angulo = constrain(angulo, 0, 180);

  switch (comando) {
    case 'b':
    case 'B':
      moverBase(angulo);
      break;

    case 'h':
    case 'H':
      moverHombro(angulo);
      break;

    case 'c':
    case 'C':
      moverCodo(angulo);
      break;

    case 'p':
    case 'P':
      moverPinza(angulo);
      break;

    default:
      Serial.println("Comando no reconocido. Usa b, h, c, p, t o z.");
      break;
  }
}

void centrarServos() {
  moverSuave(servoBase, posBase, POS_CENTRO, 12);
  posBase = POS_CENTRO;

  moverSuave(servoHombro, posHombro, POS_CENTRO, 12);
  posHombro = POS_CENTRO;

  moverSuave(servoCodo, posCodo, POS_CENTRO, 12);
  posCodo = POS_CENTRO;

  moverSuave(servoPinza, posPinza, POS_CENTRO, 12);
  posPinza = POS_CENTRO;

  Serial.println("Servos centrados.");
}

void pruebaAutomatica() {
  Serial.println("Prueba hacia el otro lado");

  moverBase(60);
  delay(500);
  moverBase(POS_CENTRO);
  delay(500);

  moverHombro(100);
  delay(500);
  moverHombro(POS_CENTRO);
  delay(500);

  moverCodo(100);
  delay(500);
  moverCodo(POS_CENTRO);
  delay(500);

  moverPinza(135);
  delay(500);
  moverPinza(POS_CENTRO);
  delay(500);

  Serial.println("Prueba terminada.");
}

void moverBase(int angulo) {
  Serial.print("Base -> ");
  Serial.println(angulo);
  moverSuave(servoBase, posBase, angulo, 12);
  posBase = angulo;
}

void moverHombro(int angulo) {
  Serial.print("Hombro -> ");
  Serial.println(angulo);
  moverSuave(servoHombro, posHombro, angulo, 12);
  posHombro = angulo;
}

void moverCodo(int angulo) {
  Serial.print("Codo -> ");
  Serial.println(angulo);
  moverSuave(servoCodo, posCodo, angulo, 12);
  posCodo = angulo;
}

void moverPinza(int angulo) {
  Serial.print("Pinza -> ");
  Serial.println(angulo);
  moverSuave(servoPinza, posPinza, angulo, 12);
  posPinza = angulo;
}

void moverSuave(Servo &servo, int inicio, int fin, int pausaMs) {
  int paso = (inicio <= fin) ? 1 : -1;

  for (int pos = inicio; pos != fin; pos += paso) {
    servo.write(pos);
    delay(pausaMs);
  }

  servo.write(fin);
  delay(pausaMs);
}
