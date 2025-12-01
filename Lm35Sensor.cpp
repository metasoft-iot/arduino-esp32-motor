#include "Lm35Sensor.h"

Lm35Sensor::Lm35Sensor(uint8_t pin, EventHandler* eventHandler)
    : Sensor(pin, eventHandler), temperatureC(NAN), lastValidC(NAN) {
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
    float measuredC = mV / 10.0f; // 10 mV por °C
#else
    const int raw = analogRead(pin);
    float measuredC = (raw * (5.0f / 1023.0f)) / 0.01f; // 10 mV/°C asumiendo 5V ref
#endif

    // Descarta lecturas fuera de rango físico razonable del LM35.
    if (measuredC < -10.0f || measuredC > 150.0f) {
        temperatureC = NAN;
        return;
    }

    // Filtro: limita saltos bruscos y aplica suavizado exponencial.
    const float MAX_JUMP_C = 15.0f; // ignora saltos mayores en una sola lectura
    const float ALPHA = 0.25f;      // suavizado exponencial

    if (!isnan(lastValidC) && fabs(measuredC - lastValidC) > MAX_JUMP_C) {
        measuredC = lastValidC;
    }

    if (isnan(lastValidC)) {
        temperatureC = measuredC;
    } else {
        temperatureC = lastValidC + ALPHA * (measuredC - lastValidC);
    }
    lastValidC = temperatureC;
}

float Lm35Sensor::getTemperature() const {
    return temperatureC;
}
