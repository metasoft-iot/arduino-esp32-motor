#ifndef ENVIRONMENT_SENSOR_H
#define ENVIRONMENT_SENSOR_H

#include "Sensor.h"
#include <DHT.h>

/**
 * @file EnvironmentSensor.h
 * @brief Declares the EnvironmentSensor class based on DHT.
 *
 * Manages temperature and humidity readings using DHT11/DHT22 sensors,
 * propagating events through the `Sensor` hierarchy.
 */
class EnvironmentSensor : public Sensor {
private:
    DHT dht;            ///< DHT sensor instance.
    float temperature;  ///< Last temperature read in °C.
    float humidity;     ///< Last relative humidity read in %.

public:
    /**
     * @brief Builds the environmental sensor.
     * @param pin GPIO where the DHT is connected.
     * @param type DHT sensor type (e.g., DHT11 or DHT22).
     * @param eventHandler Optional event handler.
     */
    EnvironmentSensor(uint8_t pin, uint8_t type, EventHandler* eventHandler = nullptr);

    /**
     * @brief Initializes the DHT sensor.
     */
    void begin();

    /**
     * @brief Reads temperature and humidity and stores internal values.
     */
    void read();

    /**
     * @brief Returns the latest temperature in °C.
     */
    float getTemperature() const;

    /**
     * @brief Returns the latest relative humidity in %.
     */
    float getHumidity() const;
};

#endif // ENVIRONMENT_SENSOR_H

