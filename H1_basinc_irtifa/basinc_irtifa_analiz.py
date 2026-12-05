import numpy as np
import matplotlib.pyplot as plt

# Standart Atmosfer Sabitleri (Troposfer: 0 - 11.000 m)
P0 = 101325.0  # Deniz seviyesi referans basinci (Pa)

def irtifadan_basinca(h, p0=P0):
    """Metre cinsinden irtifayi Pascal cinsinden basinca cevirir."""
    return p0 * ((1.0 - (h / 44330.77)) ** 5.25588)

def basinctan_irtifaya(p, p0=P0):
    """Pascal cinsinden basinci metre cinsinden irtifaya cevirir."""
    return 44330.77 * (1.0 - ((p / p0) ** 0.190263))

# 1. 0 m ile 4000 m arasi gercek ucus profili olustur (500 veri noktasi)
gercek_irtifa = np.linspace(0, 4000, 500)

# 2. Gurultusuz teorik basinc ve uzerine eklenen sensor gurultusu (std = 15 Pa)
np.random.seed(42)  # Her calistirmada ayni grafigi almak icin
teorik_basinc = irtifadan_basinca(gercek_irtifa)
gurultu = np.random.normal(0, 15.0, size=len(gercek_irtifa))  # +/- 15 Pa gurultu
olculen_basinc = teorik_basinc + gurultu

# 3. Gurultulu basinctan geri irtifa hesapla ve hatayi bul
hesaplanan_irtifa = basinctan_irtifaya(olculen_basinc)
gurultusuz_hesaplanan = basinctan_irtifaya(teorik_basinc)

mutlak_hata = np.abs(gercek_irtifa - hesaplanan_irtifa)
formul_hatasi = np.max(np.abs(gercek_irtifa - gurultusuz_hesaplanan))

print(f"Gurultusuz Maksimum Formul Donusum Hatasi: {formul_hatasi:.6f} m (Hedef: < 1.0 m)")
print(f"Gurultulu Ortalama Hata (MAE): {np.mean(mutlak_hata):.2f} m")
print(f"Gurultulu Maksimum Hata: {np.max(mutlak_hata):.2f} m")

# 4. Hata Analizi Grafigi Cizdir ve Kaydet
fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(9, 7))

# Ust Grafik: Gercek vs Gurultulu Hesaplanan Irtifa
ax1.plot(gercek_irtifa, hesaplanan_irtifa, label="Gurultulu Barometre Hesabi", color="#2563EB", alpha=0.7)
ax1.plot(gercek_irtifa, gercek_irtifa, "--", label="Gercek Irtifa (Referans)", color="#DC2626", linewidth=1.5)
ax1.set_title("Standart Atmosfer Basinc - Irtifa Donusumu ve Sensor Gurultusu Etkisi")
ax1.set_xlabel("Gercek Irtifa (m)")
ax1.set_ylabel("Hesaplanan Irtifa (m)")
ax1.grid(True, linestyle="--", alpha=0.5)
ax1.legend()

# Alt Grafik: Irtifaya Bagli Mutlak Hata (m)
ax2.plot(gercek_irtifa, mutlak_hata, color="#D97706", linewidth=1.2)
ax2.axhline(np.mean(mutlak_hata), color="#1E293B", linestyle="--", label=f"Ortalama Hata: {np.mean(mutlak_hata):.2f} m")
ax2.set_title("Irtifaya Gore Barometrik Olcum Hatasi (|Gercek - Hesaplanan|)")
ax2.set_xlabel("Gercek Irtifa (m)")
ax2.set_ylabel("Mutlak Hata (m)")
ax2.grid(True, linestyle="--", alpha=0.5)
ax2.legend()

plt.tight_layout()
plt.savefig("H1_hata_analizi.png", dpi=300)
print("Grafik 'H1_hata_analizi.png' olarak kaydedildi!")
plt.show()