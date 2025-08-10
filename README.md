SmartPond - IoT Pond Monitoring & Control (ESP32 + Blynk)
========================================================

![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32-orange) ![License](https://img.shields.io/badge/License-MIT-green)

Sistem pemantauan & otomasi kolam budidaya ikan / aquaponik berbasis ESP32 dengan integrasi Blynk untuk monitoring real-time dan kontrol manual/otomatis.

Fitur Utama
-----------
- Monitoring: Suhu air (DS18B20), Turbidity (sensor analog), Level air (Ultrasonic HC-SR04/NewPing)
- Kontrol Otomatis & Manual: Pompa kuras (submersible) & katup isi (solenoid)
- UI Lokal: OLED SSD1306 (grafik bar, mode, level)
- Alarm: LED indikator & buzzer peringatan (kekeruhan tinggi / suhu tinggi)
- Cloud: Integrasi Blynk (virtual pin V0..V5)
- Modular: Kode terstruktur per modul (sensor, tampilan, kontrol, Blynk)

Arsitektur & Folder
-------------------
| File / Folder | Fungsi |
| ------------- | ------ |
| src/main.cpp | Orkestrasi inti (setup + loop) |
| src/sensors.cpp / include/sensors.h | Pembacaan DS18B20, turbidity, ultrasonic |
| src/display.cpp / include/display.h | Render OLED & layar status |
| src/control.cpp / include/control.h | Logika relay / LED / buzzer |
| src/blynk_handlers.cpp / include/blynk_handlers.h | Handler & update Blynk |
| include/config.h | Konstanta pin & threshold |
| include/state.h | Deklarasi variabel runtime |
| include/secrets_example.h | Template kredensial (rename ke secrets.h) |

Hardware (Referensi Pin - dapat diubah di config.h)
--------------------------------------------------
| Komponen | Pin ESP32 (default) |
| -------- | ------------------- |
| Turbidity Analog | 34 |
| DS18B20 Data | 4 |
| Ultrasonic TRIG | 17 |
| Ultrasonic ECHO | 16 |
| Relay Pompa | 25 |
| Relay Solenoid | 27 |
| LED Hijau | 18 |
| LED Merah | 19 |
| Buzzer | 23 |
| OLED SDA/SCL | 21 / 22 (default Wire) |

Instalasi Cepat
---------------
1. Clone repo ini.
2. Buka di VS Code (PlatformIO extension).
3. Salin: `include/secrets_example.h` menjadi `include/secrets.h` lalu isi:
   ```c
   #define BLYNK_TEMPLATE_ID   "XXXX"
   #define BLYNK_TEMPLATE_NAME "SmartPond"
   #define BLYNK_AUTH_TOKEN    "TOKEN_BLYNK"
   #define WIFI_SSID           "SSID"
   #define WIFI_PASS           "PASSWORD"
   ```
4. Pastikan dependencies ter-install otomatis (lihat platformio.ini).
5. Upload ke board (PlatformIO: Upload).
6. Bukalah Serial Monitor @115200 untuk debug.

Virtual Pin Mapping (Blynk)
---------------------------
| VPin | Data / Kontrol |
| ---- | -------------- |
| V0 | Suhu (°C) |
| V1 | Turbidity (%) |
| V2 | Level air (cm) |
| V3 | Pompa (On/Off - manual) |
| V4 | Solenoid (On/Off - manual) |
| V5 | Mode (0=Auto, 1=Manual) |

Threshold & Tuning
------------------
Atur di `config.h`:
- LEVEL_MAX_FULL, LEVEL_MIN_EMPTY, LEVEL_NORMAL_LOW/HIGH
- TURBIDITY_DIRTY_THRESHOLD
- TEMP_HIGH_THRESHOLD

Mode Manual
-----------
Aktifkan V5 (Manual=1). Kemudian kendalikan relay via V3 (pompa) & V4 (solenoid). Dalam mode Auto, sistem mengatur berdasarkan level & kekeruhan.

Keamanan Kredensial
-------------------
File `include/secrets.h` di-ignore oleh git (lihat .gitignore). Jangan commit token Blynk Anda.

Troubleshooting
---------------
| Masalah | Solusi |
| ------- | ------ |
| OLED blank | Cek alamat I2C (ubah di display_init jika perlu 0x3C/0x3D) |
| Level selalu -1 | Pastikan wiring ultrasonic & ground bersama |
| Turbidity 0/100 ekstrim | Lakukan averaging / kalibrasi tegangan referensi |
| Blynk tidak connect | Cek token, SSID, firewall router |

Roadmap (Ide Pengembangan)
--------------------------
- Logging historis (SPIFFS / SD / cloud)
- Sensor pH & DO
- OTA update firmware
- Web dashboard lokal (ESPAsyncWebServer)
- Pengaturan threshold via Blynk

Kontribusi
----------
PR & issue dipersilakan. Gunakan gaya kode konsisten & modul baru dipisah rapi.

Lisensi
-------
Proyek ini dirilis di bawah lisensi MIT (lihat file LICENSE).

Disclaimer
----------
Gunakan pada instalasi listrik yang aman. Relay harus diisolasi dengan benar. Penulis tidak bertanggung jawab atas kerusakan instalasi.

