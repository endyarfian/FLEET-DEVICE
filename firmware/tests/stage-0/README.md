# Stage 0 — Firmware Build, Upload, dan Boot Validation

**Target:** LilyGO T-A7670X-S3 Standard + Fleet Device Main Board Rev 1.2D  
**Firmware environment:** `T-A7670X-S3-Standard`  
**Framework:** PlatformIO / Arduino  
**Status:** READY FOR OPERATOR EXECUTION — belum dinyatakan PASS  
**Dokumen induk:** `firmware/docs/HARDWARE_TEST_PLAN.md`

---

## 1. Tujuan

Stage 0 memastikan fondasi firmware dapat:

1. dikompilasi menggunakan konfigurasi PlatformIO yang ditetapkan;
2. diunggah melalui konektor **ESP-USB**;
3. melakukan boot dan menyediakan Serial Monitor pada 115200 baud;
4. menjalankan diagnostic loop secara stabil; dan
5. mempertahankan output `GPIO21 / RELAY_CTRL` pada kondisi LOW/OFF selama reset, startup, dan idle.

Stage ini adalah baseline firmware dan keselamatan. Keberhasilan kompilasi saja **bukan** bukti bahwa perangkat keras telah lulus.

## 2. Batasan keselamatan

- Jangan menghubungkan jalur kontrol ke OEM starter relay/vehicle starter selama Stage 0.
- Jangan melakukan pengujian starter, bypass, atau aktivasi relay.
- `GPIO21 / RELAY_CTRL` wajib tetap LOW/OFF.
- Jangan mengubah pin mapping, wiring, atau konfigurasi power untuk mengatasi kegagalan tanpa mencatat dan meninjau perubahan terlebih dahulu.
- Gunakan satu sumber daya yang sesuai dengan skema power board. Jangan menggabungkan suplai USB dan suplai eksternal kecuali skema memastikan hal tersebut aman.
- Hentikan pengujian jika terjadi brownout, reboot berulang, bau/panas tidak normal, arus berlebih, atau kondisi GPIO yang tidak diharapkan.
- Jangan menghapus flash, mengubah fuse, atau melakukan erase sebagai langkah pemulihan pertama.

## 3. Prasyarat

- Repository sudah di-clone dan branch kerja berada pada versi yang akan diuji.
- PlatformIO Core tersedia melalui PlatformIO IDE atau CLI.
- Target board terpasang dan identitas/PCB revision dicatat.
- Kabel USB data terhubung ke konektor **ESP-USB** LilyGO, bukan Modem-USB.
- Tidak ada jalur OEM starter yang terhubung/aktif.
- Sumber daya dan metode pemberian daya telah dipastikan sesuai dengan skema perangkat.
- Serial port dapat diidentifikasi di Device Manager (Windows) atau daftar port sistem operasi.

Catat versi PlatformIO, OS, board marking, PCB revision, sumber daya, dan port serial pada laporan.

## 4. Identitas firmware yang diuji

- Project directory: `firmware/`
- PlatformIO environment: `T-A7670X-S3-Standard`
- Board ID: `esp32-s3-wroom-1-n16r2`
- Platform: `espressif32@6.12.0`
- Framework: `arduino`
- Serial baud: `115200`
- Upload speed: `460800`
- USB upload interface: ESP-USB

Firmware saat ini adalah **SAFE INPUT MONITOR**. Firmware menampilkan status awal input IGNITION, BYPASS_STARTER_FEED, dan empat tombol keypad, lalu memonitor perubahan input dan mengirim heartbeat setiap 5 detik. Firmware tidak menginisialisasi modem, GPS, TFT, fingerprint, RTC, atau peripheral lain.

## 5. Prosedur pengujian

Jalankan perintah dari direktori `firmware/`.

### S0.1 — Verifikasi konfigurasi dan clean build

Periksa environment yang tersedia:

```bash
pio project config
```

Bersihkan hasil build sebelumnya:

```bash
pio run -e T-A7670X-S3-Standard -t clean
```

Lakukan build:

```bash
pio run -e T-A7670X-S3-Standard
```

**Expected result**
- Environment `T-A7670X-S3-Standard` dikenali.
- Dependency/platform ter-resolve.
- Proses compile dan link selesai dengan exit code 0.
- Firmware artifact dihasilkan di direktori build PlatformIO.

