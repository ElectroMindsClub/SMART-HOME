# Smart House — Intelligent Home Security and Automation System

## Project Overview

Smart House is an Arduino-based home security and automation prototype designed to improve home safety, monitor environmental conditions, and automate selected household functions.

The system uses two Arduino Uno boards working together. The first board handles security and environmental monitoring, while the second manages automation and actuator control. The system integrates sensors, a keypad, an LCD display, servos, LEDs, and an alarm to demonstrate a modular approach to smart home systems.
---
## Problem Statement

Traditional homes require manual monitoring and control of several functions, such as security, gas detection, lighting, and environmental conditions. This can make it difficult to detect potential hazards quickly or manage certain household functions efficiently.

The Smart House project addresses these challenges by developing a prototype that combines security monitoring, environmental sensing, and automated control in a single system. It aims to demonstrate how electronic components and microcontrollers can be used to improve safety, convenience, and automation in a home environment.
---
## Objectives

The main objectives of the Smart House project are:

- Develop a prototype of an intelligent home security and automation system.
- Monitor environmental conditions, including temperature, humidity, and gas levels.
- Implement password-based access control using a keypad.
- Detect presence using an ultrasonic sensor.
- Automate selected functions, such as garden lighting and servo-controlled mechanisms.
- Establish communication between two Arduino Uno boards to divide system tasks.
- Demonstrate the integration of sensors, actuators, and microcontrollers in a practical home automation application.
## Features

- **Password-Based Access Control:** A keypad is used to enter a password for access authorization.
- **LCD Interface:** Displays system messages, prompts, and status information.
- **Environmental Monitoring:** Measures temperature and humidity using a DHT11 sensor.
- **Gas Detection:** Monitors gas-related levels using an MQ-135 sensor and activates an alarm when a threshold is reached.
- **Presence Detection:** Uses an HC-SR04 ultrasonic sensor to detect nearby objects or presence.
- **Automated Barrier:** Controls a servo motor to operate a garden barrier.
- **Automatic Window Control:** Uses a servo mechanism for window control in response to gas alerts.
- **Automatic Garden Lighting:** Uses an LDR to detect light conditions and control garden lighting.
- **Visual Status Indicators:** LEDs indicate different system states.
- **Inter-Arduino Communication:** Two Arduino Uno boards exchange information to coordinate security and automation functions.
## System Architecture

The Smart House prototype is divided into two main subsystems to distribute the tasks between two Arduino Uno boards.

### Arduino Uno 1 — Security and Monitoring

The first Arduino is responsible for security, user interaction, and environmental monitoring. It processes keypad inputs, manages password verification, displays information on the LCD, reads the environmental sensors, and handles gas-alert detection through the buzzer.

### Arduino Uno 2 — Automation and Actuation

The second Arduino is responsible for automation and actuator control. It processes presence detection, controls the garden barrier and window servos, manages automatic garden lighting according to ambient light conditions, and updates the system status through LEDs.

### Communication Between Boards

The two Arduino Uno boards communicate through serial communication using the SoftwareSerial library. This allows the monitoring subsystem to send status or control messages to the automation subsystem.

The two-board architecture separates monitoring and security functions from automation tasks, making the system more modular and easier to develop, test, and maintain.
---

## Hardware Components

The prototype is built using the following electronic components and modules:

| Component | Quantity | Purpose |
|---|---:|---|
| Arduino Uno | 2 | Main controllers |
| DHT11 Sensor | 1 | Temperature and humidity measurement |
| MQ-135 Sensor | 1 | Air quality and gas-related detection |
| HC-SR04 Ultrasonic Sensor | 1 | Presence/distance detection |
| Keypad | 1 | Password input |
| LCD Display (I2C) | 1 | User interface and system messages |
| Servo Motors | 2 | Barrier and window mechanisms |
| LDR | 1 | Ambient light detection |
| LEDs | 4 | System status indication |
| Buzzer | 1 | Audible alarm |
| Resistors | Various | Current limiting and circuit support |
| Jumper Wires | Various | Electrical connections |
| Breadboards | As required | Prototype circuit assembly |

For more details about each component and its function, refer to the hardware components document located in the `Hardware/BOM/` directory.
---

## Working Principle

The Smart House system operates through two Arduino Uno boards that work together to monitor the environment, handle security functions, and control automated mechanisms.

### 1. System Initialization

When powered on, both Arduino boards initialize their connected sensors, actuators, display, and communication interfaces. The monitoring subsystem sends a readiness message to the automation subsystem to establish communication.

### 2. Security and Access Control

The user interacts with the system through the keypad. The entered password is checked by the first Arduino. The LCD displays the corresponding status or feedback message. The system is designed to provide access authorization and trigger the appropriate response following successful authentication.

