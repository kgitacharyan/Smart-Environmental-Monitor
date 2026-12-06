#include "DHTesp.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int DHT_PIN = 15;
const int LED_PIN = 2;          // Connected through 220 ohm resistor to red LED anode
const float TEMP_THRESHOLD = 30.0;

DHTesp dhtSensor;
LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long previousMillis = 0;
const unsigned long interval = 2000; // Non-blocking 2000ms sampling interval

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

  Wire.begin(21, 22); // ESP32 SDA = 21, SCL = 22
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Env Monitor Ready");
  lcd.setCursor(0, 1);
  lcd.print("Reading DHT22...");

  Serial.println("Smart Environmental Monitor");
  Serial.println("---------------------------");
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    TempAndHumidity data = dhtSensor.getTempAndHumidity();

    if (dhtSensor.getStatus() != 0) {
      Serial.println("Sensor reading failed!");
      digitalWrite(LED_PIN, LOW);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Sensor Error!");
    } else {
      Serial.print("Temperature: ");
      Serial.print(data.temperature, 1);
      Serial.println(" °C");

      Serial.print("Humidity: ");
      Serial.print(data.humidity, 1);
      Serial.println(" %");

      bool alert = data.temperature > TEMP_THRESHOLD;
      digitalWrite(LED_PIN, alert ? HIGH : LOW);

      if (alert) {
        Serial.println("ALERT: Temperature > 30.0 °C (LED ON)");
      }

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("T:");
      lcd.print(data.temperature, 1);
      lcd.print("C ");
      lcd.print(alert ? "ALERT!" : "OK");

      lcd.setCursor(0, 1);
      lcd.print("H:");
      lcd.print(data.humidity, 1);
      lcd.print("% RH");
    }

    Serial.println("---------------------------");
  }
}