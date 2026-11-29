#include "Sensores.h"
#include "Config.h"

void Sensores::iniciar() {
  pinMode(PIN_IR_EMISOR, OUTPUT);
  digitalWrite(PIN_IR_EMISOR, HIGH);

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  _tof.setTimeout(500);

  if (_tof.init()) {
    _tof.setDistanceMode(VL53L1X::Short);
    _tof.setMeasurementTimingBudget(33000);
    _tof.startContinuous(35);
    _tofOk = true;
    Serial.println("ToF VL53L1X listo.");
  } else {
    Serial.println("Aviso: ToF VL53L1X no detectado.");
  }
}

void Sensores::actualizarToF() {
  if (!_tofOk) return;
  uint16_t lectura = _tof.read();
  _distanciaMM = _tof.timeoutOccurred() ? 9999 : lectura;
}

uint16_t Sensores::obtenerDistanciaMM() const { return _distanciaMM; }
bool Sensores::hayToF() const { return _tofOk; }

void Sensores::calibrarLinea() {
  for (int i = 0; i < 8; i++) {
    _maximo[i] = 0;
    _minimo[i] = 4095;
  }

  for (int j = 0; j < 100; j++) {
    for (int i = 0; i < 8; i++) {
      int val = analogRead(PINES_LINEA[i]);
      if (val > _maximo[i]) _maximo[i] = val;
      if (val < _minimo[i]) _minimo[i] = val;
    }
    vTaskDelay(pdMS_TO_TICKS(50));
  }

  for (int i = 0; i < 8; i++) {
    _umbral[i] = _minimo[i] + (_maximo[i] - _minimo[i]) / 2.0;
  }
}

bool Sensores::detectarBordeSumo() {
  for (int i = 0; i < 8; i++) {
    if (analogRead(PINES_LINEA[i]) < _umbral[i]) return true;
  }
  return false;
}

int Sensores::calcularDireccionLinea() {
  int val[8];
  for (int i = 0; i < 8; i++) val[i] = analogRead(PINES_LINEA[i]);

  if (val[0] > _umbral[0] || val[1] > _umbral[1]) return -1; // Izquierda
  if (val[6] > _umbral[6] || val[7] > _umbral[7]) return 1;  // Derecha
  if (val[2] > _umbral[2] || val[3] > _umbral[3] || val[4] > _umbral[4] || val[5] > _umbral[5]) return 0; // Centro
  return 2; // Línea perdida
}