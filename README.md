# 🏠 Smart Home Security & Environmental Monitoring System (ESP8266 + Blynk IoT)

Sistem Internet of Things (IoT) berbasis **NodeMCU ESP8266** dan **Blynk Cloud** yang terbagi menjadi dua modul utama: kendali perangkat listrik jarak jauh serta pemantauan keamanan akses pintu/jendela (**Job 1**), dan pemantauan suhu-kelembapan ruangan dengan sistem alarm otomatis berbasis _setpoint_ (**Job 2**).

## 📂 Struktur Repositori

- `MuhamadDafaH_JOB1/` — Firmware kendali 2-channel relay & monitoring status pintu/jendela (`Blynk Cloud`)
- `MuhamadDafaH_JOB2/` — Firmware monitoring suhu-kelembapan DHT11, LCD I2C 20×4, & alarm buzzer otomatis berbasis _setpoint_

## 🧰 Perangkat Keras & Library

- **Mikrokontroler:** NodeMCU ESP8266
- **Modul Job 1:** 2-Channel Relay (`D0`, `D1`), 3x Toggle/Limit Switch (`D5`, `D6`, `D7`)
- **Modul Job 2:** Sensor DHT11 (`D5`), Active Buzzer (`D0`), LCD I2C 20×4 (`0x27`)
- **Platform & Library:** Arduino IDE, `ESP8266WiFi.h`, `BlynkSimpleEsp8266.h`, `DHT.h`, `LiquidCrystal_I2C.h`

## 📌 Pemetaan Virtual Pin Blynk

### Job 1 — Security & Relay Control

| Komponen                   | Pin ESP8266 | Virtual Pin | Fungsi                                         |
| :------------------------- | :---------: | :---------: | :--------------------------------------------- |
| **Relay 1 & Relay 2**      | `D0`, `D1`  | `V0`, `V1`  | Sakelar kendali beban listrik jarak jauh       |
| **Sensor Pintu Utama**     |    `D5`     | `V2` / `V5` | Status teks & indikator LED virtual            |
| **Sensor Pintu Belakang**  |    `D6`     | `V3` / `V6` | Status teks & indikator LED virtual            |
| **Sensor Jendela Samping** |    `D7`     | `V4` / `V7` | Status teks & indikator LED merah saat terbuka |

### Job 2 — Environmental Monitoring & Auto-Alarm

| Komponen                     |   Pin ESP8266 / I2C    | Virtual Pin | Fungsi                                                         |
| :--------------------------- | :--------------------: | :---------: | :------------------------------------------------------------- |
| **Sensor DHT11**             |          `D5`          | `V0`, `V1`  | Telemetri suhu (°C) dan kelembapan (%)                         |
| **Slider Setpoint & Enable** |           —            | `V2`, `V3`  | Ambang batas suhu maksimal & sakelar aktivasi alarm            |
| **Buzzer & Indikator**       |          `D0`          |    `V4`     | Peringatan suara & indikator saat `t > setpoin && enable == 1` |
| **LCD I2C 20×4**             | `SDA (D2)`, `SCL (D1)` |      —      | Tampilan lokal suhu, kelembapan, setpoint, dan status alarm    |
