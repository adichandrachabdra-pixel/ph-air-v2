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

Potensiometer dipetakan linear: putar kiri = pH 0 (asam), tengah = pH 7 (netral), kanan = pH 14 (basah)