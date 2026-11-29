#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include "Config.h"

class WebControl {
public:
  WebControl();
  void iniciar();
  void limpiarClientes();
  void enviarEstado(const String& mensaje);

  volatile ModoOperacion modoActual = MODO_MANUAL;
  volatile int manualIzq = 0;
  volatile int manualDer = 0;

private:
  AsyncWebServer _server;
  AsyncWebSocket _ws;
  void _procesarMensaje(AwsEventType type, uint8_t* data, size_t len);
};