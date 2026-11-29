#include <Arduino.h>
#include <Wire.h>

// --- CONFIGURACIÓN DE PINES (Ajustar a tu placa ESP32-S3) ---
const int PIN_SDA = 8;
const int PIN_SCL = 9;

// Pines y canales PWM para Driver de Motores (ej. TB6612FNG)
const int PWMA = 4, AIN1 = 5, AIN2 = 6;
const int PWMB = 15, BIN1 = 16, BIN2 = 17;
const int CANAL_PWM_A = 0;
const int CANAL_PWM_B = 1;

// --- VARIABLES COMPARTIDAS ENTRE NÚCLEOS ---
struct DatosSensores {
  uint16_t distIzquierda;
  uint16_t distCentro;
  uint16_t distDerecha;
};

DatosSensores estadoEntorno = {999, 999, 999};
SemaphoreHandle_t mutexSensores; // Candado para acceso seguro a los datos

// --- ESTADOS DEL ROBOT ---
enum EstadoRobot { AVANZANDO, ESQUIVANDO_IZQ, ESQUIVANDO_DER, RETROCEDIENDO };
EstadoRobot estadoActual = AVANZANDO;

// =========================================================================
// TAREA 1 (NÚCLEO 0): Lectura continua de sensores
// =========================================================================
void tareaSensores(void *parameter) {
  for (;;) {
    // 1. Aquí lees tus sensores ToF (valores de prueba mientras conectas hardware)
    uint16_t lecturaIzq = 350; // Sustituir por sensorIzq.read()
    uint16_t lecturaCen = 180; // Sustituir por sensorCen.read()
    uint16_t lecturaDer = 400; // Sustituir por sensorDer.read()

    // 2. Guardamos los datos bloqueando brevemente el mutex
    if (xSemaphoreTake(mutexSensores, portMAX_DELAY) == pdTRUE) {
      estadoEntorno.distIzquierda = lecturaIzq;
      estadoEntorno.distCentro = lecturaCen;
      estadoEntorno.distDerecha = lecturaDer;
      xSemaphoreGive(mutexSensores);
    }

    // Frecuencia de muestreo: ~20 Hz (cada 50 ms)
    vTaskDelay(pdMS_TO_TICKS(50)); 
  }
}

// =========================================================================
// FUNCIONES AUXILIARES DE MOTORES (Compatible con PlatformIO / Arduino 2.x)
// =========================================================================
void moverMotores(int velIzq, int velDer) {
  // Motor Izquierdo
  digitalWrite(AIN1, velIzq >= 0 ? HIGH : LOW);
  digitalWrite(AIN2, velIzq >= 0 ? LOW : HIGH);
  ledcWrite(CANAL_PWM_A, constrain(abs(velIzq), 0, 255));

  // Motor Derecho
  digitalWrite(BIN1, velDer >= 0 ? HIGH : LOW);
  digitalWrite(BIN2, velDer >= 0 ? LOW : HIGH);
  ledcWrite(CANAL_PWM_B, constrain(abs(velDer), 0, 255));
}

// =========================================================================
// TAREA 2 (NÚCLEO 1): Toma de decisiones y control de motores
// =========================================================================
void tareaNavegacion(void *parameter) {
  DatosSensores copiaLocal;
  const uint16_t UMBRAL_FRENADO = 200; // en milímetros

  for (;;) {
    // 1. Copiamos los últimos datos de los sensores de forma segura
    if (xSemaphoreTake(mutexSensores, portMAX_DELAY) == pdTRUE) {
      copiaLocal = estadoEntorno;
      xSemaphoreGive(mutexSensores);
    }

    // 2. Máquina de estados finitos (Lógica de autonomía)
    if (copiaLocal.distCentro < UMBRAL_FRENADO) {
      // Obstáculo delante: giramos hacia donde haya más espacio libre
      if (copiaLocal.distIzquierda > copiaLocal.distDerecha) {
        estadoActual = ESQUIVANDO_IZQ;
      } else {
        estadoActual = ESQUIVANDO_DER;
      }
    } else {
      estadoActual = AVANZANDO;
    }

    // 3. Ejecución de velocidades según el estado
    switch (estadoActual) {
      case AVANZANDO:
        moverMotores(180, 180);
        break;
      case ESQUIVANDO_IZQ:
        moverMotores(-140, 140); // Giro sobre su eje a la izquierda
        break;
      case ESQUIVANDO_DER:
        moverMotores(140, -140); // Giro sobre su eje a la derecha
        break;
      case RETROCEDIENDO:
        moverMotores(-150, -150);
        break;
    }

    // Lazo de control rápido: 50 Hz (cada 20 ms)
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// =========================================================================
// SETUP: Inicialización de hardware y lanzamiento de tareas
// =========================================================================
void setup() {
  Serial.begin(115200);
  Wire.begin(PIN_SDA, PIN_SCL);

  // Configurar pines de dirección
  pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT);

  // Configurar canales PWM a 20 kHz y 8 bits (evita pitidos en motores)
  ledcSetup(CANAL_PWM_A, 20000, 8);
  ledcAttachPin(PWMA, CANAL_PWM_A);

  ledcSetup(CANAL_PWM_B, 20000, 8);
  ledcAttachPin(PWMB, CANAL_PWM_B);

  // Crear el Mutex antes de arrancar las tareas
  mutexSensores = xSemaphoreCreateMutex();

  // Anclar cada tarea a un núcleo distinto de la ESP32-S3
  xTaskCreatePinnedToCore(tareaSensores, "Sensores", 4096, NULL, 1, NULL, 0);   // Core 0
  xTaskCreatePinnedToCore(tareaNavegacion, "Control", 4096, NULL, 2, NULL, 1);  // Core 1
}

void loop() {
  // En FreeRTOS el loop() principal queda vacío; borramos su tarea para liberar RAM
  vTaskDelete(NULL);
}