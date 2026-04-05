# 🚦 Pedestrian Traffic Light dengan Arduino Uno

> **Pemrograman Sistem Tertanam**  
> Aditya Fathan Naufaldi
> NIM : H1D023076

---

## Video Demo

![Demo Pedestrian Traffic Light](dokumentasi/demo.gif)

---

## 📋 Deskripsi Proyek

Proyek ini merupakan simulasi sistem **pedestrian traffic light** menggunakan **Arduino Uno** yang diprogram dengan bahasa C/C++ dan disimulasikan menggunakan **Tinkercad**. Sistem mengontrol satu lampu lalu lintas kendaraan (merah, kuning, hijau) dan dua lampu penyeberang jalan (merah, hijau) yang diaktifkan melalui penekanan tombol **pushbutton** menggunakan mekanisme **interrupt eksternal**.

Proyek ini merupakan pengembangan dari tugas sebelumnya (traffic light 4 simpang) dan menerapkan konsep **hardware interrupt**, **ISR (Interrupt Service Routine)**, serta **state machine berbasis millis()** sebagai arsitektur program yang tidak memblokir eksekusi utama.

---

## 🎯 Tujuan Pembelajaran

- Memahami konsep **interrupt eksternal (hardware interrupt)** pada Arduino Uno
- Menguasai penggunaan fungsi **`attachInterrupt()`** dan **Interrupt Service Routine (ISR)**
- Mengimplementasikan **state machine** sebagai arsitektur program yang tidak memblokir eksekusi utama
- Merancang sistem pedestrian traffic light dengan logika kondisi awal, fase penyeberangan, dan transisi
- Menguji simulasi rangkaian menggunakan **Tinkercad**

---

## ⚙️ Spesifikasi Sistem

| Parameter | Keterangan |
|---|---|
| Platform | Arduino Uno |
| Jumlah Kelompok Lampu | 3 (Kendaraan, Pedestrian Sisi 1, Pedestrian Sisi 2) |
| Total LED | 7 LED |
| Tombol Interupsi | 1 Pushbutton (Pin 2 / INT0) |
| Kondisi Default | Kendaraan **HIJAU**, Pedestrian **MERAH** |
| Fase Penyeberangan | Kendaraan **MERAH**, Pedestrian **HIJAU** selama **5 detik** |
| Transisi Kembali | Kuning **kedip 3 kali** (500ms ON / 500ms OFF) |
| Mode Interrupt | `CHANGE` (lebih reliabel di Tinkercad) |

---

## 🔌 Pemetaan Pin Arduino

| Komponen | Warna LED | Pin Arduino Uno |
|---|---|---|
| **Traffic Light Kendaraan** | Merah | Pin 8 |
| **Traffic Light Kendaraan** | Kuning | Pin 9 |
| **Traffic Light Kendaraan** | Hijau | Pin 10 |
| **Pedestrian Sisi 1** | Merah | Pin 4 |
| **Pedestrian Sisi 1** | Hijau | Pin 5 |
| **Pedestrian Sisi 2** | Merah | Pin 6 |
| **Pedestrian Sisi 2** | Hijau | Pin 7 |
| **Tombol Interupsi** | - | Pin 2 (INT0) |

---

## 🏗️ Struktur Kode

```
pedestrian_traffic_light.ino
│
├── Definisi Pin (konstanta LED & tombol)
├── Enum State Machine (STATE_NORMAL, STATE_PEDESTRIAN, STATE_KUNING, STATE_KUNING_OFF)
├── Variabel Global (volatile bool tombolDitekan, stateSaatIni, waktuMulai)
├── setup()              → Inisialisasi pin, interrupt, & kondisi awal
├── loop()               → Cek flag tombol & jalankan state machine
├── ISR_Tombol()         → Interrupt Service Routine (set flag + debounce)
├── setStateNormal()     → Kendaraan hijau, pedestrian merah
├── setStatePedestrian() → Kendaraan merah, pedestrian hijau
├── setStateKuningOn()   → Lampu kuning ON
└── setStateKuningOff()  → Lampu kuning OFF
```

### Penjelasan Fungsi Utama

#### `setup()`
Dijalankan sekali saat Arduino menyala. Mendaftarkan seluruh pin LED sebagai `OUTPUT` dan tombol sebagai `INPUT_PULLUP`, mengaktifkan interrupt eksternal pada pin 2 dengan mode `CHANGE`, kemudian memanggil `setStateNormal()` sebagai kondisi awal sistem.

