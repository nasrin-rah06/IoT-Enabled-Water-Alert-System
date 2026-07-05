# IoT-Enabled-Water-Alert-System
This is a First Year Electrical project for the B.Tech Computer Science Engineering (CSE) Program.

This project implements a Smart Water Alert System using an **ESP32 microcontroller** and the **Blynk IoT platform** for real-time monitoring and alerts. The system detects water levels and visually and audibly signals the status, while also sending live data and notifications to the user's phone via Blynk.

COMPONENTS USED:

ESP32 Microcontroller, Water Sensor(Arduino Kit), Green, Yellow and Red LEDs, Buzzer, Wires, Breadboard.

DESCRIPTION:

When the water level is in a safe region, the Green LED stays on. This accounts for normal readings.

When it reaches a borderline level before critical action is needed, the Yellow LED turns on and the others stay off.

At danger levels, the Red LED turns on, and buzzer rings alarm.

The sensor continuously reads the water level and sends data to the ESP32.
- Based on the reading, the ESP32 turns on the corresponding LED.
- At risk levels, the buzzer is triggered and a notification is pushed to the user's phone via the Blynk app to indicate immediate action needed.
- All real-time readings are displayed on a Blynk dashboard widget for continuous monitoring.

## Connection

![Circuit Connections](esp32.jpeg)

## Blynk Setup

1. Create a new template on the [Blynk Console](https://blynk.cloud/)
2. Add a **Gauge/Value widget** for real-time water level readings
3. Enable **notifications** for the danger-level event
4. Get your **Template ID**, **Template Name**, and **Auth Token**
5. Replace the placeholders in the code (access file "1oT_Enabled_2.ino"):

```cpp
#define BLYNK_TEMPLATE_ID "your_template_id"
#define BLYNK_TEMPLATE_NAME "your_template_name"
#define BLYNK_AUTH_TOKEN "your_auth_token"

char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PWD";
```

## Software Requirements

- [Arduino IDE](https://www.arduino.cc/en/software)
- ESP32 Board Package (installed via Arduino IDE Board Manager)
- Blynk Library (installed via Arduino IDE Library Manager)

## Getting Started
1. Clone this repository
2. Open `1oT_Enabled_2.ino` in Arduino IDE
3. Install ESP32 board package and Blynk library
4. Update WiFi credentials and Blynk Template ID/Token in the code
5. Select correct board and port, then upload
6. Open Blynk app to view readings and receive alerts
