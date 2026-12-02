
## Project Overview

This project is an IoT-based light monitoring system using an ESP32 and an LDR sensor.

The ESP32 collects light intensity readings and sends the data to an MQTT broker through WiFi.

The project also handles network failures using automatic reconnection and offline data buffering.

## Components Used

- ESP32 DevKit V1
- LDR Photoresistor Sensor
- Wokwi Simulator

## Circuit Connections

| LDR Sensor | ESP32 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| AO | GPIO 34 |

## Software and Libraries

- Arduino C++
- ESP32 WiFi Library
- PubSubClient MQTT Library
- Wokwi Simulator
- MQTT Protocol

## MQTT Configuration

| Parameter | Value |
|---|---|
| MQTT Broker | test.mosquitto.org |
| Port | 1883 |
| MQTT Topic | deepika/eee/level3/ldr |
| Protocol | MQTT |

## Working Principle

1. ESP32 connects to the Wokwi virtual WiFi network.
2. The LDR sensor measures light intensity every 2 seconds.
3. Sensor readings are published to the MQTT broker.
4. If WiFi or MQTT disconnects, the system attempts to reconnect.
5. During network failure, readings are stored in a temporary buffer.
6. Once the connection is restored, buffered readings are published automatically.

## Offline Data Buffering

The project uses a circular buffer with a capacity of 10 sensor readings.

- Stores readings when the network is unavailable.
- Publishes stored readings after reconnection.
- Removes readings after successful publishing.
- Drops the oldest reading if the buffer becomes full.

**Note:** The buffer uses ESP32 RAM. Stored readings are lost if the ESP32 restarts.

## How to Run the Project

1. Open the project in Wokwi.
2. Select ESP32 DevKit V1.
3. Connect the LDR sensor according to the circuit diagram.
4. Add `PubSubClient` to `libraries.txt`.
5. Paste the program into `sketch.ino`.
6. Start the simulation.
7. Wait for WiFi and MQTT connections.
8. Subscribe to the MQTT topic using an MQTT client.
9. Observe the incoming sensor readings.

## Expected Output

- ESP32 connects to WiFi.
- MQTT broker connection is established.
- LDR readings are published every 2 seconds.
- Network reconnection is attempted after disconnection.
- Offline readings are buffered and sent after reconnection.

## Learning Outcomes

- Understanding ESP32 WiFi communication.
- Learning MQTT protocol and data publishing.
- Implementing automatic reconnection.
- Using circular buffers for offline data storage.
- Handling unreliable network connections.

## Project Information

**Project Title:** IoT Sensor Monitoring with Offline Data Buffering

**Platform:** Wokwi

**Controller:** ESP32

**Communication:** WiFi and MQTT
