# Stage 1 — TFT Retest / Regression Report

> Salin file ini untuk setiap sesi pengujian baru. Isi hasil aktual secara langsung. Jika pengujian berhasil, tulis **PASS**. Jika gagal, tulis **FAIL** dan jelaskan gejalanya. Jangan biarkan pilihan status dalam laporan yang sudah selesai.

## 1. Identitas sesi

- Tanggal/waktu:
- Operator:
- Branch / firmware commit:
- PlatformIO Core / environment:
- LilyGO board marking / PCB revision:
- Main Board revision:
- Marking modul display:
- Controller display:
- Lokasi bukti/foto/log:

## 2. Setup pengujian

- Sumber dan tegangan supply:
- Tegangan TFT VCC:
- Urutan konektor dikonfirmasi:
- Wiring SPI diperiksa:
- Wiring backlight / konfigurasi GPIO37:
- OEM starter path terputus:
- GPIO21 / RELAY_CTRL LOW/OFF:
- Instrumen dan catatan:

## 3. Build dan upload

- Perintah build:
- Hasil build:
- Perintah upload:
- Hasil upload:
- Serial port / baud:
- Lokasi log lengkap:

## 4. Identifikasi dan inisialisasi runtime

| Pemeriksaan | Nilai yang diharapkan | Hasil aktual | Status |
|---|---|---|---|
| ST7789 signature (jika modul terpasang) | `81 81 B3` | | |
| ILI9341 indexed ID4 (jika modul terpasang) | `41 00 93 41` | | |
| Runtime controller selection | Tepat satu signature cocok | | |
| Driver initialization | Driver terpilih berhasil diinisialisasi | | |
| Unknown/ambiguous behavior | Fail closed; tidak menebak controller | | |

## 5. Pemeriksaan visual

| Pemeriksaan | Kriteria penerimaan | Hasil aktual | Status |
|---|---|---|---|
| Teks/latar | Teks putih di atas hitam | | |
| Penanda sudut | Hijau, merah, biru, putih | | |
| Perimeter | Garis putih 1 px | | |
| Geometri | 240×320, rotation 0, tanpa clipping | | |
| Warna | Warna RGB tampil sesuai | | |
| Runtime soak | Stabil minimal 10 menit | Durasi: | |

## 6. Pengamatan elektris dan reliabilitas

- Arus backlight diukur:
- Jika diukur, nilai dan metode:
- Bukti tegangan/arus GPIO37:
- Kondisi rail 3V3:
- Suhu / panas abnormal:
- Frekuensi SPI yang diuji:
- SPI timing margin dikarakterisasi:
- Reliabilitas jangka panjang dikarakterisasi:
- Batasan lain:

Catat pengujian yang tidak dilakukan sebagai **NOT TESTED** atau **WAIVED** sesuai keputusan. Jangan menulis PASS untuk pengukuran yang tidak dilakukan. Functional PASS tidak otomatis berarti electrical qualification PASS.

## 7. Keselamatan dan anomali

- GPIO21 / RELAY_CTRL tetap LOW/OFF:
- OEM starter path tetap terputus:
- Brownout/reset/watchdog/bus contention:
- Panas/arus/bau/rail sag abnormal:
- Tindakan penghentian atau pemulihan:

## 8. Kesimpulan sesi

- Hasil fungsional ST7789:
- Hasil fungsional ILI9341:
- Hasil runtime auto-detection:
- Hasil functional Stage 1:
- Hasil electrical qualification:
- Risiko tersisa dan tindak lanjut:

**Gunakan PASS untuk setiap pemeriksaan yang lolos.** Jangan menyisakan teks pilihan seperti `PASS / FAIL / NOT TESTED` pada laporan yang sudah diisi. Template ini sengaja membiarkan kolom hasil kosong sampai pengujian dilakukan.
