#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

// WiFi untuk Wokwi
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT Broker
const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;

// MQTT Topic
const char* topicLED = "ESP32/LED";
const char* topicBUZZER = "ESP32/BUZZER";
const char* topicSUHU = "ESP32/SUHU";
const char* topicKELEMBAPAN = "ESP32/KELEMBAPAN";

// Pin ESP32
#define LED_PIN 2
#define BUZZER_PIN 5
#define DHT_PIN 4
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

WiFiClient espClient;
PubSubClient client(espClient);

// Timer publish sensor
unsigned long previousMillis = 0;
const long interval = 5000;

// Timer buzzer non-blocking
bool buzzerAktif = false;
unsigned long buzzerStartMillis = 0;
const long buzzerDuration = 3000;

void setup_wifi() {
  Serial.println();
  Serial.println("Menghubungkan ke WiFi Wokwi...");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi terhubung");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Pesan diterima dari topik: ");
  Serial.print(topic);
  Serial.print(" | Data: ");
  Serial.println(message);

  if (String(topic) == topicLED) {
    if (message == "1") {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED ON");
    } else if (message == "0") {
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED OFF");
    }
  }

  if (String(topic) == topicBUZZER) {
    if (message == "1") {
      digitalWrite(BUZZER_PIN, HIGH);
      buzzerAktif = true;
      buzzerStartMillis = millis();
      Serial.println("BUZZER ON selama 3 detik");
    }
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Menghubungkan ke MQTT broker... ");

    String clientId = "ESP32-Wokwi-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str())) {
      Serial.println("Terhubung ke broker.emqx.io");

      client.subscribe(topicLED);
      client.subscribe(topicBUZZER);

      Serial.println("Subscribe berhasil:");
      Serial.println(topicLED);
      Serial.println(topicBUZZER);
    } else {
      Serial.print("Gagal, rc=");
      Serial.print(client.state());
      Serial.println(" coba lagi dalam 5 detik");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }

  client.loop();

  unsigned long currentMillis = millis();

  if (buzzerAktif && currentMillis - buzzerStartMillis >= buzzerDuration) {
    digitalWrite(BUZZER_PIN, LOW);
    buzzerAktif = false;
    Serial.println("BUZZER OFF");
  }

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    float suhu = dht.readTemperature();
    float kelembapan = dht.readHumidity();

    if (isnan(suhu) || isnan(kelembapan)) {
      Serial.println("Gagal membaca sensor DHT11");
      return;
    }

    char suhuString[8];
    char kelembapanString[8];

    dtostrf(suhu, 1, 2, suhuString);
    dtostrf(kelembapan, 1, 2, kelembapanString);

    client.publish(topicSUHU, suhuString);
    client.publish(topicKELEMBAPAN, kelembapanString);

    Serial.print("Publish Suhu ke ESP32/SUHU: ");
    Serial.println(suhuString);

    Serial.print("Publish Kelembapan ke ESP32/KELEMBAPAN: ");
    Serial.println(kelembapanString);
  }
}
