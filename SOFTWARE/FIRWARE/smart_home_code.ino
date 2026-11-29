

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <DHT.h>
#include <SoftwareSerial.h>

// ================= LCD =================
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ================= DHT11 =================
#define DHTPIN 3
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// ================= MQ-135 =================
#define GAS_PIN A0
#define BUZZER_PIN 11

// IMPORTANT:
// Your MQ-135 value DECREASES when gas is detected.
// Adjust threshold after calibration.
const int GAS_THRESHOLD = 400;

// ================= COMMUNICATION =================
// RX = A2, TX = A3
SoftwareSerial communication(A2, A3);

// ================= KEYPAD =================
const byte ROWS = 4;
const byte COLS = 4;

// Corrected keypad matrix
char keys[ROWS][COLS] = {
  {'1', '4', '7', '*'},
  {'2', '5', '8', '0'},
  {'3', '6', '9', '#'},
  {'A', 'B', 'C', 'D'}
};

// Pin order based on your keypad diagnostic test
byte rowPins[ROWS] = {6, 5, 4, 2};
byte colPins[COLS] = {10, 9, 8, 7};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// ================= PASSWORD =================
const String PASSWORD = "1234";

String enteredPassword = "";

// ================= GAS ALARM =================
bool gasAlarm = false;
bool lastGasAlarm = false;

// ================= SENSOR TIMING =================
unsigned long lastSensorRead = 0;

const unsigned long SENSOR_INTERVAL = 2000;

float temperature = 0;
float humidity = 0;

int gasValue = 0;

// ================= LCD DISPLAY =================
bool passwordScreen = false;

// ================= COMMUNICATION =================
void sendCommand(const char* command) {
  communication.println(command);
  Serial.print("Sent command: ");
  Serial.println(command);
}

// ================= SETUP =================
void setup() {

  Serial.begin(9600);
  communication.begin(9600);

  pinMode(BUZZER_PIN, OUTPUT);

  dht.begin();

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART HOME");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  sendCommand("SYSTEM_READY");

  delay(1500);

  lcd.clear();

  Serial.println("Arduino 1 Ready");
  Serial.println("Keypad corrected");
}

// ================= MAIN LOOP =================
void loop() {

  readGasSensor();

  readDHT11();

  readKeypad();
}

// ================= GAS SENSOR =================
void readGasSensor() {

  gasValue = analogRead(GAS_PIN);

  // Your sensor reading decreases when gas is detected
  gasAlarm = (gasValue >= GAS_THRESHOLD);

  // -------- GAS DETECTED --------
  if (gasAlarm) {

    tone(BUZZER_PIN, 1000);

    if (!lastGasAlarm) {

      sendCommand("GAS_ON");

      Serial.println("GAS ALERT!");

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("!!! GAS ALERT !!!");

      lcd.setCursor(0, 1);
      lcd.print("Value: ");
      lcd.print(gasValue);
    }
  }

  // -------- NORMAL AIR --------
  else {

    noTone(BUZZER_PIN);

    if (lastGasAlarm) {

      sendCommand("GAS_CLEAR");

      Serial.println("Gas level normal");

      lcd.clear();

      passwordScreen = false;
    }
  }

  lastGasAlarm = gasAlarm;

  // Display gas value in Serial Monitor
  Serial.print("Gas value: ");
  Serial.println(gasValue);
}

// ================= DHT11 =================
void readDHT11() {

  if (millis() - lastSensorRead >= SENSOR_INTERVAL) {

    lastSensorRead = millis();

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (!isnan(h) && !isnan(t)) {

      humidity = h;
      temperature = t;

      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.print(" C | Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");

      // Do not overwrite password screen or gas alert
      if (!gasAlarm && enteredPassword.length() == 0) {

        lcd.setCursor(0, 0);
        lcd.print("Temp: ");
        lcd.print(temperature, 1);
        lcd.print((char)223);
        lcd.print("C     ");

        lcd.setCursor(0, 1);
        lcd.print("Humidity: ");
        lcd.print(humidity, 0);
        lcd.print("%     ");
      }

    } else {

      Serial.println("DHT11 reading error");

      if (!gasAlarm && enteredPassword.length() == 0) {

        lcd.setCursor(0, 0);
        lcd.print("DHT11 Error     ");
      }
    }
  }
}

// ================= KEYPAD =================
void readKeypad() {

  char key = keypad.getKey();

  if (key == NO_KEY) {
    return;
  }

  Serial.print("Pressed key: ");
  Serial.println(key);

  // Do not change gas alert display
  if (gasAlarm) {
    return;
  }

  // -------- NUMBERS --------
  if (key >= '0' && key <= '9') {

    if (enteredPassword.length() < 4) {

      enteredPassword += key;

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Enter Password:");

      lcd.setCursor(0, 1);
      lcd.print("Password: ");

      for (int i = 0; i < enteredPassword.length(); i++) {
        lcd.print("*");
      }

      passwordScreen = true;
    }
  }

  // -------- CLEAR (*) --------
  else if (key == '*') {

    enteredPassword = "";

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Password Cleared");

    Serial.println("Password cleared");

    passwordScreen = true;
  }

  // -------- CONFIRM (#) --------
  else if (key == '#') {

    if (enteredPassword == PASSWORD) {

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Access Granted");

      lcd.setCursor(0, 1);
      lcd.print("Door Unlocking");

      sendCommand("UNLOCK");

      Serial.println("Correct password");
      Serial.println("Door unlock command sent");

      tone(BUZZER_PIN, 1500, 200);

    } else {

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Access Denied");

      lcd.setCursor(0, 1);
      lcd.print("Wrong Password");

      Serial.println("Wrong password");

      tone(BUZZER_PIN, 400, 500);
    }

    enteredPassword = "";

    passwordScreen = false;

    delay(1000);

    lcd.clear();
  }

  // -------- OTHER KEYS --------
  else {

    Serial.println("Key not used");
  }
}
