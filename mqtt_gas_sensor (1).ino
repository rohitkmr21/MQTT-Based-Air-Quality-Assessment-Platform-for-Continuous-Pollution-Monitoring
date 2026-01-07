#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN 26 // GPIO 26 for DHT11
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Sensor Pins (ESP32 ADC1 recommended pins)
#define MQ_131 32  // Ozone Sensor
#define MQ_7   33  // CO Sensor
#define MQ_2   34  // Smoke/LPG Sensor
#define MQ_9   35  // Methane Sensor
#define MQ_135 25  // Air Quality Sensor

const int threshold = 500;  // Threshold value for gas concentration
const char* ssid = "ACTFIBERNET";
const char* password = "act12345";
const char* mqtt_server = "test.mosquitto.org";

WiFiClient espClient;
PubSubClient client(espClient);
LiquidCrystal_I2C lcd(0x27, 16, 2); // LCD I2C address, columns, rows

void connectWiFi() {
    Serial.print("Connecting to WiFi...");
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi connected");
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientId = "ESP32-client-";
    clientId += String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      client.subscribe("GasAlert");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
    Serial.begin(9600);
    dht.begin();
    lcd.init();
    lcd.backlight();
    connectWiFi();
    client.setServer(mqtt_server, 1883);
}

void loop() {
    if (!client.connected()) {
        reconnect();
    }
    client.loop();

    int gas_131 = analogRead(MQ_131);
    int gas_7 = analogRead(MQ_7);
    int gas_2 = analogRead(MQ_2);
    int gas_9 = analogRead(MQ_9);
    int gas_135 = analogRead(MQ_135);
    float t = dht.readTemperature();
    float h = dht.readHumidity();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(t);
    lcd.print("C");
    lcd.setCursor(0, 1);
    lcd.print("Hum: ");
    lcd.print(h);
    lcd.print("%");

    Serial.print("TEMPERATURE: ");
    Serial.println(t);
    Serial.print("HUMIDITY: ");
    Serial.println(h);
    delay(2000);

    lcd.clear(); // Clear to display gas readings
    lcd.setCursor(0, 0);
    if (gas_131 > threshold) {
        client.publish("GasAlert", "Ozone Level High!");
        Serial.println("Ozone level high");
        lcd.print("Ozone: High");
    } else {
        lcd.print("Ozone: Low ");
    }

    lcd.setCursor(0, 1);
    if (gas_7 > threshold) {
        client.publish("GasAlert", "CO Level High!");
        Serial.println("CO level high");
        lcd.print("CO: High ");
    } else {
        lcd.print("CO: Low ");
    }
    delay(2000);

    lcd.clear();
    lcd.setCursor(0, 0);
    if (gas_2 > threshold) {
        client.publish("GasAlert", "LPG/Smoke Level High!");
        Serial.println("Smoke level high");
        lcd.print("Smoke: High ");
    } else {
        lcd.print("Smoke: Low ");
    }

    lcd.setCursor(0, 1);
    if (gas_9 > threshold) {
        client.publish("GasAlert", "Methane Level High!");
        Serial.println("Methane level high");
        lcd.print("Methane: High ");
    } else {
        lcd.print("Methane: Low ");
    }
    delay(2000);

    lcd.clear();
    lcd.setCursor(0, 0);
    if (gas_135 > threshold) {
        client.publish("GasAlert", "Nitrogen Level High!");
        Serial.println("Nitrogen level high");
        lcd.print("Nitrogen: High ");
    } else {
        lcd.print("Nitrogen: Low ");
    }
     Serial.print("MQ_135 Sensor Value: ");
    Serial.println(gas_135);
    delay(2000);
     

    Serial.print("Gas Readings: ");
    Serial.print(gas_131); Serial.print(", ");
    Serial.print(gas_7); Serial.print(", ");
    Serial.print(gas_2); Serial.print(", ");
    Serial.print(gas_9); Serial.print(", ");
    Serial.print(gas_135); Serial.println();

    delay(3000); // Wait before next cycle
}
