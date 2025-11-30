/**
 * @file sketch.ino
 * @brief Main entry point for the Smart Cabine application.
 * 
 * Re-structured to follow the Modest IoT Nano-framework pattern.
 * Logic is delegated to the SmartCabineDevice class.
 */

#include "ModestIoT.h"
#include "SmartCabineDevice.h"

SmartCabineDevice device; ///< Instance of the SmartCabineDevice.

void setup() {
    Serial.begin(115200);
    device.setup();
}

void loop() {
    device.update();
    // No explicit delay needed as update() handles timing for display
    // but a small yield can help with watchdog
    delay(10); 
}


// /**
//  * Control de LED según temperatura con ESP32 + DHT11 + LCD I2C
//  * LED en GPIO 4
//  * DHT11 en GPIO 5
//  * LCD 16x2 I2C en SDA=21, SCL=22
//  */

// #include <DHT.h>
// #include <Wire.h>
// #include <LCD-I2C.h>    // Librería LCD-I2C (Frank Häfele)

// // ---- Pines ----
// const int LED_PIN = 4;      // LED en GPIO 4
// const int DHT_PIN = 5;      // DHT11 en GPIO 5

// // ---- Configuración del DHT ----
// #define DHTTYPE DHT11
// DHT dht(DHT_PIN, DHTTYPE);

// // ---- Configuración del LCD I2C ----
// // Usa la dirección que viste en el scanner: 0x27 o 0x3F
// LCD_I2C lcd(0x3F, 16, 2);

// const float TEMP_THRESHOLD = 26.0;
// const unsigned long READ_INTERVAL = 2000;
// unsigned long lastReadTime = 0;

// void setup() {
//   pinMode(LED_PIN, OUTPUT);
//   digitalWrite(LED_PIN, LOW);

//   Serial.begin(115200);
//   Serial.println("Iniciando ESP32 con DHT11 y LCD I2C...");

//   // I2C en ESP32: SDA = 21, SCL = 22
//   Wire.begin(21, 22);

//   // IMPORTANTE: esta librería usa begin(TwoWire*)
//   lcd.begin(&Wire);
//   lcd.backlight();

//   lcd.clear();
//   lcd.setCursor(0, 0);
//   lcd.print("Sistema iniciado");
//   lcd.setCursor(0, 1);
//   lcd.print("Esperando datos");

//   dht.begin();
// }

// void loop() {
//   unsigned long now = millis();

//   if (now - lastReadTime >= READ_INTERVAL) {
//     lastReadTime = now;

//     float temperature = dht.readTemperature();
//     float humidity    = dht.readHumidity();

//     if (isnan(temperature) || isnan(humidity)) {
//       Serial.println("ERROR: No se pudo leer datos del DHT11");
//       digitalWrite(LED_PIN, LOW);

//       lcd.clear();
//       lcd.setCursor(0, 0);
//       lcd.print("Error lectura");
//       lcd.setCursor(0, 1);
//       lcd.print("sensor DHT11");
//       return;
//     }

//     Serial.print("Temp: ");
//     Serial.print(temperature);
//     Serial.print(" °C  | Humedad: ");
//     Serial.print(humidity);
//     Serial.println(" %");

//     // Mostrar en LCD
//     lcd.clear();

//     lcd.setCursor(0, 0);
//     lcd.print("Temp: ");
//     lcd.print(temperature, 1);
//     lcd.print((char)223);  // símbolo °
//     lcd.print("C");

//     lcd.setCursor(0, 1);
//     lcd.print("Hum: ");
//     lcd.print(humidity, 1);
//     lcd.print("%");

//     if (temperature < TEMP_THRESHOLD) {
//       digitalWrite(LED_PIN, HIGH);
//       Serial.println("LED ENCENDIDO (temp < 26 °C)");
//     } else {
//       digitalWrite(LED_PIN, LOW);
//       Serial.println("LED APAGADO (temp >= 26 °C)");
//     }

//     Serial.println("-------------------------");
//   }
// }


// /**
//  * SafeCar - ESP32 + DHT11 + LCD I2C + MQ2
//  * LED en GPIO 4
//  * DHT11 en GPIO 5
//  * MQ2 (DO) en GPIO 23
//  * LCD 16x2 I2C en SDA=21, SCL=22 (addr 0x27)
//  */

