#pragma once
#include <Arduino.h>

class Motores {
public:
  void iniciar();
  void mover(int velIzq, int velDer);
  void detener();
};