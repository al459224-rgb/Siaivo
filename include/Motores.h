#pragma once
#include <Arduino.h>

class Motores {
public:
  void iniciar();
  void delante(int velocidad);
  void atras(int velocidad);
  void izquierda(int velocidad);
  void derecha(int velocidad);
  void detener();
};