// #include <DHT.h>
// #include <Wire.h>
// #include <LiquidCrystal_I2C.h>

// // ---- Pines ----
// const int LED_PIN   = 4;   // LED indicador temperatura
// const int DHT_PIN   = 5;   // DHT11
// const int MQ2_DO_PIN = 23; // Salida digital MQ2 (DO)

// // ---- DHT11 ----
// #define DHTTYPE DHT11
// DHT dht(DHT_PIN, DHTTYPE);

// // ---- LCD I2C ----
// // Dirección detectada por el scanner: 0x27
// LiquidCrystal_I2C lcd(0x27, 16, 2);

// // Umbral de temperatura en °C
// const float TEMP_THRESHOLD = 26.0;

// // Intervalo entre lecturas (10 segundos)
// const unsigned long READ_INTERVAL = 10000;
// unsigned long lastReadTime = 0;

// void setup() {
//   pinMode(LED_PIN, OUTPUT);
//   digitalWrite(LED_PIN, LOW);

//   pinMode(MQ2_DO_PIN, INPUT); // MQ2 salida digital

//   Serial.begin(115200);
//   Serial.println("Iniciando SafeCar ESP32 + DHT11 + LCD I2C + MQ2...");

//   // I2C en ESP32: SDA = 21, SCL = 22
//   Wire.begin(21, 22);

//   // Inicializar LCD
//   lcd.init();
//   lcd.backlight();

//   // Mensaje de bienvenida
//   lcd.clear();
//   lcd.setCursor(0, 0);
//   lcd.print("Bienvenido a");
//   lcd.setCursor(0, 1);
//   lcd.print("SafeCar");
//   delay(3000);

//   lcd.clear();
//   lcd.setCursor(0, 0);
//   lcd.print("Inicializando...");
//   lcd.setCursor(0, 1);
//   lcd.print("Sensores...");

//   dht.begin();
// }

// void loop() {
//   unsigned long now = millis();

//   if (now - lastReadTime >= READ_INTERVAL) {
//     lastReadTime = now;

//     float temperature = dht.readTemperature(); // °C
//     float humidity    = dht.readHumidity();    // %
//     int mq2State      = digitalRead(MQ2_DO_PIN);

//     // En muchos módulos MQ2: LOW = gas detectado, HIGH = normal
//     bool gasDetected = (mq2State == LOW);

//     if (isnan(temperature) || isnan(humidity)) {
//       Serial.println("ERROR: No se pudo leer datos del DHT11");
//       digitalWrite(LED_PIN, LOW);

//       lcd.clear();
//       lcd.setCursor(0, 0);
//       lcd.print("Error lectura");
//       lcd.setCursor(0, 1);
//       lcd.print("sensor DHT11");
//       return;
//     }

//     // ---- Debug por Serial ----
//     Serial.print("Temp: ");
//     Serial.print(temperature);
//     Serial.print(" °C  | Humedad: ");
//     Serial.print(humidity);
//     Serial.print(" %  | MQ2: ");
//     Serial.println(gasDetected ? "GAS DETECTADO" : "OK");

//     // ---- Mostrar en LCD ----
//     lcd.clear();

//     // Línea 1: T y H en formato compacto
//     lcd.setCursor(0, 0);
//     lcd.print("T:");
//     lcd.print(temperature, 1);
//     lcd.print((char)223); // °
//     lcd.print("C ");

//     lcd.print("H:");
//     lcd.print(humidity, 1);
//     lcd.print("%");

//     // Línea 2: estado GAS
//     lcd.setCursor(0, 1);
//     lcd.print("Gas: ");
//     if (gasDetected) {
//       lcd.print("ALERTA");
//     } else {
//       lcd.print("OK     "); // rellenar para borrar restos
//     }

//     // ---- Lógica del LED (temperatura) ----
//     if (temperature < TEMP_THRESHOLD) {
//       digitalWrite(LED_PIN, HIGH);
//       Serial.println("LED ENCENDIDO (temp < 26 °C)");
//     } else {
//       digitalWrite(LED_PIN, LOW);
//       Serial.println("LED APAGADO (temp >= 26 °C)");
//     }

//     Serial.println("-------------------------");
//   }
// }