# Home Sensing Dashboard

An ESP32-based temperature and humidity dashboard built around a DHT11 sensor, an I2C LCD, and a simple web interface.

## Features

- Reads temperature and humidity from a DHT11 sensor
- Shows live values on a 16x2 I2C LCD
- Hosts a Wi-Fi access point for the web dashboard
- Controls two LEDs and a buzzer from the browser
- Includes a basic auto-alarm when temperature rises above the set limit

## Hardware

- ESP32
- DHT11 sensor
- 16x2 I2C LCD
- 2 LEDs
- Buzzer

## Notes

- The ESP32 starts its own access point named `Weather_ESP`
- Open the board IP address in a browser to use the dashboard
- The project is controlled from `main.c`