#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL6FHzO2SLp"
#define BLYNK_TEMPLATE_NAME "Pengendali Kipas Otomatis Berbasis Suhu"
#define BLYNK_AUTH_TOKEN "GV-45CCNyI_meg9Zch-TUlpT-eKk4kB-"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

// ================= WIFI =================
char ssid[] = "Infinix NOTE 30";
char pass[] = "11111111";

// ================= PIN ==================
#define DHTPIN D5
#define DHTTYPE DHT11
#define RELAY_PIN D1   // Relay aktif LOW

// ================= OBJECT ===============
DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// ================= VARIABLE =============
float suhu = 0;
float kelembapan = 0;

int modeManual = 0;    // V2 (1 = manual, 0 = otomatis)
int manualRelay = 0;  // V3

float batasSuhu = 32.5;

// ================= BLYNK =================
BLYNK_WRITE(V2) {   // MODE
  modeManual = param.asInt();
}

BLYNK_WRITE(V3) {   // MANUAL ON/OFF
  manualRelay = param.asInt();
}

// ================= FUNCTION ==============
void bacaDHT_dan_kontrol() {
  suhu = dht.readTemperature();
  kelembapan = dht.readHumidity();

  if (isnan(suhu) || isnan(kelembapan)) {
    Serial.println("Gagal membaca DHT11");
    return;
  }

  // Kirim data ke Blynk
  Blynk.virtualWrite(V0, suhu);
  Blynk.virtualWrite(V1, kelembapan);

  // ===== LOGIKA RELAY =====
  if (modeManual == 1) {
    // ===== MODE MANUAL =====
    if (manualRelay == 1) {
      digitalWrite(RELAY_PIN, LOW);   // Kipas ON
    } else {
      digitalWrite(RELAY_PIN, HIGH);  // Kipas OFF
    }
  } else {
    // ===== MODE OTOMATIS =====
    if (suhu >= batasSuhu) {
      digitalWrite(RELAY_PIN, LOW);   // Kipas ON
    } else {
      digitalWrite(RELAY_PIN, HIGH);  // Kipas OFF
    }
  }

  // ===== SERIAL MONITOR =====
  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.print(" °C | Kelembapan: ");
  Serial.print(kelembapan);
  Serial.print(" % | Mode: ");
  Serial.println(modeManual ? "MANUAL" : "OTOMATIS");
}

// ================= SETUP =================
void setup() {
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Relay OFF saat boot

  dht.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(2000L, bacaDHT_dan_kontrol);
}

// ================= LOOP ==================
void loop() {
  Blynk.run();
  timer.run();
}
