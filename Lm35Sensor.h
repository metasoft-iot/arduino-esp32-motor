#ifndef LM35_SENSOR_H
#define LM35_SENSOR_H

#include "Sensor.h"
#include <Arduino.h>

/**
 * @file Lm35Sensor.h
 * @brief Declares the Lm35Sensor class for analog temperature measurement.
 *
 * Encapsulates LM35 reading and applies basic filtering for stability,
 * inheriting from the base `Sensor` component.
 */
class Lm35Sensor : public Sensor {
private:
    float temperatureC; ///< Last temperature reading in °C.
    float lastValidC;   ///< Last valid reading used as reference.

public:
    /**
     * @brief Builds the LM35 sensor.
     * @param pin Analog GPIO connected to the LM35.
     * @param eventHandler Optional event handler.
     */
    explicit Lm35Sensor(uint8_t pin, EventHandler* eventHandler = nullptr);

    /**
     * @brief Configures the ADC for LM35 readings.
     */
    void begin();

    /**
     * @brief Reads temperature and applies filtering.
     */
    void read();

    /**
     * @brief Gets the last temperature in °C.
     * @return Value read or `NAN` if invalid.
     */
    float getTemperature() const;
};

#endif // LM35_SENSOR_H