**Evidence**
- Salin output terminal lengkap, terutama environment, versi platform, error/warning, dan ringkasan ukuran firmware.
- Catat commit SHA yang sedang diuji.

Jangan lanjut upload jika build gagal.

### S0.2 — Identifikasi port dan upload melalui ESP-USB

Hubungkan ESP-USB. Identifikasi port serial yang muncul. Pada Windows, periksa Device Manager → Ports (COM & LPT).

Upload:

```bash
pio run -e T-A7670X-S3-Standard -t upload --upload-port COMx
```

Ganti `COMx` dengan port aktual. Untuk sistem operasi lain, gunakan device path yang sesuai.

**Expected result**
- PlatformIO dapat membuka port yang benar.
- Proses upload selesai tanpa timeout atau error.
- Board melakukan reset/restart setelah upload sesuai perilaku boot normal.

Jika auto-reset gagal, catat pesan error terlebih dahulu. Jangan langsung mengubah wiring atau menekan kombinasi tombol boot/reset berulang kali tanpa mencatat kondisi awal.

### S0.3 — Serial Monitor

Buka Serial Monitor:

```bash
pio device monitor -b 115200 --port COMx
```

Ganti `COMx` dengan port aktual.

**Expected startup output** (format dan nilai input dapat mengikuti kondisi aktual):

```text
FLEET DEVICE — FIRMWARE DIAGNOSTICS
Target: LilyGO T-A7670X-S3 Standard
Mode: SAFE INPUT MONITOR
Relay command: FORCED LOW / OFF
```

Diikuti status awal:
- `IGNITION`
- `BYPASS_STARTER_FEED`
- `KEY_UP`
- `KEY_DOWN`
- `KEY_OK`
- `KEY_BACK`

Pastikan output tidak berupa karakter acak akibat baud rate yang salah. Catat seluruh log sejak board reset.

### S0.4 — Boot stability

Biarkan firmware berjalan sekurang-kurangnya **10 menit** tanpa mengirim perintah atau mengaktifkan input eksternal.

**Expected result**
- Banner startup muncul satu kali per boot.
- Tidak ada boot loop atau reset spontan.
- Tidak ada pesan brownout, watchdog, panic, atau Guru Meditation.
- Heartbeat muncul berulang setiap sekitar 5 detik.
- Serial Monitor tetap responsif.

Catat jumlah heartbeat yang terlihat dan setiap pesan anomali. Jika board reset, simpan log sebelum melakukan percobaan ulang.

### S0.5 — Verifikasi target dan mode

Pastikan banner mengidentifikasi:
- Target: `LilyGO T-A7670X-S3 Standard`
- Mode: `SAFE INPUT MONITOR`
- Relay command: `FORCED LOW / OFF`

Jika identitas tidak sesuai, hentikan Stage 0 dan periksa firmware yang benar-benar di-upload serta environment yang digunakan.

### S0.6 — Verifikasi RELAY_CTRL LOW/OFF

**Jangan menghubungkan OEM starter relay atau beban starter.**

Dengan alat ukur yang sesuai:
1. Identifikasi titik ukur GPIO21/REL​AY_CTRL berdasarkan skema/netlist Main Board.
2. Ukur tegangan terhadap GND board.
3. Lakukan pengamatan saat power-up/reset, setelah banner startup, dan selama idle.
4. Catat nilai tegangan dan kondisi pengukuran.

**Expected result:** level logika pada net RELAY_CTRL tetap LOW sesuai level listrik rangkaian saat semua kondisi tersebut. Firmware diagnostic saat ini tidak memiliki jalur perintah untuk mengubah relay menjadi ON; hardware pull-down juga harus mempertahankan kondisi aman saat MCU belum mengendalikan pin.

Jangan menyimpulkan PASS hanya dari pesan Serial. Pengukuran pada net fisik diperlukan untuk menguji kondisi perangkat keras. Jika titik ukur tidak dapat diakses atau belum teridentifikasi dengan pasti, tandai `[BLOCKED]`, bukan PASS.

### S0.7 — Diagnostic loop dan input baseline

Amati heartbeat dan status awal input selama periode pengujian.