#### `loop()`
Berjalan terus-menerus. Memeriksa flag `tombolDitekan` dan menjalankan state machine menggunakan `switch-case`. Karena menggunakan `millis()` alih-alih `delay()`, fungsi ini selalu responsif terhadap interrupt kapan pun.

#### `ISR_Tombol()`
Fungsi yang dipanggil secara otomatis oleh hardware saat interrupt terjadi. Hanya men-set flag `tombolDitekan = true` dan menerapkan debounce sederhana menggunakan `static variable` untuk mencegah interrupt terpicu berulang kali akibat bouncing tombol.

#### `setStateNormal()`
Mengatur sistem ke kondisi default: lampu kendaraan **hijau** menyala, kedua lampu pedestrian **merah** menyala. Dipanggil saat startup dan setelah fase transisi kuning selesai.

#### `setStatePedestrian()`
Mengatur sistem ke fase penyeberangan: lampu kendaraan **merah** menyala, kedua lampu pedestrian **hijau** menyala selama **5 detik**.

#### `setStateKuningOn()` dan `setStateKuningOff()`
Mengatur efek kedip lampu kuning sebagai transisi sebelum sistem kembali ke kondisi normal. Kuning berkedip sebanyak **3 kali** (masing-masing 500ms) menggunakan state machine.

---

## 🔄 Diagram Alur Sistem

```
[START]
   │
   ▼
[STATE_NORMAL]
Kendaraan HIJAU | Pedestrian MERAH
   │
   │  ← Tombol Ditekan (Interrupt)
   ▼
[STATE_PEDESTRIAN]
Kendaraan MERAH | Pedestrian HIJAU
   │
   │  ← 5 detik berlalu
   ▼
┌─────────────────────────────────────┐
│  Transisi Kuning (3x Kedip)         │
│                                     │
│  STATE_KUNING  →  STATE_KUNING_OFF  │
│  (500ms ON)       (500ms OFF)       │
│          ↑_________|  (ulangi 3x)   │
└─────────────────────────────────────┘
   │
   ▼
[STATE_NORMAL]
Kendaraan HIJAU | Pedestrian MERAH
   │
   ▼
[Menunggu Tombol Berikutnya ...]
```

---

## 🖥️ Cara Menjalankan Simulasi

### Menggunakan Tinkercad
1. Buka tautan simulasi berikut: [Tinkercad Simulation](https://www.tinkercad.com/things/7RJcttJQ7UQ/editel?returnTo=%2Fdashboard%2Fdesigns%2Fall&sharecode=g1nJ9juG__C-6yG3xSaEO1dfFvHHwS6BDoFzH_q9B4g)
2. Atau buat proyek baru → pilih **Circuits** di [Tinkercad](https://www.tinkercad.com)
3. Tambahkan komponen: **1x Arduino Uno**, **7x LED** (3 merah, 1 kuning, 3 hijau), **7x resistor 220Ω**, dan **1x Pushbutton**
4. Hubungkan komponen sesuai tabel pemetaan pin di atas
5. Salin isi file `pedestrian_traffic_light.ino` ke editor kode Tinkercad
6. Klik **Start Simulation** dan tekan tombol pushbutton untuk menguji sistem

---

## ✅ Hasil yang Dicapai

- [x] Kondisi default: lampu kendaraan hijau dan kedua lampu pedestrian merah
- [x] Interrupt eksternal pada Pin 2 (INT0) mendeteksi penekanan tombol secara real-time
- [x] Fase penyeberangan: kendaraan merah, pedestrian hijau selama 5 detik
- [x] Transisi kuning berkedip 3 kali (500ms) sebelum kembali ke kondisi normal
- [x] State machine berbasis `millis()` — tidak ada `delay()` yang memblokir loop utama
- [x] Debounce pada ISR mencegah interrupt terpicu berulang akibat bouncing tombol
- [x] Mode `CHANGE` pada `attachInterrupt()` terbukti lebih reliabel di Tinkercad
- [x] Sistem berjalan terus-menerus dan selalu siap menerima input tombol

---

## 🛠️ Tools & Teknologi

| Tool | Kegunaan |
|---|---|
| Arduino Uno | Mikrokontroler utama |
| Arduino IDE | Penulisan dan upload kode |
| Tinkercad | Simulasi rangkaian online |
| C/C++ (Arduino) | Bahasa pemrograman |
| GitHub | Version control & dokumentasi |
