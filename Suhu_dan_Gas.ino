#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// Konfigurasi sensor DHT
#define DHTPIN 4            // Pin data DHT22 terhubung ke GPIO 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// Sensor gas pada pin analog
#define GAS_SENSOR_PIN 34

// WiFi credentials
const char* ssid = "eka";
const char* password = "12345678";

// Alamat IP server (XAMPP)
const char* serverName = "http://192.168.153.239/iot/insert_data.php";

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_Bluetooth");  // Nama Bluetooth yang muncul di Android
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan ke WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi tersambung");
  Serial.print("Alamat IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Baca data sensor
  float suhu = dht.readTemperature();
  float kelembapan = dht.readHumidity();
  int nilaiGas = analogRead(GAS_SENSOR_PIN);

  // Validasi data DHT
  if (isnan(suhu) || isnan(kelembapan)) {
    Serial.println("Gagal membaca sensor DHT!");
    delay(5000);
    return;
  }

  // Format data untuk Bluetooth
  String dataBT = 
    "Suhu: " + String(suhu, 2) + "°C, " +
    "Kelembapan: " + String(kelembapan, 2) + "%, " +
    "Gas: " + String(nilaiGas);

  Serial.println(dataBT);     // Tampilkan di Serial Monitor
  SerialBT.println(dataBT);   // Kirim ke aplikasi Android via Bluetooth

  // Kirim ke server via HTTP
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String serverPath = String(serverName) + 
      "?suhu=" + String(suhu, 2) +
      "&kelembapan=" + String(kelembapan, 2) +
      "&gas=" + String(nilaiGas);

    http.begin(serverPath);
    int httpResponseCode = http.GET();

    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.print("Respon server: ");
      Serial.println(response);
    } else {
      Serial.print("Gagal mengirim data. Kode error: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  } else {
    Serial.println("WiFi tidak tersambung.");
  }

  delay(5000); // Kirim data setiap 5 detik
}
