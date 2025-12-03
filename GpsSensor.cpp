#include "GpsSensor.h"
#include <Arduino.h>

/**
 * @file GpsSensor.cpp
 * @brief GPS sensor implementation using TinyGPS++.
 */
GpsSensor::GpsSensor(int rxPin, int txPin, HardwareSerial& serialPort, EventHandler* eventHandler)
    : Sensor(rxPin, eventHandler),
      serial(serialPort),
      rxPin(rxPin),
      txPin(txPin),
      hasFix(false),
      latitude(NAN),
      longitude(NAN) {
}

/**
 * @brief Initializes UART with the GPS baud rate and assigned pins.
 */
void GpsSensor::begin(uint32_t baudRate) {
    serial.begin(baudRate, SERIAL_8N1, rxPin, txPin);
}

/**
 * @brief Reads available NMEA data and updates fix status.
 */
void GpsSensor::poll() {
    bool received = false;
    while (serial.available()) {
        const char c = serial.read();
        received = gps.encode(c) || received;
    }

    const unsigned long STALE_FIX_MS = 5000;
    const bool valid = gps.location.isValid() && gps.location.age() < STALE_FIX_MS;
    const bool stale = gps.location.age() >= STALE_FIX_MS;

    if (valid) {
        hasFix = true;
        latitude = gps.location.lat();
        longitude = gps.location.lng();
    } else if (received || stale) {
        hasFix = false;
        latitude = NAN;
        longitude = NAN;
    }
}

/**
 * @brief Returns whether a recent valid fix is available.
 */
bool GpsSensor::hasLocationFix() const {
    return hasFix;
}

/**
 * @brief Gets the last latitude (degrees).
 */
double GpsSensor::getLatitude() const {
    return latitude;
}

/**
 * @brief Gets the last longitude (degrees).
 */
double GpsSensor::getLongitude() const {
    return longitude;
}
