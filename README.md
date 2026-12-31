# Sistem Monitoring Water Level Berbasis Internet of Things (ESP32, MQTT Mosquitto, dan Node-RED Dashboard)

Proyek Ujian Akhir Semester (UAS) mata kuliah **Internet of Things (IoT)**, Program Studi Teknik Informatika, Fakultas Teknik, Universitas PGRI Madiun (2026).

Sistem ini memantau ketinggian permukaan air secara *real-time* dari perangkat **ESP32 Dev Module** yang terhubung ke **Water Level Sensor** analog pada pin **GPIO 34**, mengirimkan data pembacaan dalam format **JSON** melalui protokol **MQTT** ke broker **Eclipse Mosquitto** (berjalan di dalam container **Docker** pada VM **Kali Linux**), lalu mengolah dan memvisualisasikannya melalui **Node-RED** dan **FlowFuse Dashboard** berbasis web.

---

## 1. Identitas Kelompok

| No | Nama | NIM |
|----|------|-----|
| 1 | Muhamad Sidik Wahyudi | 2405101002 |
| 2 | Hearis Yulia Rachma | 2405101061 |
| 3 | Okky Hendrawan | 2405101095 |
| 4 | Niva Ultiviola | 2405101009 |
| 5 | Akbar Rizki Ramadhani | 2405101007 |


- **Kelas:** 5A Teknik Informatika
- **Mata Kuliah:** Internet of Things (IoT)
- **Dosen Pengampu:** Moch Yusuf Asyhari
- **Institusi:** Program Studi Teknik Informatika, Fakultas Teknik, Universitas PGRI Madiun

---

## 2. Deskripsi Proyek & Arsitektur Sistem

### Latar Belakang
Pemantauan ketinggian permukaan air secara manual kurang efisien untuk kebutuhan monitoring berkelanjutan maupun pencegahan luapan atau kekosongan tangki air. Dengan memanfaatkan arsitektur IoT berbasis pola komunikasi *publish–subscribe* (MQTT), pembacaan sensor analog pada mikrokontroler ESP32 dapat dikirimkan secara berkala ke server lokal dan dipantau langsung melalui peramban web (*dashboard*) dari perangkat mana saja dalam jaringan yang sama.

### Alur Komunikasi Sistem

```text
[Water Level Sensor (Analog)]
        │  Sinyal analog -> GPIO 34 (ADC 12-bit, 0–4095)
        ▼
[ESP32 Dev Module (Publisher)]
        │  Rata-rata 10 sampel -> Payload JSON tiap 2 detik
        │  Topic: praktikum/iot  |  LWT: praktikum/status
        ▼
[Broker Eclipse Mosquitto (Docker @ Kali Linux, Port 1883)]
        │  Autentikasi username & password (allow_anonymous false)
        ▼
[Node-RED (Docker @ Kali Linux, Port 1880)]
        ├─► MQTT In (praktikum/iot)
        ├─► JSON Node (Always convert to JavaScript Object)
        ├─► Debug 1 (Object {sensor, value, device})
        ├─► Change 1 (msg.payload = msg.payload.value) ──► Gauge & Debug 2
        └─► Change 2 (msg.payload = msg.payload.value) ──► Line Chart (Grafik Real-Time)
```

---

## 3. Perangkat Keras, Skema Pengkabelan, & Perangkat Lunak

### Kebutuhan Perangkat Keras
- **ESP32 Dev Module (`ESP-WROOM-32`)**
- **Water Level Sensor** (sensor analog 3 pin: `S`, `+`, `-`)
- **Breadboard** dan **kabel jumper** (Female-to-Female / Male-to-Female)
- **Kabel data USB** untuk pemrograman dan catu daya (terdeteksi pada port `COM5` dengan driver CH340)
- **Wadah uji berisi air** untuk simulasi perendaman sensor
- **Laptop/PC Client & Server** (Windows untuk Arduino IDE/browser & VMware Workstation host Kali Linux)

### Pemetaan Pin (Wiring Diagram)

![Diagram Skematik Pengkabelan ESP32 dan Water Level Sensor](screenshoot_praktikum/skema.png)

| Pin Water Level Sensor | Pin ESP32 (`ESP-WROOM-32`) | Warna Kabel (Skema) | Fungsi |
|------------------------|----------------------------|---------------------|--------|
| `S` (Signal) | `GPIO 34` (`D34`) | Hijau | Masukan sinyal analog ke kanal ADC1 ESP32 |
| `+` (VCC) | `3V3` | Merah | Catu daya positif 3,3 V untuk modul sensor |
| `-` (GND) | `GND` | Hitam | Referensi ground sistem |

