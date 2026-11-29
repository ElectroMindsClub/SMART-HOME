


#include <Servo.h>
#include <SoftwareSerial.h>

// Communication with Arduino 1
// RX = A2, TX = A3
SoftwareSerial communication(A2, A3);

// LEDs
#define LED_DOOR 3
#define LED_GAS 4
#define LED_PRESENCE 5
#define LED_READY 6

// Servos
#define BARRIER_SERVO_PIN 7
#define WINDOW_SERVO_PIN 8

Servo barrierServo;
Servo windowServo;

// Ultrasonic sensor
#define TRIG_PIN 9
#define ECHO_PIN 10

// LDR and garden LED
#define LDR_PIN A0
#define GARDEN_LED A1

// Servo angles: adjust for your mechanism
const int BARRIER_CLOSED = 0;
const int BARRIER_OPEN = 90;

const int WINDOW_CLOSED = 70;
const int WINDOW_OPEN = 120;

// Sensor settings
const int PRESENCE_DISTANCE = 30;
const int LIGHT_THRESHOLD = 500;

// Timing
const unsigned long BARRIER_CLOSE_DELAY = 3000;
const unsigned long SENSOR_INTERVAL = 150;
const unsigned long LIGHT_INTERVAL = 500;

// States
bool barrierOpen = false;
bool windowOpen = false;
bool gasWarning = false;

unsigned long lastPresenceTime = 0;
unsigned long lastDistanceRead = 0;
unsigned long lastLightRead = 0;

void setup() {
  Serial.begin(9600);
  communication.begin(9600);

  pinMode(LED_DOOR, OUTPUT);
  pinMode(LED_GAS, OUTPUT);
  pinMode(LED_PRESENCE, OUTPUT);
  pinMode(LED_READY, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(GARDEN_LED, OUTPUT);

  barrierServo.attach(BARRIER_SERVO_PIN);
  windowServo.attach(WINDOW_SERVO_PIN);

  // Initial positions
  barrierServo.write(BARRIER_CLOSED);
  windowServo.write(WINDOW_CLOSED);

  digitalWrite(LED_READY, HIGH);

  Serial.println("SMART HOME - ARDUINO 2 READY");
}

void loop() {
  receiveCommands();
  checkGardenBarrier();
  checkGardenLight();
}

// Receive gas commands from Arduino 1
void receiveCommands() {
  if (communication.available()) {
    String command = communication.readStringUntil('\n');
    command.trim();

    Serial.print("Received: ");
    Serial.println(command);

    if (command == "GAS_ON") {
      gasWarning = true;
      openWindow();
    }

    else if (command == "GAS_CLEAR") {
      gasWarning = false;
      closeWindow();
    }

    else if (command == "SYSTEM_READY") {
      digitalWrite(LED_READY, HIGH);
    }
  }
}

// Garden barrier controlled by ultrasonic sensor
void checkGardenBarrier() {
  if (millis() - lastDistanceRead >= SENSOR_INTERVAL) {
    lastDistanceRead = millis();

    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);

    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH, 30000);

    if (duration == 0) {
      if (barrierOpen &&
          millis() - lastPresenceTime >= BARRIER_CLOSE_DELAY) {
        closeBarrier();
      }
      return;
    }

    float distance = duration * 0.0343 / 2.0;

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (distance > 0 && distance <= PRESENCE_DISTANCE) {
      lastPresenceTime = millis();

      digitalWrite(LED_PRESENCE, HIGH);

      if (!barrierOpen) {
        openBarrier();
      }
    } else {
      digitalWrite(LED_PRESENCE, LOW);

      if (barrierOpen &&
          millis() - lastPresenceTime >= BARRIER_CLOSE_DELAY) {
        closeBarrier();
      }
    }
  }
}

void openBarrier() {
  barrierServo.write(BARRIER_OPEN);
  barrierOpen = true;

  digitalWrite(LED_DOOR, HIGH);

  Serial.println("GARDEN BARRIER OPEN");
}

void closeBarrier() {
  barrierServo.write(BARRIER_CLOSED);
  barrierOpen = false;

  digitalWrite(LED_DOOR, LOW);

  Serial.println("GARDEN BARRIER CLOSED");
}

// Window controlled by gas detector
void openWindow() {
  if (!windowOpen) {
    windowServo.write(WINDOW_OPEN);
    windowOpen = true;

    digitalWrite(LED_GAS, HIGH);

    Serial.println("GAS DETECTED - WINDOW OPEN");
  }
}

void closeWindow() {
  if (windowOpen) {
    windowServo.write(WINDOW_CLOSED);
    windowOpen = false;

    digitalWrite(LED_GAS, LOW);

    Serial.println("GAS NORMAL - WINDOW CLOSED");
  }
}

// Automatic garden lighting
void checkGardenLight() {
  if (millis() - lastLightRead >= LIGHT_INTERVAL) {
    lastLightRead = millis();

    int lightValue = analogRead(LDR_PIN);

    Serial.print("Light level: ");
    Serial.println(lightValue);

    if (lightValue < LIGHT_THRESHOLD) {
      digitalWrite(GARDEN_LED, HIGH);
    } else {
      digitalWrite(GARDEN_LED, LOW);
    }
  }
}
