# Stage 0 — Test Report

> Buat salinan file ini untuk setiap sesi pengujian. Jangan menimpa laporan sesi sebelumnya.

## 1. Identitas sesi

- Session ID:
- Tanggal/waktu:
- Operator:
- Repository branch:
- Firmware commit SHA:
- OS:
- PlatformIO Core version:
- PlatformIO IDE version (jika digunakan):
- Environment: `stage-0`
- Hardware target: LilyGO T-A7670X-S3 Standard
- Board ID: `esp32-s3-wroom-1-n16r2`
- LilyGO board marking:
- LilyGO PCB revision:
- Main Board revision:
- Serial port:
- USB connector: ESP-USB / lainnya:

## 2. Setup pengujian

- Sumber daya:
- Tegangan supply terukur:
- Arus supply terukur (jika tersedia):
- Peripheral terhubung:
- Peripheral dilepas:
- OEM starter path: wajib tidak terhubung
- Alat ukur:
- Catatan wiring/isolation:
- Foto setup / titik ukur:

## 3. Hasil build dan upload

### S0.1 — Clean build

- Command:
- Result: [PASS] / [FAIL] / [BLOCKED]
- Exit code:
- Build duration:
- Firmware size:
- Warning/error:
- Bukti/output:

### S0.2 — ESP-USB upload

- Command:
- Port:
- Result: [PASS] / [FAIL] / [BLOCKED]
- Upload duration:
- Output/error:

### S0.3 — Serial Monitor

- Command:
- Baud: 115200
- Result: [PASS] / [FAIL] / [BLOCKED]
- Banner startup terbaca: Ya / Tidak
- Catatan:

## 4. Boot dan runtime

### S0.4 — Boot stability

- Durasi observasi (minimum 10 menit):
- Jumlah reset spontan:
- Brownout terdeteksi:
- Watchdog/panic/Guru Meditation:
- Jumlah heartbeat teramati:
- Result: [PASS] / [FAIL] / [BLOCKED]
- Catatan:

### S0.5 — Target dan mode

- Target banner sesuai:
- Mode SAFE INPUT MONITOR sesuai:
- Relay FORCED LOW / OFF ditampilkan:
- Result: [PASS] / [FAIL] / [BLOCKED]
- Catatan:

## 5. Pengukuran RELAY_CTRL

> Jangan hubungkan OEM starter relay atau beban starter. Ukur net GPIO21 terhadap GND board berdasarkan skema.

| Kondisi | Tegangan terukur | Titik ukur / alat | Status |
|---|---:|---|---|
| Power-up / reset | | | [PASS] / [FAIL] / [BLOCKED] |
| Setelah startup | | | [PASS] / [FAIL] / [BLOCKED] |
| Idle selama runtime | | | [PASS] / [FAIL] / [BLOCKED] |

- Apakah level tetap LOW pada seluruh kondisi?:
- Result S0.6: [PASS] / [FAIL] / [BLOCKED]
- Catatan:

## 6. Diagnostic loop dan input baseline

| Input | Status awal dari serial | Transisi tak terduga? | Catatan |
|---|---|---|---|
| IGNITION | | | |
| BYPASS_STARTER_FEED | | | |
| KEY_UP | | | |
| KEY_DOWN | | | |
| KEY_OK | | | |
| KEY_BACK | | | |

- Heartbeat berlanjut: Ya / Tidak
- Result S0.7: [PASS] / [FAIL] / [BLOCKED]

## 7. Serial log lengkap

```text
Tempelkan log Serial Monitor lengkap di sini.
```

## 8. Anomali dan pemulihan

- Gejala:
- Waktu pertama terjadi:
- Kondisi saat terjadi:
- Langkah pemulihan:
- Apakah wiring/konfigurasi/firmware diubah?:
- Bukti setelah pemulihan:

## 9. Ringkasan akhir

```text
TEST STAGE-0 SUMMARY
[PASS] S0.1 — Clean build
[PASS] S0.2 — ESP-USB upload
[PASS] S0.3 — Serial 115200
[PASS] S0.4 — Stable boot >= 10 minutes
[PASS] S0.5 — Target and mode identification
[PASS] S0.6 — RELAY_CTRL LOW/OFF measured
[PASS] S0.7 — Diagnostic loop and input baseline
STAGE RESULT: PASS | FAIL | BLOCKED
```

- Kriteria yang sudah terbukti:
- Kriteria yang belum terbukti:
- Known issues:
- Rekomendasi tindak lanjut:
- Nama/lokasi file bukti pendukung:
