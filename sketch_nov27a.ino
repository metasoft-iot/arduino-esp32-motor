/**
 * @file sketch.ino
 * @brief Main entry point.
 *
 * Keeps logic inside the SmartMotorDevice following the framework architecture.
 */

#include "ModestIoT.h"
#include "SmartMotorDevice.h"

SmartMotorDevice device; ///< Main device instance.

/**
 * @brief Initializes serial and device components.
 */
void setup() {
    Serial.begin(115200);
    device.setup();
}

/**
 * @brief Main loop delegating to the device.
 */
void loop() {
    device.update();
    delay(10);
}