### Kebutuhan Perangkat Lunak
- **Arduino IDE 2.3.10** dengan board *ESP32 Dev Module* dan pustaka:
  - `WiFi.h` (bawaan ESP32 Arduino Core)
  - `PubSubClient.h` (MQTT Client)
- **Driver USB-to-Serial CH340 (`tools/CH341SER.EXE`)** untuk board ESP32 ber-chip `VID_1A86&PID_7523`
- **VMware Workstation** dengan VM **Kali Linux** (`kali-linux-2026.3-vmware-amd64`) menggunakan adapter jaringan mode **Bridged**
- **Docker & Docker Compose** menjalankan:
  - `eclipse-mosquitto:2` (MQTT Broker, port `1883` & WebSockets `9001`)
  - `nodered/node-red:latest` (Node-RED Editor & **FlowFuse Dashboard 2.0**, port `1880`)

---

## 4. Struktur Direktori Repository

```text
UAS/
├── README.md                                       # Dokumentasi proyek & panduan menjalankan sistem
├── Laporan_Praktikum_IoT_ESP32_MQTT_NodeRED.docx   # Laporan lengkap praktikum/UAS (format UNIPMA)
├── Penduan ESP32 x MQTT x Node-RED.pdf             # Modul panduan praktikum IoT
├── Tugas_UAS.txt                                   # Ketentuan tugas UAS
├── ESP32_WaterLevel_MQTT/
│   └── ESP32_WaterLevel_MQTT.ino                   # Source code firmware ESP32 (Wi-Fi + ADC + MQTT)
├── screenshoot_praktikum/                          # Dokumentasi rangkaian, server, serial, & dashboard
│   ├── skema.png                                   # Diagram skematik pengkabelan
│   ├── skema_rakit.png                             # Foto rangkaian fisik pada breadboard & gelas uji
│   ├── Screenshot_6.png                            # Konfigurasi mosquitto.conf, passwd, & uji pub lokal
│   ├── Screenshot_7.png                            # Tampilan FlowFuse Dashboard (Gauge & Line Chart)
│   ├── Screenshot_8.png                            # Flow Node-RED & log Debug Messages
│   ├── Screenshot_9.png                            # Status docker ps & IP VM Bridged (192.168.0.135)
│   ├── Screenshot_10.png                           # Output Serial Monitor Arduino IDE (COM5)
│   ├── Screenshot_11.png                           # Arduino IDE 2.3.10 + kode & Serial Monitor
│   └── WhatsApp Image 2026-12-31 at 12.13.16 (1..3).jpeg  # Foto pengujian end-to-end langsung
└── tools/
    ├── CH341SER.EXE                                # Driver USB-to-Serial CH340 untuk Windows
    └── mosquitto-2.1.4-install-windows-x64.exe     # Installer Mosquitto client/broker untuk Windows
```

---

## 5. Cara Menjalankan Sistem

### Langkah 1 — Konfigurasi Jaringan & Server Docker (Kali Linux VM)
1. Pada pengaturan **VMware Workstation**, ubah **Network Adapter** VM Kali Linux ke mode **Bridged** agar berada satu subnet dengan Wi-Fi perangkat ESP32 (contoh hasil uji: jaringan Wi-Fi `LAB MULTIMEDIA` `192.168.0.0/24`, IP VM `192.168.0.135`, IP laptop Windows `192.168.0.134`).
2. Pastikan konfigurasi `/home/kali/mosquitto-docker/config/mosquitto.conf` mengaktifkan listener dan autentikasi:
   ```conf
   listener 1883
   allow_anonymous false
   password_file /mosquitto/config/passwd

   listener 9001
   protocol websockets

   persistence true
   persistence_location /mosquitto/data/
   autosave_interval 300
   persistent_client_expiration 1d

   log_dest stdout
   connection_messages true
   log_timestamp true
   ```
3. Jalankan container Docker dan verifikasi port serta IP VM:
   ```bash
   docker-compose up -d
   docker ps
   hostname -I
   ```
   Pastikan container `mosquitto` (`0.0.0.0:1883->1883/tcp`, `0.0.0.0:9001->9001/tcp`) dan `nodered` (`0.0.0.0:1880->1880/tcp`, status `healthy`) berjalan aktif.
4. Uji keterjangkauan port broker dari Windows PowerShell:
   ```powershell
   Test-NetConnection 192.168.0.135 -Port 1883
   ```
   Pastikan hasilnya `TcpTestSucceeded : True`.

