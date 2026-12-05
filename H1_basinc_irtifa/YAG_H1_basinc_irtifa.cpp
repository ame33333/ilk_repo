#include <iostream>
#include <cmath>
#include <iomanip>

/**
 * NASA Glenn Earth Atmosphere Model (Troposfer: h < 11.000 m)
 * Metre cinsinden irtifayi kiloPascal (kPa) cinsinden basinca cevirir.
 */
double irtifadan_basinca(double irtifa_m) {
    double sicaklik_c = 15.04 - 0.00649 * irtifa_m;
    double basinc_kpa = 101.29 * std::pow((sicaklik_c + 273.1) / 288.08, 5.256);
    return basinc_kpa;
}

/**
 * NASA Glenn Earth Atmosphere Model (Troposfer: h < 11.000 m)
 * kiloPascal (kPa) cinsinden basinci metre cinsinden irtifaya cevirir.
 */
double basinctan_irtifaya(double basinc_kpa) {
    double sicaklik_c = 288.08 * std::pow(basinc_kpa / 101.29, 1.0 / 5.256) - 273.1;
    double irtifa_m = (15.04 - sicaklik_c) / 0.00649;
    return irtifa_m;
}

/**
 * Birim Testi (Unit Test):
 * 0 m - 4000 m araliginda donusum hatasinin < 1.0 m oldugunu dogrular.
 */
bool birim_testi_calistir() {
    double test_irtifalari[] = {0.0, 500.0, 1500.0, 3048.0, 4000.0};
    int test_sayisi = 5;
    bool tumu_gecti = true;

    std::cout << "=== H1 BASINC <-> IRTIFA BIRIM TESTI ===\n";
    std::cout << std::fixed << std::setprecision(4);

    for (int i = 0; i < test_sayisi; i++) {
        double gercek_h = test_irtifalari[i];
        double hesaplanan_p = irtifadan_basinca(gercek_h);
        double donusen_h = basinctan_irtifaya(hesaplanan_p);
        double hata_m = std::abs(gercek_h - donusen_h);

        bool gecti = (hata_m < 1.0); // Kabul kriteri: hata < 1 m
        if (!gecti) {
            tumu_gecti = false;
        }

        std::cout << "Test " << (i + 1)
                  << " | Gercek: " << std::setw(8) << gercek_h << " m"
                  << " | Basinc: " << std::setw(8) << hesaplanan_p << " kPa"
                  << " | Donusen: " << std::setw(8) << donusen_h << " m"
                  << " | Hata: " << hata_m << " m"
                  << " -> [" << (gecti ? "PASS" : "FAIL") << "]\n";
    }

    return tumu_gecti;
}

int main() {
    bool sonuc = birim_testi_calistir();

    std::cout << "\nGenel Test Sonucu: "
              << (sonuc ? "BASARILI (Tum testler < 1 m kriterini sagladi)" : "BASARISIZ")
              << std::endl;

    return sonuc ? 0 : 1;
}