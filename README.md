# ESP32 Robot Controller - TB6612

Proyek pengontrol robot berbasis ESP32 menggunakan driver motor TB6612. Dilengkapi dengan antarmuka web (Web Dashboard) interaktif untuk mengendalikan pergerakan arah robot melalui koneksi Wi-Fi.

## Fitur
- Kendali dual DC motor menggunakan driver H-Bridge TB6612FNG.
- Antarmuka web (Web Server) modern dengan desain responsif.
- Menyimpan aset statis (HTML, CSS, Bitmap Logo) dalam file header terpisah (`WebPage.h` dan `Logo.h`) untuk efisiensi dan kerapian kode Arduino.

## Cara Penggunaan
1. Buka file `tb6612.ino` di Arduino IDE (pastikan board ESP32 sudah terinstal).
2. Sesuaikan konfigurasi Wi-Fi (SSID dan Password) di dalam kode jika diperlukan.
3. Upload kode ke board ESP32.
4. Buka Serial Monitor (baud rate 115200) untuk melihat IP address ESP32.
5. Akses IP address tersebut melalui web browser untuk membuka dashboard kendali robot.

## Struktur File
- `tb6612.ino`: File utama program Arduino.
- `WebPage.h`: Menyimpan sintaks HTML/CSS untuk tampilan antarmuka web.
- `Logo.h`: Menyimpan data bitmap (HEX) untuk logo antarmuka.
