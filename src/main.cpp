#include <Arduino.h>
#include "Config.h"
#include "Motores.h"
#include "Sensores.h"
#include "WebControl.h"

Motores motores;
Sensores sensores;
WebControl web;

void tareaToF(void* param) {
  for (;;) {
    sensores.actualizarToF();
    vTaskDelay(pdMS_TO_TICKS(30));
  }
}

void tareaControl(void* param) {
  for (;;) {
    switch (web.modoActual) {
      case MODO_MANUAL:
        if (web.manualIzq > 0 && web.manualDer > 0)        motores.delante(200);
        else if (web.manualIzq < 0 && web.manualDer < 0)   motores.atras(180);
        else if (web.manualIzq < 0 && web.manualDer > 0)   motores.izquierda(160);
        else if (web.manualIzq > 0 && web.manualDer < 0)   motores.derecha(160);
        else                                               motores.detener();
        break;

      case MODO_SUMO:
        if (sensores.detectarBordeSumo()) {
          motores.detener();
        } else if (sensores.hayToF() && sensores.obtenerDistanciaMM() < 600) {
          motores.delante(255); // Embestir rival
        } else {
          motores.derecha(140); // Girar buscando rival
        }
        break;

      case MODO_SIGUELINEAS: {
        int dir = sensores.calcularDireccionLinea();
        const int velocidad = 100;
        if (dir == -1)      motores.izquierda(velocidad);
        else if (dir == 1)  motores.derecha(velocidad);
        else if (dir == 0)  motores.delante(velocidad);
        else                motores.atras(velocidad);
        break;
      }

      case MODO_CALIBRAR:
        motores.detener();
        web.enviarEstado("Calibrando... Mueve el robot por línea y fondo (5 seg)");
        sensores.calibrarLinea();
        web.enviarEstado("¡Calibración lista!");
        web.modoActual = MODO_MANUAL;
        break;
    }
    vTaskDelay(pdMS_TO_TICKS(15));
  }
}

void setup() {
  Serial.begin(115200);
  motores.iniciar();
  sensores.iniciar();
  web.iniciar();

  xTaskCreatePinnedToCore(tareaToF, "ToF", 4096, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(tareaControl, "Control", 4096, NULL, 2, NULL, 1);
}

void loop() {
  web.limpiarClientes();
  vTaskDelay(pdMS_TO_TICKS(500));
}