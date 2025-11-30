/**
 * @file sketch.ino
 * @brief Punto de entrada principal.
 *
 * Mantiene la logica en el dispositivo SmartMotorDevice siguiendo
 * la arquitectura del framework.
 */

#include "ModestIoT.h"
#include "SmartMotorDevice.h"

SmartMotorDevice device; ///< Instancia principal del dispositivo.

void setup() {
    Serial.begin(115200);
    device.setup();
}

void loop() {
    device.update();
    delay(10); // Pequeno respiro para el watchdog
}
