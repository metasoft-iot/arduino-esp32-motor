#ifndef __CURRENT_SENSOR_H__
#define __CURRENT_SENSOR_H__

#include "Sensor.h"
#include <ACS712.h>

/**
 * @file CurrentSensor.h
 * @brief Declares the CurrentSensor class for current measurement.
 *
 * Implements an ACS712-based sensor that inherits from `Sensor` and exposes filtered
 * DC current readings, plus calibration and form factor helpers.
 */
class CurrentSensor : public Sensor {
private:
    ACS712 acs;        ///< ACS712 driver instance.
    float currentDC;   ///< Last DC current reading in mA.

public:
    /**
     * @brief Builds the current sensor.
     * @param pin Analog GPIO connected to the ACS712.
     * @param eventHandler Optional event handler for propagation.
     */
    CurrentSensor(int pin, EventHandler* eventHandler = nullptr);

    /**
     * @brief Initializes the ADC and ACS712 midpoint.
     */
    void begin();

    /**
     * @brief Reads DC current using sample averaging for smoothing.
     */
    void read();

    /**
     * @brief Performs AC sampling using the driver.
     * @return RMS current in mA as provided by `mA_AC_sampling`.
     */
    int readSampled();

    /**
     * @brief Retrieves the last DC reading in mA.
     * @return DC current in mA.
     */
    float getCurrentDC() const;

    /**
     * @brief Returns the form factor calculated by the library.
     * @return ACS712 form factor.
     */
    int getFormFactor();

    /**
     * @brief Prints calibration parameters over Serial.
     */
    void printCalibration();
};

#endif // __CURRENT_SENSOR_H__

