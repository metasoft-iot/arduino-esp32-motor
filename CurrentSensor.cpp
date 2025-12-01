#include "CurrentSensor.h"
#include <Arduino.h>

CurrentSensor::CurrentSensor(int pin, EventHandler* eventHandler)
    : Sensor(pin, eventHandler), acs(pin, 3.3, 4095, 185), currentDC(0.0) {
}

void CurrentSensor::begin() {
#if defined(ESP32)
    analogReadResolution(12);              // 12 bits -> 0-4095
    #if defined(ADC_ATTEN_DB_11)
    analogSetPinAttenuation(pin, ADC_ATTEN_DB_11); // Lecturas estables hasta ~3.3 V en ADC1
    #elif defined(ADC_11db)
    analogSetPinAttenuation(pin, ADC_11db);
    #endif
#endif
    acs.autoMidPoint();
}

void CurrentSensor::read() {
    // Promedia varias lecturas para suavizar ruido y picos breves.
    const int samples = 10;
    float acc = 0.0f;
    for (int i = 0; i < samples; ++i) {
        acc += acs.mA_DC();
        delayMicroseconds(200);
    }
    currentDC = acc / samples;
}

int CurrentSensor::readSampled() {
    return acs.mA_AC_sampling();
}

float CurrentSensor::getCurrentDC() const {
    return currentDC;
}

int CurrentSensor::getFormFactor() {
    return acs.getFormFactor();
}

void CurrentSensor::printCalibration() {
    Serial.print("MidPoint: ");
    Serial.print(acs.getMidPoint());
    Serial.print(". Noise mV: ");
    Serial.println(acs.getNoisemV());
}

