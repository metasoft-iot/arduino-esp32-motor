#ifndef EDGE_SERVICE_CLIENT_H
#define EDGE_SERVICE_CLIENT_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

/**
 * @file EdgeServiceClient.h
 * @brief HTTP client for sending telemetry to the Edge service.
 */
/**
 * @brief Client for sending telemetry data to SafeCar Edge Service
 *
 * Handles WiFi connection and HTTP POST requests to the Edge Service.
 * Supports both Wokwi simulation and real hardware deployment.
 */
class EdgeServiceClient {
private:
    /// WiFi SSID used for connectivity.
    const char* wifiSsid = "Iphone Sharvel";
    /// WiFi password associated with the SSID.
    const char* wifiPassword = "larry2798";

    /// Edge service endpoint for telemetry.
    String edgeServiceUrl = "https://edge.joyeria-sharvel.com/api/v1/telemetry/data-records";

    const char* apiKey = "share_api_key"; ///< API key required by the Edge Service.

    String macAddress; ///< Cached MAC used across payloads.

    HTTPClient httpClient; ///< HTTP client reused for each send.

public:
    /**
     * @brief Builds the service client.
     */
    EdgeServiceClient();

    /**
     * @brief Connect to WiFi network
     * @return true if connected successfully
     */
    bool connectWiFi();

    /**
     * @brief Send telemetry data to Edge Service (engineTemperature + electricalCurrent).
     *        Other fields are sent as null as per the Edge API schema.
     * @param temperature Motor temperature in Celsius (LM35) -> engineTemperature.
     * @param currentA Motor current in Amperes (ACS712) -> electricalCurrent.
     * @param hasFix Whether a GPS fix is available.
     * @param latitude Current latitude in degrees (if hasFix).
     * @param longitude Current longitude in degrees (if hasFix).
     * @return true if data sent successfully.
     */
    bool sendTelemetry(float temperature, float currentA, bool hasFix, double latitude, double longitude);

    /**
     * @brief Check if WiFi is connected
     * @return true if connected
     */
    bool isConnected();
};

#endif // EDGE_SERVICE_CLIENT_H
