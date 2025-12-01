#ifndef LM35_SENSOR_H
#define LM35_SENSOR_H

#include "Sensor.h"
#include <Arduino.h>

class Lm35Sensor : public Sensor {
private:
    float temperatureC;
    float lastValidC;

public:
    explicit Lm35Sensor(uint8_t pin, EventHandler* eventHandler = nullptr);
    void begin();
    void read();
    float getTemperature() const;
};

#endif // LM35_SENSOR_H
