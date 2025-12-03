#ifndef GPS_SENSOR_H
#define GPS_SENSOR_H

#include "Sensor.h"
#include <HardwareSerial.h>
#include <TinyGPSPlus.h>

/**
 * @file GpsSensor.h
 * @brief Declares the GpsSensor class for NEO-6M / UART-based GPS modules.
 *
 * Wraps TinyGPS++ and a HardwareSerial port to keep the latest fix
 * (latitude/longitude) updated from the NMEA stream.
 */
class GpsSensor : public Sensor {
private:
    HardwareSerial& serial; ///< UART instance used to read NMEA data.
    TinyGPSPlus gps;        ///< TinyGPS++ parser.
    int rxPin;              ///< RX pin wired to GPS TX.
    int txPin;              ///< TX pin wired to GPS RX.
    bool hasFix;            ///< Whether a recent valid fix is available.
    double latitude;        ///< Last latitude in degrees.
    double longitude;       ///< Last longitude in degrees.

public:
    /**
     * @brief Builds a GPS sensor bound to a UART port and pins.
     * @param rxPin ESP32 RX pin connected to GPS TX.
     * @param txPin ESP32 TX pin connected to GPS RX.
     * @param serialPort HardwareSerial instance (e.g., Serial2).
     * @param eventHandler Optional event handler for propagation.
     */
    explicit GpsSensor(int rxPin, int txPin, HardwareSerial& serialPort, EventHandler* eventHandler = nullptr);

    /**
     * @brief Starts the UART port with the desired baud rate.
     * @param baudRate GPS baud rate (default 9600 for NEO-6M).
     */
    void begin(uint32_t baudRate = 9600);

    /**
     * @brief Pumps incoming bytes and refreshes the last fix.
     *
     * Call this frequently (every loop) to keep TinyGPS++ updated.
     */
    void poll();

    /**
     * @brief Whether a fresh fix is available.
     */
    bool hasLocationFix() const;

    /**
     * @brief Returns the last latitude when a fix exists.
     */
    double getLatitude() const;

    /**
     * @brief Returns the last longitude when a fix exists.
     */
    double getLongitude() const;
};

#endif // GPS_SENSOR_H
