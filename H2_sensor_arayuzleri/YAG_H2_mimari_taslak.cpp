#include <iostream>
#include <string>

// 1. Roket Ucus Durum Makinesi (Flight State Machine)
enum UcusDurumu {
    PAD_IDLE,         // 0: Rampada bekleme ve kalibrasyon
    POWERED_ASCENT,   // 1: Motorlu yukselis
    COASTING,         // 2: Motor yanma sonu (Burnout) sonrasi suzulme
    APOGEE_DROGUE,    // 3: Tepe noktasi tespiti ve suruklenme parasutu
    MAIN_DESCENT,     // 4: Ana parasut acilisi ve alcalma
    LANDED            // 5: Yere inis ve kurtarma modu
};

std::string durum_adi_getir(UcusDurumu durum) {
    switch (durum) {
        case PAD_IDLE:       return "PAD_IDLE (Rampada Bekleme)";
        case POWERED_ASCENT: return "POWERED_ASCENT (Motorlu Yukselis)";
        case COASTING:       return "COASTING (Suzulme)";
        case APOGEE_DROGUE:  return "APOGEE_DROGUE (Suruklenme Parasutu)";
        case MAIN_DESCENT:   return "MAIN_DESCENT (Ana Parasut Inisi)";
        case LANDED:         return "LANDED (Yere Inis)";
        default:             return "BILINMEYEN";
    }
}

// 2. Durum Gecis Mantigi (State Transition Logic)
UcusDurumu durum_guncelle(UcusDurumu mevcut_durum, double irtifa_m, double dikey_hiz_ms, double ivme_g) {
    switch (mevcut_durum) {
        case PAD_IDLE:
            if (ivme_g > 3.0) return POWERED_ASCENT;
            break;

        case POWERED_ASCENT:
            if (ivme_g < 0.5 && irtifa_m > 100.0) return COASTING;
            break;

        case COASTING:
            if (dikey_hiz_ms <= 0.0 && irtifa_m > 100.0) return APOGEE_DROGUE;
            break;

        case APOGEE_DROGUE:
            if (irtifa_m <= 457.0) return MAIN_DESCENT; // 1500 ft = ~457 m
            break;

        case MAIN_DESCENT:
            if (irtifa_m < 5.0 && dikey_hiz_ms > -0.5 && dikey_hiz_ms < 0.5) return LANDED;
            break;

        case LANDED:
            // Son durum, degisiklik yok
            break;
    }
    return mevcut_durum;
}

int main() {
    UcusDurumu aktif_durum = PAD_IDLE;

    // Non-blocking (millis mantigi) zamanlayici degiskenleri
    unsigned long son_hizli_dongu_ms = 0;   // 100 Hz (10 ms) -> Sensor + Durum Makinesi
    unsigned long son_yavas_dongu_ms = 0;   // 5 Hz (200 ms)  -> GPS + LoRa Telemetri

    const unsigned long HIZLI_PERIYOT_MS = 10;
    const unsigned long YAVAS_PERIYOT_MS = 200;

    // Ornek ucus senaryosu adimlari (zaman_ms, irtifa_m, dikey_hiz_ms, ivme_g)
    struct UcusAdimi {
        unsigned long t_ms;
        double h, vz, g;
    };

    UcusAdimi senaryo[] = {
        {0,    0.0,    0.0,   1.0},  // Rampada
        {10,   2.0,   15.0,   4.8},  // Kalkis -> POWERED_ASCENT
        {200,  420.0, 180.0,  0.2},  // Motor bitti -> COASTING
        {400,  3050.0, -1.5, -0.1},  // Apogee -> APOGEE_DROGUE
        {600,  440.0, -18.0, -1.0},  // 457m alti -> MAIN_DESCENT
        {800,  1.2,    0.0,   1.0}   // Yere indi -> LANDED
    };

    std::cout << "=== UKB YAZILIM MIMARISI & DURUM MAKINESI SIMULASYONU ===" << std::endl;

    for (const auto& adim : senaryo) {
        unsigned long simdi_ms = adim.t_ms;

        // 100 Hz Gorevi: Sensor okuma ve durum makinesi kontrolu
        if (simdi_ms - son_hizli_dongu_ms >= HIZLI_PERIYOT_MS || simdi_ms == 0) {
            son_hizli_dongu_ms = simdi_ms;
            UcusDurumu yeni_durum = durum_guncelle(aktif_durum, adim.h, adim.vz, adim.g);

            if (yeni_durum != aktif_durum) {
                std::cout << "[t=" << simdi_ms << " ms] DURUM DEGISTI: "
                          << durum_adi_getir(aktif_durum) << " -> "
                          << durum_adi_getir(yeni_durum) << std::endl;
                aktif_durum = yeni_durum;
            }
        }

        // 5 Hz Gorevi: LoRa Telemetri paketi gonderimi
        if (simdi_ms - son_yavas_dongu_ms >= YAVAS_PERIYOT_MS || simdi_ms == 0) {
            son_yavas_dongu_ms = simdi_ms;
            std::cout << "[t=" << simdi_ms << " ms] [5 Hz LORA TELEMETRI] Durum: "
                      << durum_adi_getir(aktif_durum)
                      << " | Irtifa: " << adim.h << " m"
                      << " | Vz: " << adim.vz << " m/s" << std::endl;
        }
    }

    return 0;
}