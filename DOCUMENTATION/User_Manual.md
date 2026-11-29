# SMART HOUSE – USER MANUAL

## 1. Introduction
This manual explains how to operate the Smart House prototype.

## 2. Starting the System
1. Check all hardware connections.
2. Connect the power supply.
3. Wait for both Arduino boards to initialize.
4. Check the LCD and system status LEDs.

## 3. Security System
- Enter the password using the 4×4 keypad.
- The system checks the entered password.
- Access is granted or denied according to the password.
- The gas sensor monitors the surrounding air.
- The buzzer provides an alert when the gas threshold is exceeded.

## 4. Monitoring
The LCD displays system information, including temperature, humidity and security status.

## 5. Home Automation
- The ultrasonic sensor detects nearby objects.
- The LDR measures ambient light for automatic lighting.
- Servo motors control the window and barrier mechanisms.
- LEDs indicate different system statuses.

## 6. Safety Instructions
- Use the recommended power supply.
- Check wiring before powering the system.
- Do not expose electronic components to water.
- Disconnect power before changing connections.

## 7. Troubleshooting
- If the LCD is blank, check its power and I2C connections.
- If a sensor does not respond, check its wiring.
- If serial communication fails, check TX/RX connections and common GND.
