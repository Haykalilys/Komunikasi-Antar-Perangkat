#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

// Pin konfigurasi
#define DHTPIN 27
#define DHTTYPE DHT11

#define LED_HIJAU 32
#define LED_MERAH 33

LiquidCrystal_I2C lcd(0x27, 16, 2);  // Alamat I2C LCD, bisa 0x27 atau 0x3F
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  Serial.println("Mulai Program...");
  
  dht.begin();
  lcd.init();
  lcd.backlight();

  pinMode(LED_HIJAU, OUTPUT);
  pinMode(LED_MERAH, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("Smart Room");
  delay(2000);
  lcd.clear();
}

void loop() {
  float suhu = dht.readTemperature();
  float kelembapan = dht.readHumidity();

  // Cek apakah sensor terbaca
  if (isnan(suhu) || isnan(kelembapan)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error ");
    Serial.println("Sensor Error!");
    delay(2000);
    return;
  }

  // Tampilkan di Serial Monitor
  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.print(" *C | Kelembapan: ");
  Serial.print(kelembapan);
  Serial.println(" %");

  // Tampilkan di LCD
  lcd.setCursor(0, 0);
  lcd.print("Suhu: ");
  lcd.print(suhu);
  lcd.print((char)223); // simbol derajat
  lcd.print("C ");

  lcd.setCursor(0, 1);
  lcd.print("Lembab: ");
  lcd.print(kelembapan);
  lcd.print("%  ");

  // Logika LED
  if (suhu > 30) {
    digitalWrite(LED_MERAH, HIGH);
    digitalWrite(LED_HIJAU, LOW);
  } else {
    digitalWrite(LED_MERAH, LOW);
    digitalWrite(LED_HIJAU, HIGH);
  }

  delay(2000);
}
