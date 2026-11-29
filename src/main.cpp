#include <Arduino.h>
#include "Config.h"
#include "Motores.h"
#include "Sensores.h"
#include "WebControl.h"

Motores motores;
Sensores sensores;
WebControl web;

// Tarea Núcleo 0: Lectura continua del láser ToF
void tareaToF(void* param) {
  for (;;) {
    sensores.actualizarToF();
    vTaskDelay(pdMS_TO_TICKS(30));
  }
}

// Tarea Núcleo 1: Cerebro y control de motores
void tareaControl(void* param) {
  for (;;) {
    switch (web.modoActual) {
      case MODO_MANUAL:
        motores.mover(web.manualIzq, web.manualDer);
        break;

      case MODO_SUMO:
        if (sensores.detectarBordeSumo()) {
          motores.detener();
        } else if (sensores.hayToF() && sensores.obtenerDistanciaMM() < 600) {
          motores.mover(255, 255); // Embestir rival
        } else {
          motores.mover(135, -135); // Buscar rival
        }
        break;

      case MODO_SIGUELINEAS: {
        int dir = sensores.calcularDireccionLinea();
        const int vel = 110;
        if (dir == -1)      motores.mover(-vel, vel);
        else if (dir == 1)  motores.mover(vel, -vel);
        else if (dir == 0)  motores.mover(vel, vel);
        else                motores.mover(-vel, -vel);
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