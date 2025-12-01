#ifndef EDGE_SERVICE_CLIENT_H
#define EDGE_SERVICE_CLIENT_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

/**
 * @brief Client for sending telemetry data to SafeCar Edge Service
 *
 * Handles WiFi connection and HTTP POST requests to the Edge Service.
 * Supports both Wokwi simulation and real hardware deployment.
 */
class EdgeServiceClient {
private:
    // WiFi Configuration
    // WOKWI (Active - for simulation testing)
    //const char* wifiSsid = "Wokwi-GUEST";
    //const char* wifiPassword = "";

    // REAL HARDWARE (Commented - uncomment for real ESP32)
    const char* wifiSsid = "Iphone Sharvel";
    const char* wifiPassword = "larry2798";

    // Edge Service Configuration
    // WOKWI (Active - replace with your computer's local IP)
    // To find your IP:
    //   - Windows: ipconfig
    //   - Mac/Linux: ifconfig or ip addr
    //String edgeServiceUrl = "https://truculently-prodivorce-dia.ngrok-free.dev/api/v1/telemetry/data-records";

    // REAL HARDWARE (Commented - use this for real ESP32 on same network)
    String edgeServiceUrl = "https://169d7dabad21.ngrok-free.app/api/v1/telemetry/data-records";

    const char* apiKey = "share_api_key";

    // Cached MAC address for telemetry
    String macAddress;

    HTTPClient httpClient;

public:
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
     * @return true if data sent successfully.
     */
    bool sendTelemetry(float temperature, float currentA);

    /**
     * @brief Check if WiFi is connected
     * @return true if connected
     */
    bool isConnected();
};

#endif // EDGE_SERVICE_CLIENT_H
