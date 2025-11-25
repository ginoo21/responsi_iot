#include <WiFi.h>
#include "DHT.h"

// WiFi Credential
const char* ssid = "Gedung B WPA";
const char* password = "123123123";

// Pin Sensor
#define DHTPIN 4            // Pin data DHT22
#define LIGHT_PIN 5         // Pin DO sensor cahaya

#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  
  // Mulai DHT
  dht.begin();

  // Set pin sensor cahaya sebagai input
  pinMode(LIGHT_PIN, INPUT);

  // Koneksi WiFi
  Serial.println("Menghubungkan ke WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi Terhubung!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {

  // Baca suhu & kelembapan dari DHT22
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Gagal membaca sensor DHT!");
    return;
  }

  // Baca sensor cahaya (digital)
  int lightValue = digitalRead(LIGHT_PIN);

  // Tampilkan data
  Serial.println("=== SENSOR DATA ===");
  Serial.print("Suhu       : ");
  Serial.print(t);
  Serial.println(" °C");

  Serial.print("Kelembapan : ");
  Serial.print(h);
  Serial.println(" %");

  Serial.print("Cahaya     : ");
  if (lightValue == 0)
    Serial.println("Gelap");
  else
    Serial.println("Terang");

  Serial.println("====================\n");

  delay(2000);
}