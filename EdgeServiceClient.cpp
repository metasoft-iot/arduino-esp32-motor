#include "EdgeServiceClient.h"

/**
 * @file EdgeServiceClient.cpp
 * @brief HTTP client implementation for the Edge Service.
 */
EdgeServiceClient::EdgeServiceClient() {
}

/**
 * @brief Connects to WiFi using the configured credentials.
 * @return true on successful connection.
 */
bool EdgeServiceClient::connectWiFi() {
    Serial.println("Connecting to WiFi...");
    Serial.print("SSID: ");
    Serial.println(wifiSsid);

    WiFi.mode(WIFI_STA);
    WiFi.begin(wifiSsid, wifiPassword);

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n✓ WiFi Connected!");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
        macAddress = WiFi.macAddress();
        Serial.print("MAC Address: ");
        Serial.println(macAddress);
        return true;
    } else {
        Serial.println("\n✗ WiFi Connection Failed!");
        return false;
    }
}

/**
 * @brief Checks WiFi connection status.
 * @return true when `WiFi.status()` is `WL_CONNECTED`.
 */
bool EdgeServiceClient::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

/**
 * @brief Sends temperature and current telemetry to the Edge service.
 * @param temperature Motor temperature in °C.
 * @param currentA Motor current in amperes.
 * @return true if the HTTP request succeeded.
 */
bool EdgeServiceClient::sendTelemetry(float temperature, float currentA, bool hasFix, double latitude, double longitude) {
    if (!isConnected()) {
        Serial.println("✗ WiFi not connected. Cannot send telemetry.");
        return false;
    }

    if (macAddress.isEmpty()) {
        macAddress = WiFi.macAddress();
    }

    JsonDocument doc;
    doc["vehicleId"] = nullptr;
    doc["driverId"] = nullptr;
    doc["macAddress"] = macAddress;
    doc["type"] = "MOTOR";
    doc["severity"] = "INFO";
    doc["timestamp"] = nullptr;
    doc["speed"] = nullptr;
    doc["latitude"] = hasFix ? latitude : nullptr;
    doc["longitude"] = hasFix ? longitude : nullptr;
    doc["odometer"] = nullptr;
    doc["dtcCode"] = nullptr;
    doc["dtcStandard"] = nullptr;
    doc["cabinGasType"] = nullptr;
    doc["cabinGasConcentration"] = nullptr;
    doc["accelerationLateral"] = nullptr;
    doc["accelerationLongitudinal"] = nullptr;
    doc["accelerationVertical"] = nullptr;
    doc["engineTemperature"] = temperature;
    doc["cabinTemperature"] = nullptr;
    doc["cabinHumidity"] = nullptr;
    doc["electricalCurrent"] = currentA;
    String jsonPayload;
    serializeJson(doc, jsonPayload);

    Serial.println("\n--- Sending Telemetry to Edge Service ---");
    Serial.print("URL: ");
    Serial.println(edgeServiceUrl);
    Serial.print("Payload: ");
    Serial.println(jsonPayload);

    httpClient.begin(edgeServiceUrl);

    httpClient.addHeader("Content-Type", "application/json");
    httpClient.addHeader("X-API-Key", apiKey);
    httpClient.addHeader("X-Device-Mac", macAddress);

    int httpResponseCode = httpClient.POST(jsonPayload);

    if (httpResponseCode == 200 || httpResponseCode == 201) {
        String response = httpClient.getString();
        Serial.println("✓ Telemetry sent successfully!");
        Serial.print("Response: ");
        Serial.println(response);

        JsonDocument responseDoc;
        DeserializationError error = deserializeJson(responseDoc, response);

        if (!error && responseDoc.containsKey("data")) {
            Serial.print("  - Reading ID: ");
            Serial.println(responseDoc["data"]["id"].as<int>());
            Serial.print("  - Severity: ");
            Serial.println(responseDoc["data"]["severity"].as<String>());
            Serial.print("  - Backend Synced: ");
            Serial.println(responseDoc["data"]["backend_synced"].as<bool>() ? "Yes" : "No");
        }

        httpClient.end();
        return true;
    } else {
        Serial.print("✗ HTTP Error: ");
        Serial.println(httpResponseCode);

        if (httpResponseCode > 0) {
            String response = httpClient.getString();
            Serial.print("Response: ");
            Serial.println(response);
        } else {
            Serial.println("Connection failed. Check:");
            Serial.println("  1. Edge Service is running (python app.py)");
            Serial.println("  2. URL is correct (check your computer's IP)");
            Serial.println("  3. Network is accessible from Wokwi/ESP32");
        }

        httpClient.end();
        return false;
    }
}