### Langkah 2 — Persiapan Driver & Upload Firmware ESP32
1. Hubungkan ESP32 ke laptop Windows. Jika port COM belum muncul dan Device Manager mendeteksi perangkat USB dengan `VID_1A86&PID_7523` (chip CH340), jalankan installer driver `tools/CH341SER.EXE` lalu klik **INSTALL**, kemudian cabut-pasang ulang kabel USB.
2. Buka berkas `ESP32_WaterLevel_MQTT/ESP32_WaterLevel_MQTT.ino` di **Arduino IDE**.
3. Pasang pustaka **PubSubClient** melalui *Library Manager* jika belum tersedia, lalu pilih board **ESP32 Dev Module** dan port serial yang aktif (pada pengujian: `COM5`).
4. Sesuaikan konstanta jaringan dan MQTT pada kode dengan lingkungan lokal Anda (berkas di repositori memakai placeholder agar kredensial tidak tersebar):
   ```cpp
   const char* ssid = "LAB MULTIMEDIA";          // Default repo: "NAMA_WIFI"
   const char* password = "<PASSWORD_WIFI>";     // Default repo: "PASSWORD_WIFI"

   const char* mqtt_server = "192.168.0.135";    // Default repo: "192.168.5.128"
   const int mqtt_port = 1883;
   const char* mqtt_user = "<USERNAME_MQTT>";    // Sesuaikan dengan file passwd Mosquitto
   const char* mqtt_password = "<PASSWORD_MQTT>";

   #define SENSOR_PIN 34
   const char* topic_sensor = "praktikum/iot";   // Default repo: "esp32/waterlevel"
   const char* topic_status = "praktikum/status";// Default repo: "esp32/status"
   ```
   > **Catatan keamanan:** Jangan mengunggah password Wi-Fi maupun kredensial MQTT asli ke repositori publik.
5. Klik **Upload** ke ESP32 dan buka **Serial Monitor** pada baud rate **115200**. Pastikan muncul pesan `WiFi Terhubung!`, `MQTT Terhubung!`, dan log `Status Publish: BERHASIL` tiap 2 detik.

### Langkah 3 — Konfigurasi Flow & Dashboard Node-RED
1. Buka editor Node-RED melalui browser di `http://192.168.0.135:1880/`.
2. Pastikan paket `@flowfuse/node-red-dashboard` telah terpasang melalui *Menu → Manage palette → Install*.
3. Susun *flow* dengan konfigurasi node berikut:
   - **MQTT In:** Broker `192.168.0.135:1883` (isi kredensial keamanan), Topic `praktikum/iot` (status `connected`).
   - **JSON:** Action `Always convert to JavaScript Object`, Property `msg.payload`.
   - **Debug 1:** Output `msg.payload` (memeriksa objek `{sensor, value, device}`).
   - **Change 1 & Change 2:** Rule `Set msg.payload` ke `msg.payload.value` (tipe `msg`).
   - **Debug 2:** Output `msg.payload` (memastikan tipe data numerik).
   - **Gauge (`Nilai Touch`):** `Half Gauge` – `Needle`, Value `msg.payload`, rentang `0`–`4095`, segmen kuning `3000`, merah `3500`.
   - **Line Chart (`Grafik Sensor Touch`):** Sumbu Y `0`–`4000`, sumbu X `Waktu`.
4. Klik **Deploy**, lalu buka antarmuka dashboard di:
   ```text
   http://192.168.0.135:1880/dashboard/page1
   ```

---

## 6. Format Payload & Parameter Pengujian

Setiap 2 detik (`interval = 2000 ms`), ESP32 membaca rata-rata dari **10 sampel ADC 12-bit** pada `GPIO 34` dan mengirim JSON berikut ke topic `praktikum/iot`:

```json
{
  "sensor": "waterlevel",
  "value": 794,
  "device": "ESP32"
}
```

### Ringkasan Hasil Pengujian Aktual

| Komponen / Tahap | Hasil Pengamatan | Status |
|------------------|------------------|--------|
| Koneksi Wi-Fi ESP32 | Terhubung ke `LAB MULTIMEDIA` (IP sesi awal `192.168.0.137`) | Berhasil |
| Koneksi TCP Port `1883` | `Test-NetConnection 192.168.0.135 -Port 1883` → `TcpTestSucceeded: True` | Berhasil |
| Serial Monitor (`COM5`) | Mencetak payload JSON dan `Status Publish: BERHASIL` (contoh nilai: `293, 285, 278, 273, 267, 265, 262, 258, 260, 266, 264`) | Berhasil |
| Node-RED `debug 1` & `debug 2` | `debug 1` menampilkan Object JSON; `debug 2` menampilkan angka (`437, 1074, 1059, 1054`; uji sebelumnya `380, 1110, 1226, 476`) | Berhasil |
| FlowFuse Dashboard (`/dashboard/page1`) | HTTP `200 OK`; Gauge bergerak *real-time* (teramati `794`, `1033`, `121x`) dan grafik garis memperbarui kurva sesuai kedalaman sensor di air | Berhasil |

