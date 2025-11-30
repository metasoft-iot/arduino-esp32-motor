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
    String edgeServiceUrl = "https://truculently-prodivorce-dia.ngrok-free.dev/api/v1/telemetry/data-records";

    // Device Authentication (same for both Wokwi and real)
    const char* deviceId = "safecar-001";
    const char* apiKey = "test-api-key-12345";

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
     * @brief Send telemetry data from CABINA sensors to Edge Service
     * @param temperature Cabin temperature in Celsius (DHT11)
     * @param humidity Cabin humidity in percent (DHT11)
     * @param gasValue Gas concentration from MQ2 sensor
     * @param latitude GPS latitude (NEO6M)
     * @param longitude GPS longitude (NEO6M)
     * @return true if data sent successfully
     */
    bool sendTelemetry(float temperature, float humidity, int gasValue, 
                      double latitude, double longitude);
    
    /**
     * @brief Check if WiFi is connected
     * @return true if connected
     */
    bool isConnected();
};

#endif // EDGE_SERVICE_CLIENT_H
