#include <Arduino.h>

#include <Arduino.h>
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin(); // Teensy 4.1 varsayilan I2C0 hattini baslatir (Pin 18: SDA, Pin 19: SCL)
  
  while (!Serial && millis() < 3000) {
    // Seri monitor acilana kadar en fazla 3 saniye bekle
  }

  Serial.println("=== TEENSY 4.1 I2C BUS SCANNER BASLATILDI ===");
}

void loop() {
  byte hata, adres;
  int bulunan_cihaz = 0;

  Serial.println("I2C hatti taraniyor (0x01 - 0x7F)...");

  for (adres = 1; adres < 127; adres++) {
    // Belirtilen adrese bos bir I2C iletimi baslat ve ACK (onay) yaniti bekle
    Wire.beginTransmission(adres);
    hata = Wire.endTransmission();

    if (hata == 0) {
      Serial.print("[BULUNDU] I2C cihaz adresi: 0x");
      if (adres < 16) Serial.print("0");
      Serial.print(adres, HEX);

      // Bilinen roket sensor adreslerini otomatik tani
      if (adres == 0x76 || adres == 0x77) Serial.print(" -> (Muhtemel MS5611 / BMP Barometre)");
      else if (adres == 0x28 || adres == 0x29) Serial.print(" -> (Muhtemel BNO055 IMU)");
      else if (adres == 0x68 || adres == 0x69) Serial.print(" -> (Muhtemel MPU6050 / ICM IMU)");

      Serial.println();
      bulunan_cihaz++;
    } else if (hata == 4) {
      Serial.print("[HATA] Adreste bilinmeyen I2C hatasi: 0x");
      if (adres < 16) Serial.print("0");
      Serial.println(adres, HEX);
    }
  }

  if (bulunan_cihaz == 0) {
    Serial.println("Hicbir I2C cihazi bulunamadi (SDA/SCL baglantilarini ve pull-up direnclerini kontrol edin).");
  } else {
    Serial.print("Tarama tamamlandi. Toplam cihaz sayisi: ");
    Serial.println(bulunan_cihaz);
  }

  Serial.println("----------------------------------------------");
  delay(5000); // 5 saniyede bir yeniden tara
}