# Smart Agriculture Node: Environmental Monitoring System

This project is a Wi-Fi-based environmental monitoring solution designed for precision agriculture applications. Developed as part of a digital farming initiative in Niğde, Türkiye, the system transmits real-time temperature and humidity data to the Adafruit IO cloud platform using an ESP32 microcontroller.

## Key Features
**Real-Time Data Streaming:** Transmits environmental data every 10 seconds for continuous monitoring.
**Dual-Sensor Integration:** 
**AHT10:** High-precision sensor for ambient temperature and relative humidity.
**DS18B20:** Waterproof probe for accurate soil or liquid temperature measurements.
**Cloud Visualization:** Integrated with Adafruit IO for customized dashboards and remote data access.
**Security-First Architecture:** Sensitive Wi-Fi credentials and API keys are managed via a separate `config.h` file, protected by `.gitignore`.

## Hardware Components
**Microcontroller:** ESP32 DevKit V1 (with built-in Wi-Fi).
**Sensors:** AHT10 (I2C) and DS18B20 (OneWire).
**Circuitry:** Includes 4.7k Ohm pull-up resistors for data stability.

## Installation & Setup
1. Clone this repository to your local machine.
2. Create a `config.h` file in the project directory (refer to the template below).
3. Install the required libraries in Arduino IDE (Adafruit AHTX0, DallasTemperature, OneWire, Adafruit MQTT).
4. Compile and flash the code to your ESP32.

```cpp
// Template for config.h
#define WLAN_SSID       "Your_WiFi_Name"
#define WLAN_PASS       "Your_WiFi_Password"
#define AIO_USERNAME    "Your_Adafruit_Username"
#define AIO_KEY         "Your_Adafruit_Active_Key"
#define AIO_SERVER      "io.adafruit.com"
#define AIO_SERVERPORT  1883
