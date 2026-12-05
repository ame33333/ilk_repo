import numpy as np
import matplotlib.pyplot as plt

# NASA Glenn Earth Atmosphere Model (Troposphere: h < 11000 m)
# Birimler: h -> metre (m), T -> Santigrat (C), p -> kiloPascal (kPa)

def irtifadan_basinca(h):
    """Metre cinsinden irtifayi kPa cinsinden basinca cevirir (NASA Glenn)."""
    T = 15.04 - 0.00649 * h
    p = 101.29 * (((T + 273.1) / 288.08) ** 5.256)
    return p

def basinctan_irtifaya(p):
    """kPa cinsinden basinci metre cinsinden irtifaya cevirir (NASA Glenn)."""
    T = 288.08 * ((p / 101.29) ** (1.0 / 5.256)) - 273.1
    h = (15.04 - T) / 0.00649
    return h

# 1. 0 m ile 4000 m arasi gercek ucus profili olustur (500 veri noktasi)
gercek_irtifa = np.linspace(0, 4000, 500)

# 2. Gurultusuz teorik basinc ve MS5611 sensor gurultusu (std = 0.0015 kPa = 1.5 Pa)
np.random.seed(42)
teorik_basinc = irtifadan_basinca(gercek_irtifa)
gurultu = np.random.normal(0, 0.0015, size=len(gercek_irtifa))  # +/- 1.5 Pa (MS5611)
olculen_basinc = teorik_basinc + gurultu

# 3. Hesaplamalar ve Hata Analizi
hesaplanan_irtifa = basinctan_irtifaya(olculen_basinc)
gurultusuz_hesaplanan = basinctan_irtifaya(teorik_basinc)

mutlak_hata = np.abs(gercek_irtifa - hesaplanan_irtifa)
formul_hatasi = np.abs(gercek_irtifa - gurultusuz_hesaplanan)

print(f"Gurultusuz Maksimum Formul Donusum Hatasi: {np.max(formul_hatasi):.6f} m (Kriter: < 1.0 m)")
print(f"Sensor Gurultulu Ortalama Hata (MAE): {np.mean(mutlak_hata):.3f} m")
print(f"Sensor Gurultulu Maksimum Hata: {np.max(mutlak_hata):.3f} m")

# 4. Hata Analizi Grafigi Cizdir ve Kaydet
fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(9, 7))

# Ust Grafik: Gercek vs Hesaplanan Irtifa
ax1.plot(gercek_irtifa, hesaplanan_irtifa, label="Barometre Hesabi (MS5611 Gurultulu)", color="#2563EB", alpha=0.8)
ax1.plot(gercek_irtifa, gercek_irtifa, "--", label="Gercek Irtifa (Referans)", color="#DC2626", linewidth=1.5)
ax1.set_title("NASA Glenn Atmosfer Modeli: Basinc - Irtifa Donusumu (0 - 4000 m)")
ax1.set_xlabel("Gercek Irtifa (m)")
ax1.set_ylabel("Hesaplanan Irtifa (m)")
ax1.grid(True, linestyle="--", alpha=0.5)
ax1.legend()

# Alt Grafik: Kabul Kriteri (< 1.0 m) Karsilastirmali Hata Analizi
ax2.plot(gercek_irtifa, mutlak_hata, color="#D97706", linewidth=1.2, label="Sensor Gurultulu Mutlak Hata")
ax2.plot(gercek_irtifa, formul_hatasi, color="#16A34A", linewidth=1.8, label=f"Gurultusuz Formul Hatasi (Maks: {np.max(formul_hatasi):.6f} m)")
ax2.axhline(1.0, color="#DC2626", linestyle="-.", linewidth=1.3, label="Kabul Kriteri Siniri (1.00 m)")
ax2.axhline(np.mean(mutlak_hata), color="#1E293B", linestyle="--", label=f"Ortalama Hata: {np.mean(mutlak_hata):.2f} m")
ax2.set_ylim(0, 1.15)
ax2.set_title("Irtifaya Gore Donusum ve Barometrik Olcum Hatasi (< 1 m Kriter Kontrolu)")
ax2.set_xlabel("Gercek Irtifa (m)")
ax2.set_ylabel("Mutlak Hata (m)")
ax2.grid(True, linestyle="--", alpha=0.5)
ax2.legend(loc="upper right")

plt.tight_layout()
plt.savefig("H1_hata_analizi.png", dpi=300)
print("Yeni grafik 'H1_hata_analizi.png' olarak kaydedildi!")
plt.show()