# Hafta 2 — Sensör Arayüzleri ve UKB Yazılım Mimarisi (PDR)

Bu klasör, **Teensy 4.1** tabanlı Uçuş Bilgisayarı (UKB) için sensör haberleşme arayüzlerini, modüler veri yapılarını ve PDR aşaması yazılım mimarisini içerir.

## 1. Donanım & Haberleşme Protokolleri
| Bileşen | Protokol | Teensy 4.1 Pinleri / Adres | Görevi |
| :--- | :--- | :--- | :--- |
| **MS5611 Barometre** | I²C (`Wire`) | SDA: 18, SCL: 19 (`0x77` / `0x76`) | Basınç ve rampa üstü irtifa (AGL) ölçümü |
| **IMU (BNO055 / BMI088)** | I²C / SPI | SDA: 18, SCL: 19 (`0x28`) / SPI0 | 3 eksen ivme ve açısal hız ölçümü |
| **GPS Modülü** | UART (`Serial1`) | RX1: 0, TX1: 1 (`9600 bps`) | NMEA konum ve uydu verisi |
| **LoRa Telemetri** | UART (`Serial2`) | RX2: 7, TX2: 8 (`115200 bps`) | Yer istasyonuna canlı telemetri aktarımı |
| **SD Kart (Kara Kutu)** | SDIO (Dahili) | Teensy 4.1 dahili yuva | Yüksek hızlı uçuş verisi kaydı |

## 2. Görev Zamanlama ve Döngü Frekansları (Non-Blocking)
Sistemde işlemciyi kilitleyen `delay()` fonksiyonu kullanılmaz; tüm görevler `millis()` zamanlayıcıları ile paralel yönetilir:
* **100 Hz (`10 ms`):** Barometre/IMU okuma, filtreleme ve Uçuş Durum Makinesi kontrolü.
* **50–100 Hz (`10–20 ms`):** Dahili SD karta telemetri paketi loglama.
* **5–10 Hz (`100–200 ms`):** GPS NMEA ayrıştırma ve LoRa yer istasyonu paket gönderimi.

## 3. Uçuş Durum Makinesi (Flight State Machine)
1. **`PAD_IDLE`:** Rampada bekleme, $P_0$ kalibrasyonu. *(Geçiş: Bileşke ivme $> 3g$)*
2. **`POWERED_ASCENT`:** Motorlu yükseliş, kurtarma ateşlemeleri kilitli. *(Geçiş: Motor yanma sonu / Burnout)*
3. **`COASTING`:** Ataletle tepe noktasına süzülme. *(Geçiş: Dikey hız $v_z \le 0$ ve $h > 100\text{ m}$)*
4. **`APOGEE_DROGUE`:** Tepe noktası tespiti ve sürüklenme (Drogue) paraşütü tetiklemesi. *(Geçiş: $h \le 457\text{ m}$ / $1500\text{ ft}$)*
5. **`MAIN_DESCENT`:** Ana (Main) paraşüt açılışı ve kontrollü iniş. *(Geçiş: $h < 5\text{ m}$ ve $|v_z| < 0.5\text{ m/s}$)*
6. **`LANDED`:** SD kart dosyasının güvenli kapatılması ve kurtarma konum yayını.

## 4. Klasör İçeriği
* `src/main.cpp`: Teensy 4.1 üzerinde bağlı I²C sensör adreslerini tarayan donanım testi (`I2C Bus Scanner`).
* `YAG_H2_sensor_yapisi.cpp`: Barometre, IMU ve GPS verilerini birleştiren modüler `struct` yapısı.
* `YAG_H2_mimari_taslak.cpp`: 6 aşamalı Uçuş Durum Makinesi ve 100 Hz / 5 Hz zamanlayıcı simülasyonu.