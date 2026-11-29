#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <VL53L1X.h>

class Sensores {
public:
  void iniciar();
  void actualizarToF();
  uint16_t obtenerDistanciaMM() const;
  bool hayToF() const;

  void calibrarLinea();
  bool detectarBordeSumo();
  int calcularDireccionLinea(); // Devuelve: -1 (izq), 0 (centro), 1 (der), 2 (perdida)

private:
  VL53L1X _tof;
  bool _tofOk = false;
  volatile uint16_t _distanciaMM = 9999;

  float _maximo[8] = {0};
  float _minimo[8] = {4095, 4095, 4095, 4095, 4095, 4095, 4095, 4095};
  float _umbral[8] = {2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000};
};