---

## 7. Dokumentasi Hasil Praktikum

| Dokumentasi | Keterangan |
|-------------|------------|
| ![](screenshoot_praktikum/skema_rakit.png) | Rangkaian fisik ESP32 pada breadboard dan sensor water level dicelupkan ke wadah uji air (`skema_rakit.png`) |
| ![](screenshoot_praktikum/Screenshot_6.png) | Konfigurasi `mosquitto.conf`, file `passwd`, dan uji publish awal pada container Docker (`Screenshot_6.png`) |
| ![](screenshoot_praktikum/Screenshot_9.png) | Verifikasi container `mosquitto` & `nodered` serta IP Bridged `192.168.0.135` (`Screenshot_9.png`) |
| ![](screenshoot_praktikum/Screenshot_10.png) | Output Serial Monitor Arduino IDE pada `COM5` dengan status `BERHASIL` (`Screenshot_10.png`) |
| ![](screenshoot_praktikum/Screenshot_8.png) | Flow Node-RED lengkap beserta output `debug 1` (Object) dan `debug 2` (Number) (`Screenshot_8.png`) |
| ![](screenshoot_praktikum/Screenshot_7.png) | Tampilan FlowFuse Dashboard (`Gauge = 794` dan `Line Chart`) (`Screenshot_7.png`) |
| ![](screenshoot_praktikum/WhatsApp%20Image%202026-12-31%20at%2012.13.16%20(3).jpeg) | Pengujian sistem terpadu langsung saat sensor dicelupkan ke air (`Gauge = 1033`) |

---

## 8. Troubleshooting

1. **Port COM ESP32 tidak terdeteksi di Arduino IDE:**
   Board ESP32 yang digunakan memakai chip USB-to-Serial **CH340** (`VID_1A86&PID_7523`), bukan CP210x. Pasang driver `tools/CH341SER.EXE` agar port (misalnya `COM5`) aktif.
2. **ESP32 gagal konek MQTT (`state = -2`):**
   VM Kali Linux awalnya berjalan pada mode NAT (`192.168.5.128`) yang terisolasi dari Wi-Fi lokal. Ubah adapter VMware ke mode **Bridged** (`192.168.0.135`) dan perbarui `mqtt_server`.
3. **Perintah `netstat` Windows gagal (`snmpapi.dll` error):**
   Gunakan `Test-NetConnection 192.168.0.135 -Port 1883` di PowerShell untuk memeriksa keterjangkauan port broker.
4. **Koneksi ditolak broker Mosquitto:**
   Karena `allow_anonymous false` aktif pada `mosquitto.conf`, pastikan `mqtt_user` dan `mqtt_password` pada ESP32 maupun Node-RED sesuai dengan file `/mosquitto/config/passwd`.
5. **Gauge menampilkan nilai `0`:**
   Pastikan node **JSON** mengonversi payload menjadi objek JavaScript dan node **Change** mengekstrak `msg.payload.value` dengan rentang Gauge `0`–`4095`.

---

## 9. Saran Pengembangan

- Melakukan kalibrasi sensor pada beberapa titik ketinggian air (`0%`–`100%`) agar angka ADC mentah (`0–4095`) dapat dikonversi menjadi satuan ketinggian (`cm`) atau persentase (`%`).
- Mengubah label widget bawaan panduan (`Nilai Touch` dan `Grafik Sensor Touch`) menjadi label khusus *Water Level*.
- Menggunakan *DHCP static lease* pada router untuk IP VM server agar `192.168.0.135` tetap konsisten.

---

## Referensi

- Asyhari, M. Y. (2026). *Modul Praktikum ESP32 x MQTT x Node-RED: Quick Started*. Program Studi Teknik Informatika, Universitas PGRI Madiun.
- Eclipse Mosquitto Documentation: <https://mosquitto.org/documentation/>
- Node-RED Documentation: <https://nodered.org/docs/>
- FlowFuse Dashboard 2.0 Documentation: <https://dashboard.flowfuse.com/>
- Espressif ESP32 ADC Guide: <https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/adc_oneshot.html>
