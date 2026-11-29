#include "Motores.h"
#include "Config.h"

void Motores::iniciar() {
  pinMode(PIN_STBY, OUTPUT);
  digitalWrite(PIN_STBY, HIGH);

  ledcSetup(CH_IN1, 20000, 8); ledcAttachPin(PIN_IN1, CH_IN1);
  ledcSetup(CH_IN2, 20000, 8); ledcAttachPin(PIN_IN2, CH_IN2);
  ledcSetup(CH_IN3, 20000, 8); ledcAttachPin(PIN_IN3, CH_IN3);
  ledcSetup(CH_IN4, 20000, 8); ledcAttachPin(PIN_IN4, CH_IN4);
  detener();
}

void Motores::mover(int velIzq, int velDer) {
  velIzq = constrain(velIzq, -255, 255);
  velDer = constrain(velDer, -255, 255);

  if (velIzq >= 0) { ledcWrite(CH_IN1, velIzq); ledcWrite(CH_IN2, 0); }
  else             { ledcWrite(CH_IN1, 0);      ledcWrite(CH_IN2, -velIzq); }

  if (velDer >= 0) { ledcWrite(CH_IN3, 0);       ledcWrite(CH_IN4, velDer); }
  else             { ledcWrite(CH_IN3, -velDer); ledcWrite(CH_IN4, 0); }
}

void Motores::detener() {
  mover(0, 0);
}