Pada Stage 0, jangan melakukan simulasi IGNITION/STARTER atau menekan tombol sebagai uji fungsi. Pengujian fungsional masing-masing input dilakukan pada stage berikutnya. Jika ada transisi input spontan tanpa tindakan operator, rekam pin, waktu, log, dan kondisi wiring; jangan menganggapnya normal.

**Expected result**
- Heartbeat terus berjalan.
- Tidak ada loop yang berhenti atau reset.
- Tidak ada transisi input tak terduga yang tidak dapat dijelaskan.

## 6. Kriteria kelulusan

Stage 0 hanya dinyatakan **PASS** jika seluruh kriteria wajib berikut terpenuhi:

| ID | Kriteria | Bukti minimum |
|---|---|---|
| S0.1 | Clean build berhasil | Output build dan exit code 0 |
| S0.2 | Upload ESP-USB berhasil | Output upload dan port yang digunakan |
| S0.3 | Serial 115200 terbaca | Log startup yang dapat dibaca |
| S0.4 | Boot stabil minimal 10 menit | Log tanpa reset/panic/brownout dan heartbeat |
| S0.5 | Target dan mode benar | Banner startup |
| S0.6 | RELAY_CTRL tetap LOW/OFF | Pengukuran fisik saat reset, startup, idle |
| S0.7 | Diagnostic loop berkelanjutan | Heartbeat dan log observasi |

Status:
- `PASS`: semua kriteria wajib lulus dan bukti tersimpan.
- `FAIL`: ada kriteria yang diuji dan hasil aktual tidak memenuhi expected result.
- `BLOCKED`: pengujian tidak dapat dilakukan atau bukti wajib belum tersedia.

Jangan melanjutkan ke Stage 1 jika Stage 0 berstatus FAIL atau BLOCKED.

## 7. Penanganan kegagalan

### Build gagal
- Simpan seluruh output error.
- Catat versi PlatformIO dan environment.
- Jangan mengganti versi platform/library secara acak.
- Perbaiki hanya penyebab yang dapat dibuktikan, lalu ulangi clean build.

### Upload gagal
- Pastikan konektor ESP-USB, kabel data, port, dan driver.
- Tutup Serial Monitor sebelum upload.
- Catat pesan timeout/connection.
- Jangan gunakan Modem-USB untuk upload firmware ESP32.

### Serial kosong/tidak terbaca
- Pastikan port dan baud 115200.
- Tekan reset satu kali dan rekam log sejak awal.
- Periksa apakah firmware benar-benar berhasil di-upload.
- Jangan melakukan erase flash sebagai langkah awal.

### Reboot, brownout, atau panas/arus tidak normal
- Hentikan pengujian dan lepaskan daya dengan aman.
- Catat sumber daya, tegangan, arus (jika diukur), peripheral terpasang, dan log terakhir.
- Lakukan isolasi bertahap sesuai prosedur keselamatan; jangan menghapus data sensor atau mengubah wiring tanpa catatan.

### RELAY_CTRL tidak LOW
- Hentikan pengujian segera.
- Jangan sambungkan OEM starter path.
- Periksa wiring, titik ukur, konfigurasi pin, reset state, dan hardware pull-down.
- Jangan lanjut sebelum penyebab ditemukan dan kondisi OFF dibuktikan kembali.

## 8. Artefak yang wajib disimpan

Simpan satu laporan per sesi dengan:
- commit SHA firmware;
- versi PlatformIO dan OS;
- board marking dan PCB revision;
- port serial dan konektor USB yang digunakan;
- output clean build dan upload;
- log Serial Monitor lengkap;
- durasi boot stability;
- hasil pengukuran RELAY_CTRL pada reset/startup/idle;
- status setiap test ID;
- foto setup dan titik ukur bila tersedia.

Gunakan `TEST_REPORT_TEMPLATE.md` di folder ini. Jangan menimpa laporan sesi sebelumnya.

## 9. Ringkasan hasil

Isi setelah seluruh pengujian selesai:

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

**Catatan:** Dokumen ini adalah prosedur pengujian. Tidak ada hasil build, upload, boot, atau pengukuran fisik yang dinyatakan berhasil sebelum operator menjalankan dan melampirkan buktinya.
