#include "CurrentSensor.h"
#include <Arduino.h>

/**
 * @file CurrentSensor.cpp
 * @brief CurrentSensor implementation for ACS712 readings.
 */
CurrentSensor::CurrentSensor(int pin, EventHandler* eventHandler)
    : Sensor(pin, eventHandler), acs(pin, 3.3, 4095, 185), currentDC(0.0) {
}

/**
 * @brief Configures ADC resolution/attenuation and calibrates midpoint.
 */
void CurrentSensor::begin() {
#if defined(ESP32)
    analogReadResolution(12);
    #if defined(ADC_ATTEN_DB_11)
    analogSetPinAttenuation(pin, ADC_ATTEN_DB_11);
    #elif defined(ADC_11db)
    analogSetPinAttenuation(pin, ADC_11db);
    #endif
#endif
    acs.autoMidPoint();
}

/**
 * @brief Reads multiple DC samples and averages to reduce noise.
 */
void CurrentSensor::read() {
    const int samples = 10;
    float acc = 0.0f;
    for (int i = 0; i < samples; ++i) {
        acc += acs.mA_DC();
        delayMicroseconds(200);
    }
    currentDC = acc / samples;
}

/**
 * @brief Runs AC sampling provided by the library.
 * @return RMS current in mA.
 */
int CurrentSensor::readSampled() {
    return acs.mA_AC_sampling();
}

/**
 * @brief Returns the last DC reading in mA.
 */
float CurrentSensor::getCurrentDC() const {
    return currentDC;
}

/**
 * @brief Returns the calculated form factor.
 */
int CurrentSensor::getFormFactor() {
    return acs.getFormFactor();
}

/**
 * @brief Prints calibration values to the serial monitor.
 */
void CurrentSensor::printCalibration() {
    Serial.print("MidPoint: ");
    Serial.print(acs.getMidPoint());
    Serial.print(". Noise mV: ");
    Serial.println(acs.getNoisemV());
}

