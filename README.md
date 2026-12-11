# IoT-Based IR Remote Control System Using ESP32
IoT-Based IR Remote Control System using ESP32, Wi-Fi and Infrared communication.

## Project Overview

This project demonstrates an IoT-based remote control system using the ESP32 microcontroller. It combines traditional Infrared (IR) remote control with Wi-Fi connectivity and a web server to demonstrate the control of multiple electronic appliances.

The system is designed to control a Television, Air Conditioner and Fan using an IR remote. LEDs represent the appliances during simulation.

## Features

- IR remote-based appliance control.
- ESP32 Wi-Fi connectivity.
- HTTP web server with a control webpage.
- Individual control of TV, AC and Fan.
- LED blinking confirmation when an appliance is switched ON.
- Serial Monitor output displaying received IR commands and device status.

## Components Used

- ESP32 DevKitC V4
- IR Receiver
- IR Remote
- Red LED (TV indicator)
- Green LED (AC indicator)
- Blue LED (Fan indicator)
- 220Ω resistors
- Wokwi Simulator

## Pin Connections

|     Component   |ESP32GPIO|
|-----------------|---------|
| IR Receiver OUT | GPIO 15 |
| TV Red LED      | GPIO 18 |
| AC Green LED    | GPIO 19 |
| Fan Blue LED    | GPIO 21 |

Each LED is connected in series with a 220Ω resistor.

## IR Remote Button Configuration

| Remote Button | Command (Decimal) |Function|
|---------------|-------------------|--------|
| 0             | 104               | TV ON  |
| 1             | 48                | TV OFF |
| 3             | 122               | AC ON  |
| 4             | 16                | AC OFF |
| 5             | 56                | Fan ON |
| 6             | 90                | Fan OFF|

## Working Principle

1. The IR receiver detects signals transmitted by the remote.
2. The ESP32 decodes the received IR commands.
3. Based on the command, the corresponding appliance indicator LED is activated or deactivated.
4. When an ON command is received, the respective LED blinks three times and then remains ON.
5. The ESP32 connects to Wi-Fi using the Wokwi guest network.
6. An HTTP web server provides a webpage with control buttons for the appliances.
7. The Serial Monitor displays the received IR commands and device status.

## Software and Technologies

- Arduino C++
- ESP32
- IRremote Library
- Wi-Fi
- HTTP Web Server
- Wokwi Simulation Platform

## Repository Files

- `sketch.ino` – Main ESP32 program.
- `diagram.json` – Wokwi circuit configuration.
- `libraries.txt` – Required Arduino library.

## Simulation

The project was developed and tested using the Wokwi online simulator.

The current simulation demonstrates IR-based appliance control, Wi-Fi connectivity, web server operation and LED status indication.

Direct smartphone access to the simulated ESP32 web server has not been demonstrated in the current Wokwi setup.

## Future Scope

- Physical hardware implementation using ESP32.
- Smartphone-based appliance control over a local Wi-Fi network.
- Integration with actual IR-controlled appliances.
- Development of a dedicated mobile application.
- Expansion to additional home appliances.

## Project Status
Simulation completed and tested.

Developed as an academic project in Electronics and Telecommunication Engineering.
Simulation completed and tested.

**Developed as an academic project in Electronics and Telecommunication Engineering.**
