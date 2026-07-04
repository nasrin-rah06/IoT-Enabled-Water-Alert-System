#define BLYNK_TEMPLATE_ID "TMPL6jzfu88pK"
#define BLYNK_TEMPLATE_NAME "IoT Enabled Water Alert System"
#define BLYNK_AUTH_TOKEN "LBOHjLs_SUZz9nZMCyJXOlw-ZSszUgBP"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "dlink-M921-63f4";
char pass[] = "qmnhs32548";

const int sensorPin = 32;
const int greenLED = 25;
const int yellowLED = 26;
const int redLED = 27;
const int buzzer = 14;

bool alertSent = false;
bool buzzerActive = false;
unsigned long buzzerStartTime = 0;

void setup() {
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void loop() {
  Blynk.run();  // keep Blynk connection alive

  int sensorValue = analogRead(sensorPin);
  Serial.print("Water Sensor Value: ");
  Serial.println(sensorValue);

  // Send data to Blynk app
  Blynk.virtualWrite(V0, sensorValue);

  // LED and buzzer logic
  if (sensorValue >= 800 && sensorValue <= 1200) {
    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);
    digitalWrite(buzzer, LOW);
    alertSent = false;
    buzzerActive = false;

  } else if (sensorValue >= 1300 && sensorValue <= 1500) {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(redLED, LOW);
    digitalWrite(buzzer, LOW);
    alertSent = false;
    buzzerActive = false;

  } else if (sensorValue >= 1550) {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, HIGH);

    if (!alertSent) {
      Blynk.logEvent("critical_alert", "Water level critical! Immediate action needed!");
      alertSent = true;
    }

    if (!buzzerActive) {
      digitalWrite(buzzer, HIGH);
      buzzerStartTime = millis();
      buzzerActive = true;
    }
  } else {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);
    digitalWrite(buzzer, LOW);
    alertSent = false;
    buzzerActive = false;
  }

  // Stop buzzer after 3 seconds
  if (buzzerActive && millis() - buzzerStartTime >= 3000) {
    digitalWrite(buzzer, LOW);
    buzzerActive = false;
  }

  delay(500);
}
