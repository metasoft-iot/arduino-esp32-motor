#ifndef SMART_MOTOR_DEVICE_H
#define SMART_MOTOR_DEVICE_H

#include "Device.h"
#include "Lm35Sensor.h"
#include "CurrentSensor.h"
#include "Led.h"
#include "EdgeServiceClient.h"

class SmartMotorDevice : public Device {
private:
    Lm35Sensor tempSensor;
    CurrentSensor currentSensor;
    Led led;
    Led currentLed;
    unsigned long lastRead;
    unsigned long lastSend;
    EdgeServiceClient edgeClient;

public:
    // Constants for pins
    static const int LM35_PIN = 35; // ADC1
    static const int ACS_PIN = 34;
    static const int LED_PIN = 26;
    static const int CURRENT_LED_PIN = 25;
    static constexpr float TEMP_THRESHOLD = 25.0f;
    static constexpr float CURRENT_THRESHOLD_A = 1.0f; // 1 A
    static const unsigned long READ_INTERVAL = 2000;  // ms
    static const unsigned long SEND_INTERVAL = 10000; // ms

    SmartMotorDevice();

    void setup();
    void update(); // Main loop logic

    // Device interface implementation
    void on(Event event) override;
    void handle(Command command) override;

    // Accessors
    Lm35Sensor& getTemperatureSensor();
    CurrentSensor& getCurrentSensor();
    Led& getLed();
    Led& getCurrentLed();
};

#endif // SMART_MOTOR_DEVICE_H

