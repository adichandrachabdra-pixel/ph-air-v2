# pH Meter Air - Simulasi Wokwi + Adafruit IO (MQTT)

Simulasi alat ukur pH air berbasis ESP32 di Wokwi. Nilai pH dibaca dari potensiometer (pengganti sensor pH), ditampilkan di OLED + 3 LED indikator, lalu dikirim ke Adafruit IO lewat MQTT tiap 10 detik.

## Isi proyek

| File | Fungsi |
|------|--------|
| `sketch.ino` | Kode ESP32: baca ADC, hitung pH, tampilkan OLED/LED, publish MQTT |
| `diagram.json` | Rangkaian Wokwi: ESP32 DevKit V1, potensiometer, OLED SSD1306 I2C, 3 LED + resistor |
| `libraries.txt` | Library yang dipasang otomatis oleh Wokwi |

## Rangkaian

| Komponen | Pin ESP32 |
|----------|-----------|
| Potensiometer (simulasi sensor pH) | SIG -> D34, VCC -> 3V3, GND -> GND |
| OLED SSD1306 (0x3C) | SDA -> D21, SCL -> D22, VCC -> 3V3, GND -> GND |
| LED merah (pH < 6.5, asam) | D25 -> resistor 220 ohm -> LED |
| LED hijau (pH 6.5 - 8.5, netral) | D26 -> resistor 220 ohm -> LED |
| LED biru (pH > 8.5, basa) | D27 -> resistor 220 ohm -> LED |

Potensiometer dipetakan linear: putar kiri = pH 0 (asam), tengah = pH 7 (netral), kanan = pH 14 (basa).

## Persiapan Adafruit IO

1. Daftar/masuk di https://io.adafruit.com
2. Buka menu **Feeds** -> **New feed**, beri nama/key `ph-air`.
3. Catat **username** Adafruit IO kamu (pojok kanan atas dashboard).
4. Buka **My Key** (ikon kunci / menu *Adafruit IO Key*) dan salin **Active Key**.

## Cara menjalankan di Wokwi

1. Buka https://wokwi.com dan buat proyek baru **ESP32** (atau import folder ini jika memakai ekstensi Wokwi di VS Code).
2. Salin isi file ke proyek Wokwi:
   - `sketch.ino` -> tab `sketch.ino`
   - `diagram.json` -> tab `diagram.json`
   - `libraries.txt` -> tab `Library Manager` (atau tab `libraries.txt`)
3. Di `sketch.ino`, ganti dua placeholder:
   ```cpp
   #define AIO_USERNAME "GANTI_USERNAME_ANDA"
   #define AIO_KEY      "GANTI_AIO_KEY_ANDA"
   ```
4. Klik **Start Simulation** (segitiga hijau).
5. Geser potensiometer ke kiri/tengah/kanan dan lihat:
   - OLED menampilkan nilai pH + status ASAM/NETRAL/BASA
   - LED indikator menyala sesuai rentang pH
   - Serial Monitor (115200 baud) menampilkan `Kirim pH x.xx ke Adafruit IO: sukses`
   - Feed `ph-air` di Adafruit IO menerima data baru tiap 10 detik

## Catatan

- Jangan pernah membagikan/meng-commit `AIO_KEY` kamu.
- Interval kirim 10 detik (6 data/menit) aman di bawah limit akun gratis Adafruit IO (30 data/menit).
- Koneksi MQTT memakai port 1883 (non-TLS) agar stabil di simulator. Untuk perangkat nyata disarankan port 8883 + `WiFiClientSecure` + `setInsecure()`.
- Kalau ingin kalibrasi ulang, ubah `ADC_PH0` dan `ADC_PH14` di `sketch.ino` sesuai pembacaan ADC saat sensor berada di larutan pH 0 dan pH 14.
- Untuk sensor pH nyata (mis. modul PH-4502C): keluarannya 0-5V, jadi perlu pembagi tegangan sebelum masuk ADC ESP32 (maks 3.3V), lalu lakukan kalibrasi 2 titik (larutan buffer pH 4 dan pH 7).
