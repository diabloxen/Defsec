# Defsec Group

# Musuem exhibit Proximity Detection System

## 1. Project Overview

This project is an Arduino-based proximity detection system designed around the concept of interactive museum exhibits.

The system uses an ultrasonic sensor to detect when a person or object approaches a designated area. It continuously measures distance and identifies when something enters a predefined proximity zone.

The original project was developed as a smart alarm system. Its scope has since changed to focus on proximity detection, similar to the sensors used in museums to detect visitors approaching an exhibit.

The system uses a Maker UNO microcontroller, an HC-SR04 ultrasonic sensor, a 16x2 LCD and a DFRobot TEL0126 Wi-Fi module.

## 2. Project Aim


- Detect the presence of a person or object within a specified distance.
- Identify when something enters the detection zone.
- Send an email notification when the proximity threshold is crossed.
- Allow the system to be manually reset and re-armed.
- Use an array to store and process multiple distance readings.

T

## 3. Hardware Components

| Component | Purpose |
|---|---|
| Maker UNO | Main microcontroller |
| HC-SR04 ultrasonic sensor | Measures distance |
| 16x2 LCD with I2C backpack | Displays distance and system status |
| DFRobot Gravity Wi-Fi IoT Module (TEL0126) | Provides Wi-Fi connectivity |
| push button | Manual reset and re-arming |



## 4. Circuit Connections

### Maker UNO and HC-SR04

| HC-SR04 pin | Maker UNO pin |
|---|---|
| VCC | 5V |
| GND | GND |
| TRIG | D9 |
| ECHO | D10 |

### Maker UNO and LCD

| LCD pin | Maker UNO pin |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

LCD I2C address: `0x27`

### Maker UNO and TEL0126

The TEL0126 is configured in UART mode.

| TEL0126 pin | Maker UNO pin |
|---|---|
| D/T | D2 |
| C/R | D3 |
| GND | GND |
| VCC | 5V |

Serial communication baud rate: 9600.

### Reset Button

| Button connection | Maker UNO |
|---|---|
| One side | D4 |
| Opposite side | GND |

The button is configured using `INPUT_PULLUP`, so no external resistor is required.

The button should be positioned across the centre gap of the breadboard.

## 5. Software and Libraries

The project is programmed using the Arduino IDE and C++.

Required libraries:

- `Wire.h`
- `LiquidCrystal_I2C.h`
- `SoftwareSerial.h`
- `DFRobot_WiFi_IoT_Module.h`

The program uses:

- Digital input and output.
- Ultrasonic distance measurement.
- Arrays and loops.
- Conditional statements.
- Boolean variables.
- Functions.
- Serial communication.
- I2C communication.
- Wi-Fi connectivity.
- HTTP requests through IFTTT.

## 6. How the System Works

### Step 1: Initialisation

When powered on, the Maker UNO:

1. Initialises the LCD.
2. Configures the ultrasonic sensor and reset button.
3. Initialises the distance array.
4. Establishes communication with the TEL0126.
5. Connects to the configured Wi-Fi network.
6. Initialises the IFTTT connection.

The LCD then displays the armed status.

### Step 2: Distance Detection

The HC-SR04 measures the distance between the sensor and the nearest detected object.

The measurement is calculated using the ultrasonic echo duration:

`Distance = Duration × 0.0343 / 2`

The result is expressed in centimetres.

### Step 3: Array Processing

The system uses an array containing five distance readings:

`float distances[NUM_READINGS];`

The array is initialised to 999 in the setup function.

This is intentional: 999 acts as a placeholder for an empty or unavailable reading, rather than an actual measured distance.

A loop calculates the average of the five stored values. This helps smooth variations in individual sensor readings.

### Step 4: Proximity Detection

The current detection threshold is 50 cm.

When the average measured distance falls below 50 cm, the system identifies that an object or person has entered the proximity zone.

### Step 5: Email Notification

When the proximity threshold is crossed, the system sends an email through the TEL0126 Wi-Fi module and IFTTT.

The current email notification contains:

- Subject: Arduino Alarm Alert
- Message: Movement detected!
- Additional information: Your Arduino alarm has been triggered.

The email functionality is retained from the original implementation and can be adapted to use museum-specific wording.

### Step 6: Manual Reset

Once the detection event has occurred, the system enters a locked state.

It does not repeatedly send notifications.

The reset button must be pressed to re-arm the system.

For the system to re-arm, the measured distance must be at least 60 cm.

This creates a separation between the detection threshold and the reset threshold.

## 7. Important Program Variables

| Variable | Current value | Purpose |
|---|---:|---|
| `trigPin` | 9 | Ultrasonic trigger |
| `echoPin` | 10 | Ultrasonic echo |
| `resetButton` | 4 | Manual reset |
| `threshold` | 50 cm | Proximity detection |
| `safeDistance` | 60 cm | Re-arm distance |
| `NUM_READINGS` | 5 | Number of stored readings |
| `readingIndex` | 0 | Current array position |
| `alarmTriggered` | false | Stores the system state |
| `previousButtonState` | HIGH | Detects button presses |

## 8. Memory Optimisation

The Maker UNO has limited memory, so memory efficiency is important.

The program uses the Arduino `F()` macro for many LCD and Serial text strings.

For example:

`Serial.println(F("WiFi connected"));`

This stores constant text in Flash memory instead of using valuable SRAM.

The distance array is also kept relatively small, containing only five floating-point values.

## 9. IFTTT Email Integration

The system uses IFTTT Webhooks to send email notifications.

The configured event name is:

`alarm_triggered`

The Webhooks service uses:

`maker.ifttt.com`

The system requires:

- A working Wi-Fi network.
- A configured IFTTT account.
- A Webhooks event.
- A valid private Webhooks key.
- An enabled email action.

Wi-Fi credentials and the Webhooks key are stored in the Arduino sketch and must be configured before uploading.

**Security note:** Never publish the actual Wi-Fi password or IFTTT key in a public repository.

## 10. Current System Behaviour

| Condition | System response |
|---|---|
| System powered on | Initialises and connects to Wi-Fi |
| Normal operation | Measures and displays distance |
| Object enters within 50 cm | Triggers proximity event |
| Proximity event triggered | Sends one email |
| Event already triggered | Prevents repeated emails |
| Reset button pressed while area is clear | Re-arms the system |
| Reset button pressed while area is too close | Refuses to re-arm |

## 11. Testing and Verification

The following components have been tested during development:

- LCD display and I2C communication.
- HC-SR04 ultrasonic distance measurement.
- TEL0126 UART communication.
- Wi-Fi connection.
- IFTTT Webhooks integration.
- Email notification delivery.
- Tactile push-button reset.
- Array-based distance processing.
- Memory optimisation using the `F()` macro.

The combined system has been tested, and the email notification functionality is working.


