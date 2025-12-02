#include "EnvironmentSensor.h"

/**
 * @file EnvironmentSensor.cpp
 * @brief EnvironmentSensor implementation using DHT sensors.
 */
EnvironmentSensor::EnvironmentSensor(uint8_t pin, uint8_t type, EventHandler* eventHandler)
    : Sensor(pin, eventHandler), dht(pin, type), temperature(0.0), humidity(0.0) {
}

/**
 * @brief Initializes the DHT library.
 */
void EnvironmentSensor::begin() {
    dht.begin();
}

/**
 * @brief Updates internal temperature and humidity measurements.
 */
void EnvironmentSensor::read() {
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();
}

/**
 * @brief Gets the last recorded temperature.
 */
float EnvironmentSensor::getTemperature() const {
    return temperature;
}

/**
 * @brief Gets the last recorded humidity.
 */
float EnvironmentSensor::getHumidity() const {
    return humidity;
}

