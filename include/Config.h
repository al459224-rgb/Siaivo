#pragma once
#include <Arduino.h>

// --- WI-FI ---
constexpr char SSID_ROBOT[] = "Robot_Siaivo";
constexpr char PASS_ROBOT[] = "12345678";

// --- PINES MOTORES ---
constexpr int PIN_IN1 = 15;
constexpr int PIN_IN2 = 16;
constexpr int PIN_IN3 = 17;
constexpr int PIN_IN4 = 18;
constexpr int PIN_STBY = 42;

// --- CALIBRACIÓN DE VELOCIDAD (0.0 a 1.0) ---
// Baja el número del motor que gira más rápido hasta que vaya recto
constexpr float FACTOR_MOTOR_1 = 1.00; // Motor de IN1/IN2
constexpr float FACTOR_MOTOR_2 = 0.85; // Motor de IN3/IN4

// --- PINES REGLETA SIGUELÍNEAS ---
constexpr int PINES_LINEA[8] = {3, 4, 5, 6, 7, 8, 9, 10};
constexpr int PIN_IR_EMISOR = 46;

// --- PINES SENSOR TOF (I2C) ---
constexpr int PIN_SDA = 1;
constexpr int PIN_SCL = 2;

// --- MODOS DE OPERACIÓN ---
enum ModoOperacion { MODO_MANUAL, MODO_SUMO, MODO_SIGUELINEAS, MODO_CALIBRAR };