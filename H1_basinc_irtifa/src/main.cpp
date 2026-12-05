#include <Arduino.h>
#include <cmath>

/**
 * NASA Glenn Earth Atmosphere Model (Troposfer: h < 11.000 m)
 * Metre cinsinden irtifayi kiloPascal (kPa) cinsinden basinca cevirir.
 */
double irtifadan_basinca(double irtifa_m) {
  double sicaklik_c = 15.04 - 0.00649 * irtifa_m;
  return 101.29 * pow((sicaklik_c + 273.1) / 288.08, 5.256);
}

/**
 * NASA Glenn Earth Atmosphere Model (Troposfer: h < 11.000 m)
 * kiloPascal (kPa) cinsinden basinci metre cinsinden irtifaya cevirir.
 */
double basinctan_irtifaya(double basinc_kpa) {
  double sicaklik_c = 288.08 * pow(basinc_kpa / 101.29, 1.0 / 5.256) - 273.1;
  return (15.04 - sicaklik_c) / 0.00649;
}

/**
 * Birim Testi (Unit Test):
 * 0 m - 4000 m araliginda donusum hatasinin < 1.0 m oldugunu dogrular.
 */
bool birim_testi_calistir() {
  double test_irtifalari[] = {0.0, 500.0, 1500.0, 3048.0, 4000.0};
  int test_sayisi = 5;
  bool tumu_gecti = true;

  Serial.println("=== H1 BASINC <-> IRTIFA BIRIM TESTI ===");

  for (int i = 0; i < test_sayisi; i++) {
    double gercek_h = test_irtifalari[i];
    double hesaplanan_p = irtifadan_basinca(gercek_h);
    double donusen_h = basinctan_irtifaya(hesaplanan_p);
    double hata_m = fabs(gercek_h - donusen_h);

    bool gecti = (hata_m < 1.0);  // Kabul kriteri: hata < 1 m
    if (!gecti) {
      tumu_gecti = false;
    }

    Serial.print("Test ");
    Serial.print(i + 1);
    Serial.print(" | Gercek: ");
    Serial.print(gercek_h, 2);
    Serial.print(" m | Basinc: ");
    Serial.print(hesaplanan_p, 4);
    Serial.print(" kPa | Donusen: ");
    Serial.print(donusen_h, 2);
    Serial.print(" m | Hata: ");
    Serial.print(hata_m, 6);
    Serial.println(gecti ? " m -> [PASS]" : " m -> [FAIL]");
  }

  return tumu_gecti;
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  bool sonuc = birim_testi_calistir();
  Serial.println(sonuc ? "\nGenel Test Sonucu: BASARILI (Tum testler < 1 m kriterini sagladi)"
                       : "\nGenel Test Sonucu: BASARISIZ");
}

void loop() {
  // Birim testleri acilista bir kez calisir
}