# Smart-Environmental-Monitor
An ESP32-based Smart Environmental Monitor built in Wokwi using Arduino C++. It reads DHT22 temperature and humidity every 2000ms via non-blocking millis() timing, displays live data on a 16x2 I2C LCD, and triggers a red LED alert above 30°C.

## Description
This project implements a real-time Smart Environmental Monitor prototyped on an ESP32 DevKit C v4 in Wokwi. It interfaces with a DHT22 digital temperature and humidity sensor (`DHTesp` library) to continuously capture ambient environmental readings, displays live temperature and humidity telemetry on a 16x2 I2C LCD screen, and drives a red status LED alert whenever temperature exceeds a configured safety threshold. Alongside visual on-device monitoring, the firmware streams structured diagnostic logs over UART Serial (`115200` baud) to verify sensor polling stability, I2C bus communication, and alert state transitions.

This prototype demonstrates core embedded systems fundamentals:
- **Digital Sensor Acquisition:** Reads calibrated temperature and relative humidity data from a DHT22 sensor over a single-wire digital protocol with error checking for invalid/NaN frames.
- **I2C Peripheral Interfacing:** Drives an I2C character LCD (`SDA`/`SCL`) to render real-time environmental metrics and system alert status cleanly without flickering.
- **GPIO Threshold Alerting & Serial Telemetry:** Controls a digital output pin to trigger a red LED high-temperature warning while streaming live sensor and state diagnostics to the Serial Monitor.

## How to run
1. Open **Wokwi** and load the ESP32 project files (`sketch.ino`, `diagram.json`, and `libraries.txt` including `DHTesp` and `LiquidCrystal I2C`).
2. Click the **Play (`▶`)** button to start the simulation and open the **Serial Monitor** at `115200` baud.
3. Click on the **DHT22** sensor in the simulation canvas and adjust the temperature or humidity sliders to observe live updates on the I2C LCD and see the red alert LED trigger when temperature crosses the threshold.
