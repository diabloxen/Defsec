#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include "DFRobot_WiFi_IoT_Module.h"

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// WiFi module
SoftwareSerial mySerial(2, 3);
DFRobot_WiFi_IoT_Module_UART IoT(&mySerial);

const char *SSID = "DIABLO 0917";
const char *PASSWORD = "12345678";

// IFTTT detail
const char *IFTTT_EVENT = "alarm_triggered";
const char *IFTTT_KEY = "v2.jxWRSR3lQm-YJp9JLKGIL";


// Sensor and reset button
const int trigPin = 9;
const int echoPin = 10;
const int resetButton = 4;

// Distance settings
const int threshold = 50;
const int safeDistance = 60;

// Distance array
const int NUM_READINGS = 5;
float distances[NUM_READINGS];
int readingIndex = 0;

// Alarm state
bool alarmTriggered = false;
bool previousButtonState = HIGH;

float measureDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return 999;
  }

  return duration * 0.0343 / 2;
}

float averageDistance() {
  distances[readingIndex] = measureDistance();

  readingIndex++;
  if (readingIndex >= NUM_READINGS) {
    readingIndex = 0;
  }

  float total = 0;

  for (int i = 0; i < NUM_READINGS; i++) {
    total += distances[i];
  }

  return total / NUM_READINGS;
}

void sendEmailAlert() {
  Serial.println(F("Sending email..."));

  int result = IoT.IFTTTSendMessage(
    "Arduino Alarm Alert",
    "Movement detected!",
    "Your Arduino alarm has been triggered."
  );

  Serial.print(F("IFTTT result: "));
  Serial.println(result);

  if (result == 0) {
    Serial.println(F("IFTTT accepted the request."));
  } else {
    Serial.println(F("IFTTT request FAILED."));
  }
}

void setup() {
  Serial.begin(115200);
  mySerial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(resetButton, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();

  // Initialise distance array
  for (int i = 0; i < NUM_READINGS; i++) {
    distances[i] = 999;
  }

  lcd.setCursor(0, 0);
  lcd.print(F("Starting alarm"));

  while (IoT.begin() != 0) {
    Serial.println(F("Module init failed"));
    delay(1000);
  }

  while (IoT.connectWifi(SSID, PASSWORD) != 0) {
    Serial.println(F("Connecting WiFi..."));
    delay(1000);
  }
  Serial.println(F("WIFI CONNECTED..."));

  while (IoT.HTTPBegin("maker.ifttt.com") != 0) {
    Serial.println(F("HTTP setup failed"));
    delay(1000);
  }

  while (IoT.IFTTTBegin(IFTTT_EVENT, IFTTT_KEY) != 0) {
    Serial.println(F("IFTTT setup failed"));
    delay(1000);
  }

  lcd.clear();
  lcd.print(F("Alarm armed"));
  delay(1500);
}

void loop() {
  float distance = averageDistance();

  // Display distance
  lcd.setCursor(0, 0);

  if (alarmTriggered) {
    lcd.print(F("ALARM TRIGGERED "));
    lcd.setCursor(0, 1);
    lcd.print(F("Press reset     "));
  } else {
    lcd.print(F("Distance:       "));
    lcd.setCursor(0, 1);
    lcd.print(distance, 1);
    lcd.print(F(" cm       "));
  }

  // Trigger alarm once
  if (!alarmTriggered && distance < threshold) {
    alarmTriggered = true;

    lcd.clear();
    lcd.print(F("ALARM TRIGGERED"));

    sendEmailAlert();
  }

  // Detect reset button press
  bool buttonState = digitalRead(resetButton);

  if (previousButtonState == HIGH && buttonState == LOW) {

    delay(30); // Debounce

    if (digitalRead(resetButton) == LOW && alarmTriggered) {

      if (distance >= safeDistance) {
        alarmTriggered = false;

        lcd.clear();
        lcd.print(F("Alarm re-armed"));
        Serial.println(F("Alarm reset."));
        delay(1000);
      } else {
        lcd.clear();
        lcd.print(F("Area not clear"));
        lcd.setCursor(0, 1);
        lcd.print(F("Move away first"));
        delay(1000);
      }
    }
  }

  previousButtonState = buttonState;

  delay(100);
}
