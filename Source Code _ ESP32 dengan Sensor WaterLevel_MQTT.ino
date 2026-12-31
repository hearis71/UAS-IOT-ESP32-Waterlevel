
#include <WiFi.h>
#include <PubSubClient.h>

// =================================
// KONFIGURASI WIFI
// =================================

const char* ssid = "NAMA_WIFI";
const char* password = "PASSWORD_WIFI";

// =================================
// KONFIGURASI MQTT MOSQUITTO
// =================================

// MQTT BROKER
const char* mqtt_server = "192.168.5.128";
const int mqtt_port = 1883;

// Jika Mosquitto tanpa username/password,
// biarkan kosong.
const char* mqtt_user = "";
const char* mqtt_password = "";

// =================================
// KONFIGURASI SENSOR
// =================================

#define SENSOR_PIN 34

// =================================
// TOPIC MQTT
// =================================

const char* topic_sensor = "esp32/waterlevel";
const char* topic_status = "esp32/status";

// =================================
// OBJEK WIFI DAN MQTT
// =================================

WiFiClient espClient;
PubSubClient client(espClient);

// =================================
// TIMER
// =================================

unsigned long previousMillis = 0;
const long interval = 2000;

// =================================
// KONEKSI WIFI
// =================================

void setup_wifi() {

  delay(10);

  Serial.println();
  Serial.print("Menghubungkan WiFi: ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);

    Serial.print(".");
  }

  Serial.println();

  Serial.println("WiFi Terhubung!");

  Serial.print("IP ESP32: ");
  Serial.println(WiFi.localIP());

}

// =================================
// KONEKSI MQTT
// =================================

void reconnect() {

  while (!client.connected()) {

    Serial.print("Menghubungkan MQTT...");

    String clientId = "ESP32-WaterLevel-";

    clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

    bool connected;

    if (strlen(mqtt_user) > 0) {

      connected = client.connect(
        clientId.c_str(),
        mqtt_user,
        mqtt_password,
        topic_status,
        1,
        true,
        "offline"
      );

    } else {

      connected = client.connect(
        clientId.c_str(),
        topic_status,
        1,
        true,
        "offline"
      );

    }

    if (connected) {

      Serial.println("MQTT Terhubung!");

      client.publish(
        topic_status,
        "online",
        true
      );

    } else {

      Serial.print("Gagal, state = ");
      Serial.println(client.state());

      Serial.println("Mencoba kembali dalam 5 detik...");

      delay(5000);

    }

  }

}

// =================================
// MEMBACA SENSOR
// =================================

int readSensor() {

  long total = 0;

  // Mengambil 10 sampel untuk
  // mengurangi fluktuasi pembacaan.

  for (int i = 0; i < 10; i++) {

    total += analogRead(SENSOR_PIN);

    delay(10);

  }

  return total / 10;

}

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(115200);

  pinMode(SENSOR_PIN, INPUT);

  analogReadResolution(12);

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);

  client.setKeepAlive(60);

  Serial.println("Sistem Water Level Siap!");

}

// =================================
// LOOP
// =================================

void loop() {

  // Periksa koneksi WiFi

  if (WiFi.status() != WL_CONNECTED) {

    setup_wifi();

  }

  // Periksa koneksi MQTT

  if (!client.connected()) {

    reconnect();

  }

  client.loop();

  // Membaca sensor setiap 2 detik

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    int sensorValue = readSensor();

    // Membuat data JSON

    String payload = "{";

    payload += "\"sensor\":\"waterlevel\",";
    payload += "\"value\":";
    payload += sensorValue;
    payload += ",\"device\":\"ESP32\"";

    payload += "}";

    // Mengirim data ke MQTT

    bool result = client.publish(
      topic_sensor,
      payload.c_str()
    );

    // Monitoring Serial

    Serial.println("======================");

    Serial.print("Nilai Sensor: ");
    Serial.println(sensorValue);

    Serial.print("Payload: ");
    Serial.println(payload);

    Serial.print("Status Publish: ");

    Serial.println(result ? "BERHASIL" : "GAGAL");

  }

}
