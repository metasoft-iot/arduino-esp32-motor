#include "SmartMotorDevice.h"
#include <Arduino.h>

/**
 * @file SmartMotorDevice.cpp
 * @brief Motor monitoring device implementation.
 */
SmartMotorDevice::SmartMotorDevice()
    : tempSensor(LM35_PIN),
      currentSensor(ACS_PIN),
      led(LED_PIN, false),
      currentLed(CURRENT_LED_PIN, false),
      lastRead(0),
      lastSend(0) {
}

/**
 * @brief Configures hardware, sensors, and WiFi connection.
 */
void SmartMotorDevice::setup() {
    Serial.println();
    Serial.println("=== ESP32: LM35 + ACS712 ===");
    Serial.println("LM35 OUT    -> GPIO 35 (ADC1)");
    Serial.println("ACS712 OUT  -> GPIO 34 (ADC1)");
    Serial.println("LED T anodo -> GPIO 26 (catodo a GND via 1k)");
    Serial.println("LED I anodo -> GPIO 25 (catodo a GND via 1k)");
    Serial.println();

    if (!edgeClient.connectWiFi()) {
        Serial.println("⚠ WiFi no disponible, se intentara enviar cuando haya conexion.");
    }
    tempSensor.begin();
    currentSensor.begin();
    led.setState(false);
    currentLed.setState(false);
}

/**
 * @brief Reads sensors, applies thresholds, updates LEDs, and sends telemetry.
 */
void SmartMotorDevice::update() {
    const unsigned long now = millis();
    if (now - lastRead < READ_INTERVAL) {
        return;
    }
    lastRead = now;

    tempSensor.read();
    currentSensor.read();

    const float temperature = tempSensor.getTemperature();
    const float rawCurrentmA = currentSensor.getCurrentDC();
    const float rawCurrentA = rawCurrentmA / 1000.0f;

    if (isnan(temperature)) {
        Serial.println("Error/ruido leyendo LM35 (fuera de rango), reintentando...");
        led.setState(false);
        currentLed.setState(false);
        return;
    }

    const bool hot = temperature > TEMP_THRESHOLD;
    led.setState(hot);

    const float CURRENT_NOISE_A = 0.30f;
    float currentA = rawCurrentA;
    if (fabs(currentA) < CURRENT_NOISE_A) {
        currentA = 0.0f;
    }
    const float currentmA = currentA * 1000.0f;

    const bool highCurrent = fabs(currentA) > CURRENT_THRESHOLD_A;
    currentLed.setState(highCurrent);

    if (millis() - lastSend >= SEND_INTERVAL) {
        lastSend = millis();
        Serial.println("Intentando enviar telemetria al Edge...");
        edgeClient.sendTelemetry(temperature, currentA);
    }

    Serial.printf("Temp: %.1f C | Corriente: %.2f mA (%.3f A) | LED T: %s | LED I: %s\n",
                  temperature, currentmA, currentA,
                  hot ? "ENCENDIDO" : "APAGADO",
                  highCurrent ? "ENCENDIDO" : "APAGADO");
}

/**
 * @brief Event handling (unused for this device).
 */
void SmartMotorDevice::on(Event) {
}

/**
 * @brief Delegates received commands to the main LED.
 */
void SmartMotorDevice::handle(Command command) {
    led.handle(command);
}

/**
 * @brief Returns the internal temperature sensor.
 */
Lm35Sensor& SmartMotorDevice::getTemperatureSensor() {
    return tempSensor;
}

/**
 * @brief Returns the internal current sensor.
 */
CurrentSensor& SmartMotorDevice::getCurrentSensor() {
    return currentSensor;
}

/**
 * @brief Returns the temperature indicator LED.
 */
Led& SmartMotorDevice::getLed() {
    return led;
}

/**
 * @brief Returns the current indicator LED.
 */
Led& SmartMotorDevice::getCurrentLed() {
    return currentLed;
}
