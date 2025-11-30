#include "Lm35Sensor.h"

Lm35Sensor::Lm35Sensor(uint8_t pin, EventHandler* eventHandler)
    : Sensor(pin, eventHandler), temperatureC(NAN) {
}

void Lm35Sensor::begin() {
#if defined(ESP32)
    analogReadResolution(12);
    #if defined(ADC_ATTEN_DB_11)
    analogSetPinAttenuation(pin, ADC_ATTEN_DB_11);
    #elif defined(ADC_11db)
    analogSetPinAttenuation(pin, ADC_11db);
    #endif
#endif
}

void Lm35Sensor::read() {
#if defined(ESP32)
    // Promedia varias lecturas para reducir ruido del ADC.
    const int samples = 8;
    long accmV = 0;
    for (int i = 0; i < samples; ++i) {
        accmV += analogReadMilliVolts(pin);
        delayMicroseconds(200);
    }
    const float mV = accmV / static_cast<float>(samples);
    temperatureC = mV / 10.0f; // 10 mV por °C
#else
    const int raw = analogRead(pin);
    temperatureC = (raw * (5.0f / 1023.0f)) / 0.01f; // 10 mV/°C asumiendo 5V ref
#endif
}

float Lm35Sensor::getTemperature() const {
    return temperatureC;
}
