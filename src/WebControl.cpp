#include "WebControl.h"

static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
  <title>Control Robot Siaivo</title>
  <style>
    body { font-family: sans-serif; background: #121212; color: white; text-align: center; margin: 0; padding: 15px; user-select: none; }
    h2 { margin-bottom: 10px; color: #00e676; }
    .modos { display: flex; flex-wrap: wrap; justify-content: center; gap: 8px; margin-bottom: 20px; }
    button { padding: 12px 15px; font-size: 15px; border: none; border-radius: 10px; background: #2c2c2c; color: white; font-weight: bold; }
    button.activo { background: #00e676; color: #000; }
    button.sumo-activo { background: #ff5252; color: #fff; }
    button.cal-activo { background: #ffb300; color: #000; }
    .pad { display: grid; grid-template-columns: repeat(3, 85px); grid-template-rows: repeat(3, 85px); gap: 12px; justify-content: center; margin-top: 15px; }
    .btn-dir { background: #1e88e5; font-size: 26px; border-radius: 16px; touch-action: manipulation; }
    .btn-dir:active { background: #64b5f6; transform: scale(0.95); }
    .stop { background: #e53935; font-size: 18px; }
    #estado { margin-top: 15px; font-size: 14px; color: #aaa; }
  </style>
</head>
<body>
  <h2>Siaivo Control</h2>
  <div class="modos">
    <button id="btn-manual" class="activo" onclick="setModo('MANUAL')">Manual</button>
    <button id="btn-sumo" onclick="setModo('SUMO')">Modo Sumo</button>
    <button id="btn-linea" onclick="setModo('LINEA')">Siguelíneas</button>
    <button id="btn-cal" onclick="setModo('CALIBRAR')">Calibrar Línea</button>
  </div>
  <div class="pad">
    <div></div>
    <button class="btn-dir" ontouchstart="mover('F')" ontouchend="mover('S')" onmousedown="mover('F')" onmouseup="mover('S')">▲</button>
    <div></div>
    <button class="btn-dir" ontouchstart="mover('L')" ontouchend="mover('S')" onmousedown="mover('L')" onmouseup="mover('S')">◄</button>
    <button class="btn-dir stop" onclick="mover('S')">STOP</button>
    <button class="btn-dir" ontouchstart="mover('R')" ontouchend="mover('S')" onmousedown="mover('R')" onmouseup="mover('S')">►</button>
    <div></div>
    <button class="btn-dir" ontouchstart="mover('B')" ontouchend="mover('S')" onmousedown="mover('B')" onmouseup="mover('B')">▼</button>
    <div></div>
  </div>
  <div id="estado">Listo en Modo Manual</div>
  <script>
    let ws = new WebSocket(`ws://${window.location.hostname}/ws`);
    ws.onmessage = (e) => { document.getElementById('estado').innerText = e.data; };
    function setModo(m) {
      ws.send("MODO:" + m);
      document.querySelectorAll('.modos button').forEach(b => b.classList.remove('activo', 'sumo-activo', 'cal-activo'));
      if(m === 'MANUAL') document.getElementById('btn-manual').classList.add('activo');
      if(m === 'SUMO') document.getElementById('btn-sumo').classList.add('sumo-activo');
      if(m === 'LINEA') document.getElementById('btn-linea').classList.add('activo');
      if(m === 'CALIBRAR') document.getElementById('btn-cal').classList.add('cal-activo');
    }
    function mover(dir) { ws.send("DIR:" + dir); }
  </script>
</body>
</html>
)rawliteral";

WebControl::WebControl() : _server(80), _ws("/ws") {}

void WebControl::iniciar() {
  WiFi.softAP(SSID_ROBOT, PASS_ROBOT);
  _ws.onEvent([this](AsyncWebSocket* s, AsyncWebSocketClient* c, AwsEventType type, void* arg, uint8_t* data, size_t len) {
    this->_procesarMensaje(type, data, len);
  });
  _server.addHandler(&_ws);
  _server.on("/", HTTP_GET, [](AsyncWebServerRequest* req) {
    req->send_P(200, "text/html", INDEX_HTML);
  });
  _server.begin();
}

void WebControl::_procesarMensaje(AwsEventType type, uint8_t* data, size_t len) {
  if (type == WS_EVT_DATA) {
    String msg = "";
    for (size_t i = 0; i < len; i++) msg += (char)data[i];

    if (msg.startsWith("MODO:")) {
      if (msg == "MODO:MANUAL")        { modoActual = MODO_MANUAL; manualIzq = 0; manualDer = 0; enviarEstado("Modo Manual activo"); }
      else if (msg == "MODO:SUMO")     { modoActual = MODO_SUMO; enviarEstado("Modo Sumo activo"); }
      else if (msg == "MODO:LINEA")    { modoActual = MODO_SIGUELINEAS; enviarEstado("Modo Siguelíneas activo"); }
      else if (msg == "MODO:CALIBRAR") { modoActual = MODO_CALIBRAR; }
    } 
    else if (msg.startsWith("DIR:") && modoActual == MODO_MANUAL) {
      char dir = msg.charAt(4);
      if (dir == 'F')      { manualIzq = 200;  manualDer = 200; }
      else if (dir == 'B') { manualIzq = -180; manualDer = -180; }
      else if (dir == 'L') { manualIzq = -160; manualDer = 160; }
      else if (dir == 'R') { manualIzq = 160;  manualDer = -160; }
      else                 { manualIzq = 0;    manualDer = 0; }
    }
  } else if (type == WS_EVT_DISCONNECT && modoActual == MODO_MANUAL) {
    manualIzq = 0; manualDer = 0;
  }
}

void WebControl::limpiarClientes() { _ws.cleanupClients(); }
void WebControl::enviarEstado(const String& mensaje) { _ws.textAll(mensaje); }