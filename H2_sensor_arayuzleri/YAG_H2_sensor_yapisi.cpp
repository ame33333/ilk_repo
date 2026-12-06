#include <iostream>
#include <iomanip>
#include <cmath>

// 1. Tek bir sensör paketini temsil eden modüler veri yapıları (Structs)
struct BarometreVerisi {
    double basinc_kpa;     // MS5611'den okunan basınç (kPa)
    double sicaklik_c;     // MS5611 dahili sıcaklığı (°C)
    double irtifa_agl_m;   // Rampaya göre hesaplanan irtifa (m)
    bool saglikli;         // Sensör I2C yanıtı başarılı mı?
};

struct ImuVerisi {
    double ivme_x, ivme_y, ivme_z;   // m/s^2 cinsinden 3 eksen ivme
    double jiro_x, jiro_y, jiro_z;   // deg/s cinsinden açısal hız
    bool saglikli;
};

struct GpsVerisi {
    double enlem;          // Latitude (derece)
    double boylam;         // Longitude (derece)
    double gps_irtifa_m;   // Deniz seviyesinden yükseklik (MSL)
    int uydu_sayisi;       // Bağlı uydu adedi (Fix kalitesi için)
    bool fix_var;          // Geçerli konum kilidi var mı?
};

// 2. Tüm Uçuş Bilgisayarı (UKB) verisini birleştiren ana Telemetri Paketi
struct UcusTelemetriPaketi {
    unsigned long zaman_ms; // Kart açılışından itibaren geçen süre (millis)
    BarometreVerisi baro;
    ImuVerisi imu;
    GpsVerisi gps;
};

// 3. Modüler Sensör Okuma ve Doğrulama Fonksiyonları (Simülasyon Arayüzü)
BarometreVerisi barometre_oku_sim(double ham_basinc_pa, double referans_p0_kpa) {
    BarometreVerisi veri;
    if (ham_basinc_pa <= 0.0) {
        veri.saglikli = false;
        return veri;
    }
    veri.basinc_kpa = ham_basinc_pa / 1000.0;
    veri.sicaklik_c = 14.2;
    // NASA Glenn Troposfer dönüşümü ile rampa üstü irtifa (AGL)
    double h_mutlak = (15.04 - (288.08 * pow(veri.basinc_kpa / 101.29, 1.0 / 5.256) - 273.1)) / 0.00649;
    double h_rampa  = (15.04 - (288.08 * pow(referans_p0_kpa / 101.29, 1.0 / 5.256) - 273.1)) / 0.00649;
    veri.irtifa_agl_m = h_mutlak - h_rampa;
    veri.saglikli = true;
    return veri;
}

void telemetri_yazdir(const UcusTelemetriPaketi& paket) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "=== UKB TELEMETRI PAKETI [t = " << paket.zaman_ms << " ms] ===" << std::endl;
    std::cout << "[BARO] Durum: " << (paket.baro.saglikli ? "OK" : "HATA")
              << " | Basinc: " << paket.baro.basinc_kpa << " kPa"
              << " | Irtifa (AGL): " << paket.baro.irtifa_agl_m << " m" << std::endl;
    std::cout << "[IMU ] Durum: " << (paket.imu.saglikli ? "OK" : "HATA")
              << " | Ivme (X,Y,Z): (" << paket.imu.ivme_x << ", "
              << paket.imu.ivme_y << ", " << paket.imu.ivme_z << ") m/s^2" << std::endl;
    std::cout << "[GPS ] Fix: " << (paket.gps.fix_var ? "AKTIF" : "YOK")
              << " | Uydu: " << paket.gps.uydu_sayisi
              << " | Konum: " << std::setprecision(5) << paket.gps.enlem << ", " << paket.gps.boylam << std::endl;
}

int main() {
    UcusTelemetriPaketi anlik_paket;
    anlik_paket.zaman_ms = 12450;

    // Rampa basıncı 101.29 kPa iken roket yükseldiğinde okunan örnek 89.87 kPa (89870 Pa)
    anlik_paket.baro = barometre_oku_sim(89870.0, 101.29);
    anlik_paket.imu  = {0.15, -0.08, 34.50, 1.2, -0.5, 0.1, true};
    anlik_paket.gps  = {41.00824, 28.97836, 1012.5, 9, true};

    telemetri_yazdir(anlik_paket);
    return 0;
}