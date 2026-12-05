#include <iostream>
#include <cmath>

// 1. Metre -> Feet donusumu (IREC 10.000 ft hedefi kontrolu icin)
double metre_to_feet(double metre) {
    return metre * 3.28084;
}

// 2. Pascal -> kiloPascal donusumu
double pa_to_kpa(double pa) {
    return pa / 1000.0;
}

// 3. Basinc dizisinin ortalamasini bulma (Rampa referans basinci P0 kalibrasyonu)
double ortalama_hesapla(const double dizi[], int boyut) {
    double toplam = 0.0;
    for (int i = 0; i < boyut; i++) toplam += dizi[i];
    return toplam / boyut;
}

// 4. Ucus verisi icinden maksimum irtifayi (Apogee) bulma
double apogee_bul(const double irtifalar[], int boyut) {
    double maks = irtifalar[0];
    for (int i = 1; i < boyut; i++) {
        if (irtifalar[i] > maks) maks = irtifalar[i];
    }
    return maks;
}

// 5. Iki ardisik olcumden dikey hiz (m/s) hesaplama
double dikey_hiz_hesapla(double onceki_h, double simdiki_h, double dt_saniye) {
    return (simdiki_h - onceki_h) / dt_saniye;
}

// 6. 3 eksenli ivmeolcer verisinden toplam ivme buyuklugu (g veya m/s^2)
double toplam_ivme(double ax, double ay, double az) {
    return std::sqrt(ax * ax + ay * ay + az * az);
}

// 7. Apogee tespiti (Dikey hiz <= 0 ve irtifa > 100 m guvenlik esigi)
bool apogee_oldu_mu(double dikey_hiz, double irtifa_m) {
    return (dikey_hiz <= 0.0 && irtifa_m > 100.0);
}

// 8. Ana parasut (Main) acilma kosulu (Dusus asamasinda ve irtifa <= 457 m)
bool main_parasut_acilsin_mi(bool dusus_asamasinda, double irtifa_m) {
    return (dusus_asamasinda && irtifa_m <= 457.0);
}

// 9. Pil gerilimi bolucu hesabi (ADC okumasindan gercek LiPo gerilimine)
double pil_gerilimi_hesapla(int adc_degeri, double v_ref, double bolucu_katsayisi) {
    return (adc_degeri / 4095.0) * v_ref * bolucu_katsayisi;
}

// 10. Basit ustel hareketli ortalama (EMA) alcak geciren filtre
double ema_filtre(double onceki_filtreli, double yeni_olcum, double alfa) {
    return alfa * yeni_olcum + (1.0 - alfa) * onceki_filtreli;
}

int main() {
    double rampa_basinc_ornekleri[] = {101.30, 101.28, 101.31, 101.29, 101.27};
    double ucus_irtifalari[] = {0.0, 450.5, 1820.0, 3052.4, 2980.1};

    std::cout << "1. 3048 m = " << metre_to_feet(3048.0) << " ft\n";
    std::cout << "2. 101325 Pa = " << pa_to_kpa(101325.0) << " kPa\n";
    std::cout << "3. Rampa Ortalama P0 = " << ortalama_hesapla(rampa_basinc_ornekleri, 5) << " kPa\n";
    std::cout << "4. Tespit Edilen Apogee = " << apogee_bul(ucus_irtifalari, 5) << " m\n";
    std::cout << "5. Dikey Hiz = " << dikey_hiz_hesapla(120.0, 135.0, 0.1) << " m/s\n";
    std::cout << "6. Toplam Ivme = " << toplam_ivme(0.5, -0.2, 49.05) << " m/s^2\n";
    std::cout << "7. Apogee Durumu = " << (apogee_oldu_mu(-1.2, 3050.0) ? "EVET" : "HAYIR") << "\n";
    std::cout << "8. Main Parasut = " << (main_parasut_acilsin_mi(true, 440.0) ? "AC" : "BEKLE") << "\n";
    std::cout << "9. Pil Gerilimi = " << pil_gerilimi_hesapla(3100, 3.3, 3.0) << " V\n";
    std::cout << "10. Filtreli Deger = " << ema_filtre(100.0, 104.0, 0.2) << " m\n";

    return 0;
}