### 3. Environmental Monitoring

The DHT11 sensor measures temperature and humidity, while the MQ-135 sensor monitors air quality and gas-related changes. When the gas reading reaches the configured alert threshold, the system activates the buzzer and sends a warning message to the second Arduino.

### 4. Presence Detection

The HC-SR04 ultrasonic sensor measures the distance to nearby objects. The second Arduino uses the measured distance to determine whether presence is detected and updates the corresponding system indicator.

### 5. Automated Control

The automation subsystem controls the garden barrier and window mechanisms through servo motors. It also uses the LDR to monitor ambient light and automatically controls the garden lighting according to the detected light level.

### 6. System Communication

The two Arduino boards exchange serial messages to coordinate their operations. This communication allows the monitoring subsystem to transmit relevant status information and alerts to the automation subsystem.

### 7. Status Indication

LEDs provide visual feedback about selected system states, while the buzzer provides audible warnings during gas-alert conditions.

## Installation & Setup

### Hardware Requirements

Prepare the required electronic components listed in the Hardware Components section and assemble the circuits according to the project's wiring diagrams.

The prototype requires two Arduino Uno boards, sensors, actuators, a keypad, an LCD display, LEDs, a buzzer, and the necessary wiring and power connections.

### Software Requirements

- Arduino IDE
- Arduino Uno board support package
- Required libraries:
  - `DHT` library for the DHT11 sensor
  - `Keypad` library for keypad input
  - `LiquidCrystal_I2C` library for the I2C LCD
  - `SoftwareSerial` library for communication between the Arduino boards
  - `Servo` library for servo motor control

### Setup Procedure

1. Install the Arduino IDE.
2. Install the required libraries through the Arduino IDE Library Manager.
3. Connect the Arduino Uno boards to the computer using USB cables.
4. Open the corresponding firmware files located in `Software/Firmware/`.
5. Select the correct Arduino Uno board and COM port for each controller.
6. Upload the firmware to the first Arduino Uno.
7. Repeat the upload process for the second Arduino Uno.
8. Assemble the hardware and check all connections, including the serial communication wiring and common ground.
9. Power the prototype and verify that both controllers initialize correctly.
---

## Usage

1. Power on both Arduino Uno boards.
2. Wait for the system to initialize and display its startup messages on the LCD.
3. Use the keypad to enter the access password.
4. Observe the LCD for authentication feedback.
5. Monitor the temperature and humidity readings provided by the DHT11 sensor.
6. Observe the gas detection system and buzzer response when gas levels reach the configured threshold.
7. Observe the presence detection response from the ultrasonic sensor.
8. Test the garden barrier and window servo mechanisms.
9. Verify that the garden lighting responds to ambient light detected by the LDR.
10. Monitor the LEDs for visual indications of system status.

**Note:** The exact behavior of certain functions may depend on the current firmware version and hardware configuration. Some functions may require further testing or improvement.
## Results & Limitations

### Results

The Smart House prototype demonstrates the integration of electronic sensors, actuators, microcontrollers, and user-interface components in a home automation system.

The prototype implements password input, environmental monitoring, gas-alert signaling, presence detection, servo-based mechanisms, and automatic lighting control. The use of two Arduino Uno boards allows the system functions to be divided into separate monitoring and automation subsystems.

### Limitations

- The prototype is currently based on a physical wired implementation.
- Gas detection depends on the MQ-135 sensor readings and the configured threshold, which require calibration and testing.
- The communication between the two Arduino boards depends on reliable serial wiring and proper configuration.
- Some automation and security functions require additional testing to verify their reliability.
- The prototype is a demonstration system and is not intended to replace certified home security or safety equipment.

---

## Future Improvements

Several improvements could be considered for future versions of the Smart House project:

- Integrate a wireless communication system for remote monitoring and control.
- Develop a mobile application for user interaction and real-time notifications.
- Improve gas detection reliability through sensor calibration and testing.
- Add more sensors for monitoring additional environmental conditions.
- Improve the access-control mechanism and integrate a dedicated electronic door-lock actuator.
- Enhance the system's power supply and electrical protection.
- Optimize the firmware and communication protocol between the two controllers.
- Expand the automation functions to cover additional household applications.

---
## Team & Acknowledgements

### Project Team

This project was developed by members of the ElectroMinds Scientific Club.

### Acknowledgements

We would like to thank the ElectroMinds Scientific Club for providing a collaborative environment for learning, experimentation, and project development. We also acknowledge everyone who contributed to the realization of this prototype, through technical guidance, ideas, and support.
## License

This project is developed as an educational project within the ElectroMinds Scientific Club. The usage, distribution, and modification of its contents are subject to the license included in this repository.