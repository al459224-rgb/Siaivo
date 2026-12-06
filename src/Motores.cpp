#include "Motores.h"
#include "Config.h"

void Motores::iniciar() {
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_IN3, OUTPUT);
  pinMode(PIN_IN4, OUTPUT);
  pinMode(PIN_STBY, OUTPUT);
  digitalWrite(PIN_STBY, HIGH);
  detener();
}

void Motores::delante(int velocidad) {
  int vel1 = constrain((int)(velocidad * FACTOR_MOTOR_1), 0, 90);
  int vel2 = constrain((int)(velocidad * FACTOR_MOTOR_2), 0, 90);

  analogWrite(PIN_IN1, vel1);
  analogWrite(PIN_IN2, 0);
  analogWrite(PIN_IN3, 0);
  analogWrite(PIN_IN4, vel2);
}

void Motores::atras(int velocidad) {
  int vel1 = constrain((int)(velocidad * FACTOR_MOTOR_1), 0, 90);
  int vel2 = constrain((int)(velocidad * FACTOR_MOTOR_2), 0, 90);

  
  analogWrite(PIN_IN1, 0);
  analogWrite(PIN_IN2, vel1);
  analogWrite(PIN_IN3, 0);
  analogWrite(PIN_IN4, vel2);
}

void Motores::izquierda(int velocidad) {
  int vel1 = constrain((int)(velocidad * FACTOR_MOTOR_1), 0, 90);
  int vel2 = constrain((int)(velocidad * FACTOR_MOTOR_2), 0, 90);

  // Corregido para que realmente gire a la izquierda y no a la derecha
  analogWrite(PIN_IN1, 0);
  analogWrite(PIN_IN2, vel1);
  analogWrite(PIN_IN3, vel2);
  analogWrite(PIN_IN4, 0);
}

void Motores::derecha(int velocidad) {
  int vel1 = constrain((int)(velocidad * FACTOR_MOTOR_1), 0, 90);
  int vel2 = constrain((int)(velocidad * FACTOR_MOTOR_2), 0, 90);

  analogWrite(PIN_IN1, vel1);
  analogWrite(PIN_IN2, 0);
  analogWrite(PIN_IN3, vel2);
  analogWrite(PIN_IN4, 0);
}

void Motores::detener() {
  analogWrite(PIN_IN1, 0);
  analogWrite(PIN_IN2, 0);
  analogWrite(PIN_IN3, 0);
  analogWrite(PIN_IN4, 0);
}