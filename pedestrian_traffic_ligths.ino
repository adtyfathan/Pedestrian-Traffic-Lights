// ── Pin Kendaraan ──────────────────────────────────────────
const int PIN_KEN_MERAH = 8;
const int PIN_KEN_KUNING = 9;
const int PIN_KEN_HIJAU = 10;

// ── Pin Pedestrian Sisi 1 ──────────────────────────────────
const int PIN_PED1_MERAH = 4;
const int PIN_PED1_HIJAU = 5;

// ── Pin Pedestrian Sisi 2 ──────────────────────────────────
const int PIN_PED2_MERAH = 6;
const int PIN_PED2_HIJAU = 7;

// ── Pin Tombol (INT0 = pin 2 Arduino Uno) ──────────────────
const int PIN_TOMBOL = 2;

// ── Waktu (milidetik) ──────────────────────────────────────
const unsigned long WAKTU_PENYEBERANGAN = 5000; // 5 detik pedestrian hijau
const unsigned long WAKTU_KUNING_KEDIP = 500;   // 500ms per kedip kuning
const int JUMLAH_KEDIP_KUNING = 3;              // kuning kedip 3x

// ── Flag Volatile untuk ISR ────────────────────────────────
volatile bool tombolDitekan = false;

// ── Fungsi-fungsi Bantu ────────────────────────────────────

/*  Matikan semua LED kendaraan */
void matikanKendaraan()
{
    digitalWrite(PIN_KEN_MERAH, LOW);
    digitalWrite(PIN_KEN_KUNING, LOW);
    digitalWrite(PIN_KEN_HIJAU, LOW);
}

/*  Matikan semua LED pedestrian */
void matikanPedestrian()
{
    digitalWrite(PIN_PED1_MERAH, LOW);
    digitalWrite(PIN_PED1_HIJAU, LOW);
    digitalWrite(PIN_PED2_MERAH, LOW);
    digitalWrite(PIN_PED2_HIJAU, LOW);
}

/*  Kondisi awal: kendaraan HIJAU, pedestrian MERAH */
void kondisiAwal()
{
    matikanKendaraan();
    matikanPedestrian();

    digitalWrite(PIN_KEN_HIJAU, HIGH);  // Kendaraan hijau
    digitalWrite(PIN_PED1_MERAH, HIGH); // Pedestrian 1 merah
    digitalWrite(PIN_PED2_MERAH, HIGH); // Pedestrian 2 merah
}

/*  Fase penyeberangan: kendaraan MERAH, pedestrian HIJAU */
void fasePenyeberangan()
{
    matikanKendaraan();
    matikanPedestrian();

    digitalWrite(PIN_KEN_MERAH, HIGH);  // Kendaraan merah
    digitalWrite(PIN_PED1_HIJAU, HIGH); // Pedestrian 1 hijau
    digitalWrite(PIN_PED2_HIJAU, HIGH); // Pedestrian 2 hijau
}

/*  Fase transisi: kendaraan KUNING kedip N kali */
void faseKuningTransisi()
{
    matikanPedestrian();
    matikanKendaraan();

    // Pedestrian kembali merah selama transisi
    digitalWrite(PIN_PED1_MERAH, HIGH);
    digitalWrite(PIN_PED2_MERAH, HIGH);

    // Kendaraan kuning kedip sebanyak JUMLAH_KEDIP_KUNING
    for (int i = 0; i < JUMLAH_KEDIP_KUNING; i++)
    {
        digitalWrite(PIN_KEN_KUNING, HIGH);
        delay(WAKTU_KUNING_KEDIP);
        digitalWrite(PIN_KEN_KUNING, LOW);
        delay(WAKTU_KUNING_KEDIP);
    }
}

// ── ISR (Interrupt Service Routine) ───────────────────────
void ISR_Tombol()
{
    tombolDitekan = true;
}

// ── Setup ──────────────────────────────────────────────────
void setup()
{
    // Konfigurasi pin LED kendaraan sebagai OUTPUT
    pinMode(PIN_KEN_MERAH, OUTPUT);
    pinMode(PIN_KEN_KUNING, OUTPUT);
    pinMode(PIN_KEN_HIJAU, OUTPUT);

    // Konfigurasi pin LED pedestrian sebagai OUTPUT
    pinMode(PIN_PED1_MERAH, OUTPUT);
    pinMode(PIN_PED1_HIJAU, OUTPUT);
    pinMode(PIN_PED2_MERAH, OUTPUT);
    pinMode(PIN_PED2_HIJAU, OUTPUT);

    // Konfigurasi tombol dengan pull-up internal
    // (tombol dihubungkan antara pin 2 dan GND)
    pinMode(PIN_TOMBOL, INPUT_PULLUP);

    // Aktifkan interrupt eksternal pada pin 2 (INT0)
    // Mode FALLING: terpicu saat tombol ditekan (HIGH → LOW)
    attachInterrupt(digitalPinToInterrupt(PIN_TOMBOL),
                    ISR_Tombol,
                    FALLING);

    // Mulai dengan kondisi awal
    kondisiAwal();

    Serial.begin(9600);
    Serial.println("=== Pedestrian Traffic Light ===");
    Serial.println("Kondisi awal: Kendaraan HIJAU, Pedestrian MERAH");
    Serial.println("Tekan tombol untuk aktifkan penyeberangan.");
}

// ── Loop Utama ─────────────────────────────────────────────
void loop()
{
    // Cek apakah ISR sudah menandai tombol ditekan
    if (tombolDitekan)
    {
        tombolDitekan = false; // Reset flag secepatnya

        // Debounce sederhana: abaikan jika tombol masih tertekan
        // (untuk menghindari noise/bouncing mekanik)
        delay(50);
        if (digitalRead(PIN_TOMBOL) == HIGH)
        {
            // Tombol sudah dilepas sebelum delay — mungkin noise, abaikan
            // Namun tetap jalankan karena sudah FALLING terdeteksi
        }

        Serial.println("\n[INTERRUPT] Tombol ditekan!");

        // === FASE 1: Kendaraan MERAH, Pedestrian HIJAU ===
        Serial.println("Fase 1: Kendaraan MERAH, Pedestrian HIJAU");
        fasePenyeberangan();

        // Tunggu selama waktu penyeberangan
        delay(WAKTU_PENYEBERANGAN);

        // === FASE 2: Transisi - Kuning Kedip ===
        Serial.println("Fase 2: Pedestrian MERAH, Kendaraan KUNING (transisi)");
        faseKuningTransisi();

        // === FASE 3: Kembali ke kondisi awal ===
        Serial.println("Fase 3: Kembali kondisi awal - Kendaraan HIJAU");
        kondisiAwal();

        Serial.println("Sistem siap menerima interrupt lagi.");
    }
}
