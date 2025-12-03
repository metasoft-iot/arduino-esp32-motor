#ifndef SMART_MOTOR_DEVICE_H
#define SMART_MOTOR_DEVICE_H

#include "Device.h"
#include "Lm35Sensor.h"
#include "CurrentSensor.h"
#include "GpsSensor.h"
#include "Led.h"
#include "EdgeServiceClient.h"

/**
 * @file SmartMotorDevice.h
 * @brief Declares the smart device for motor monitoring.
 *
 * Combines temperature and current sensors, indicator LEDs, and a telemetry
 * client to send data to the Edge service.
 */
class SmartMotorDevice : public Device {
private:
    Lm35Sensor tempSensor;          ///< LM35 temperature sensor.
    CurrentSensor currentSensor;    ///< ACS712 current sensor.
    GpsSensor gps;                  ///< NEO-6M GPS sensor.
    Led led;                        ///< Temperature indicator LED.
    Led currentLed;                 ///< Current indicator LED.
    unsigned long lastRead;         ///< Timestamp of last reading.
    unsigned long lastSend;         ///< Timestamp of last send.
    EdgeServiceClient edgeClient;   ///< HTTP client for telemetry.

public:
    /// Pin constants.
    static const int LM35_PIN = 35; ///< ADC1 temperature input.
    static const int ACS_PIN = 34; ///< ACS712 analog input.
    static const int LED_PIN = 26; ///< Temperature LED pin.
    static const int CURRENT_LED_PIN = 25; ///< Current LED pin.
    static const int GPS_RX_PIN = 16; ///< UART2 RX (GPS TX).
    static const int GPS_TX_PIN = 17; ///< UART2 TX (GPS RX).
    static constexpr float TEMP_THRESHOLD = 25.0f; ///< Temperature threshold in °C.
    static constexpr float CURRENT_THRESHOLD_A = 1.0f; ///< Current threshold in amperes.
    static const unsigned long READ_INTERVAL = 2000;  ///< Read interval in milliseconds.
    static const unsigned long SEND_INTERVAL = 10000; ///< Telemetry send interval in milliseconds.

    /**
     * @brief Builds the SmartMotor device with internal components.
     */
    SmartMotorDevice();

    /**
     * @brief Initializes peripherals, sensors, and connectivity.
     */
    void setup();

    /**
     * @brief Runs the main loop: readings, alerts, and telemetry.
     */
    void update();

    /**
     * @brief Handles incoming events (unused in this implementation).
     * @param event Event to process.
     */
    void on(Event event) override;

    /**
     * @brief Processes commands directed to the device (routes to main LED).
     * @param command Command received.
     */
    void handle(Command command) override;

    /**
     * @brief Accessor to the temperature sensor.
     */
    Lm35Sensor& getTemperatureSensor();

    /**
     * @brief Accessor to the current sensor.
     */
    CurrentSensor& getCurrentSensor();

    /**
     * @brief Accessor to the temperature LED.
     */
    Led& getLed();

    /**
     * @brief Accessor to the current LED.
     */
    Led& getCurrentLed();

    /**
     * @brief Accessor to the GPS sensor.
     */
    GpsSensor& getGpsSensor();
};

#endif // SMART_MOTOR_DEVICE_H

