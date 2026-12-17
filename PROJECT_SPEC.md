# PROJECT_SPEC.md — K04 Pemantauan dan Distribusi Air Bersih

## 1. Identitas
- Kelompok: **K04**
- Tema: **Pemantauan dan distribusi air bersih**
- Modul: **M1-Pemantauan** dan **M2-Distribusi**
- Implementasi utama: C++17 console (`g++`, standard library). Demo web (`web/`) hanya antarmuka uji (HTML/CSS/JS), bukan pengganti bukti algoritma C++.

## 2. Masalah
Pengelola air bersih perlu memantau kondisi ketersediaan/kualitas/ kontinuitas pasokan di beberapa titik (simulasi) dan menentukan prioritas distribusi ketika kebutuhan tidak merata. Tanpa alat bantu terstruktur, pemantauan dan alokasi sulit dilakukan secara konsisten dan transparan.

## 3. Tujuan
- Menyediakan aplikasi console untuk mencatat/mengelola 30 data sintetis titik/penerima air.
- Menghitung skor M1 (pemantauan) dan M2 (distribusi/prioritas) secara terpisah lalu skor akhir.
- Menampilkan ranking prioritas distribusi secara transparan berdasarkan formula simulasi.
- Mendemonstrasikan 6 materi wajib (sorting, searching, pointer, linked list, stack, call stack) secara terintegrasi.

## 4. Aktor
- **Operator/Petugas simulasi**: input/kelola data, jalankan perhitungan, lihat ranking, simpan/muat data.
- **Dosen/Penguji**: menjalankan program, memverifikasi algoritma, membandingkan dengan demo web.

## 5. Ruang lingkup
- Simulasi berbasis 30 record sintetis fiktif (seed default 42, reproducible).
- Perhitungan skor indikator/modul/final sesuai spesifikasi K04.
- Operasi CRUD pada linked list manual, pencarian, pengurutan, stack undo/riwayat, file handling.
- Tidak ada koneksi jaringan, database nyata, atau integrasi sensor/IoT.

## 6. Fitur inti
- Generate/load dataset sintetis 30 record.
- Tampilkan data (tabel ringkas) dan detail record.
- CRUD record (tambah/ubah/hapus) pada linked list manual.
- Hitung skor M1, M2, dan S per record VALID.
- Sorting ranking manual (descending S) dan pencarian record (ID/nama) manual.
- Stack LIFO untuk undo/riwayat aksi.
- Simpan/muat data ke/dari file (file handling).
- Laporan ringkas (jumlah VALID/INCOMPLETE/INVALID, ranking).

## 7. Non-fitur (di luar ruang lingkup)
- Bukan sistem SCADA/IoT nyata, bukan pengendali pompa/katup.
- Bukan pengujian kualitas air laboratorium; indeks kualitas sepenuhnya sintetis.
- Bukan standar kesehatan/air minum, bukan diagnosis, bukan rekomendasi klinis/agronomi, bukan bukti empiris.
- Tidak ada UI grafis native, tidak ada backend/server produksi, tidak ada database berbayar.

## 8. Kebutuhan fungsional (ringkas)
- F01: Sistem dapat menghasilkan 30 record sintetis reproducible (seed 42).
- F02: Sistem dapat menampilkan semua record beserta status data.
- F03: Sistem dapat menambah/mengubah/menghapus record melalui linked list manual.
- F04: Sistem dapat memvalidasi status `VALID`/`DATA_INCOMPLETE`/`INVALID`.
- F05: Sistem dapat menghitung skor indikator (benefit/cost/urgency) dengan normalisasi min-maks pada record VALID dalam dataset/skenario yang sama.
- F06: Sistem dapat menghitung M1, M2, dan `S = 0.50*M1 + 0.50*M2` untuk record VALID.
- F07: Sistem dapat mengurutkan ranking secara manual (Selection Sort) descending S.
- F08: Sistem dapat mencari record secara manual (Linear Search) berdasarkan ID/nama.
- F09: Sistem dapat mencatat aksi ke stack LIFO dan melakukan undo.
- F10: Sistem dapat menyimpan/memuat data ke file teks/CSV sederhana.
- F11: Sistem menolak record INVALID/INCOMPLETE masuk perhitungan/ranking dan menampilkan alasannya.

## 9. Kebutuhan nonfungsional
- Dapat dikompilasi dengan `g++ -std=c++17` (standard library saja).
- Deterministik untuk seed sama.
- Kode modular (fungsi/file terpisah), mudah diuji.
- Tidak ada secret/kredensial/data pribadi.
- Output skor ditampilkan 2 desimal; presisi internal dipertahankan.

## 10. Input — Proses — Output

| Input | Proses | Output |
|---|---|---|
| Dataset sintetis (generate seed 42) / muat file | Validasi field & rentang -> status record | Daftar 30 record + status |
| Record VALID | Normalisasi min-maks per indikator (benefit/cost/urgency) | Skor indikator 0–100 (internal presisi penuh) |
| Skor indikator + bobot | Agregasi `M = Σ(bobot/100 * skor)`; `S=0.50*M1+0.50*M2` | M1, M2, S (tampil 2 desimal) |
| Perintah menu (CRUD/cari/urut/undo/simpan) | Operasi linked list/pointer/search/sort/stack | Tabel, detail, ranking, file, log aksi |
| ID/nama kunci | Linear Search manual | Record ditemukan/tidak |

## 11. Status data (wajib)
- `VALID`: semua field yang dibutuhkan ada dan dalam rentang; boleh dihitung dan diranking.
- `DATA_INCOMPLETE`: ada field wajib kosong/tidak diketahui; **bukan 0**; tidak masuk perhitungan/ranking.
- `INVALID`: ada nilai di luar rentang/format tidak valid; tidak masuk perhitungan/ranking.
- Aturan: hanya `VALID` yang masuk normalisasi, agregasi, dan ranking akhir. INCOMPLETE/INVALID tetap ditampilkan dengan status/alasan.

## 12. Spesifikasi indikator K04 (disalin sesuai sumber; bobot tidak diubah)

**Formula skor akhir:** `S = 0.50*M1 + 0.50*M2`

### M1 — Pemantauan

| Indikator | Bobot | Satuan | Arah | Rentang/validasi | Rubrik/metode |
|---|---:|---|---|---|---|
| Volume air tersedia | 40% | liter/hari | BENEFIT | >= 0 (numerik) | Volume lebih tinggi mendapat skor lebih tinggi; interpretasikan bersama kebutuhan |
| Indeks kualitas air simulasi | 35% | skor 0–100 | BENEFIT | 0–100 | Indeks sintetis digunakan langsung; bukan hasil uji laboratorium/standar air minum |
| Kontinuitas pasokan | 25% | jam/hari | BENEFIT | 0–24 | Jam lebih tinggi mendapat skor lebih tinggi |

### M2 — Distribusi

| Indikator | Bobot | Satuan | Arah | Rentang/validasi | Rubrik/metode |
|---|---:|---|---|---|---|
| Kebutuhan air penerima | 45% | liter/hari | URGENCY | >= 0 (numerik) | Kebutuhan belum terpenuhi lebih besar mendapat skor lebih tinggi |
| Defisit kebutuhan | 30% | liter/hari | URGENCY | >= 0 (turunan: `max(0, kebutuhan - volume tersedia)`) | Defisit lebih besar mendapat skor lebih tinggi |
| Jarak distribusi | 25% | km | COST | >= 0 (numerik) | Jarak lebih pendek mendapat skor lebih tinggi |

**Catatan domain khusus:** Indeks kualitas air sepenuhnya sintetis dan bukan parameter kesehatan, hasil laboratorium, atau standar air minum. Sistem hanya simulasi alokasi/distribusi.

**Agregasi:** untuk setiap modul, `M = Σ((bobot indikator/100) × skor indikator 0–100)`. Jumlah bobot indikator per modul harus tepat 100% (M1: 40+35+25=100; M2: 45+30+25=100). Formula akhir diterapkan setelah modul valid.

## 13. Aturan konversi skor numerik
- BENEFIT: `score = 100 * (x - min) / (max - min)`.
- COST: `score = 100 * (max - x) / (max - min)`.
- URGENCY: diperlakukan seperti BENEFIT untuk tingkat urgensi (nilai lebih besar = prioritas lebih tinggi).
- Jika `max == min`, skor = 50 untuk seluruh record indikator tersebut (dijelaskan di output/log).
- Ordinal urgency level 0–4: 0,25,50,75,100. Ordinal cost level 0–4: 100,75,50,25,0 (jika dipakai; indikator K04 saat ini numerik).
- Normalisasi min–maks dilakukan di antara 30 record dalam satu dataset dan satu skenario yang sama. Jangan bandingkan skor lintas kelompok seolah-olah skala mentahnya identik.
- Kategori (jika digunakan) memakai rubrik eksplisit; kategori belum didefinisikan = asumsi yang harus disetujui sebelum simulasi, bukan diberi angka diam-diam.

## 14. Pemetaan 6 materi RPS ke fungsi aplikasi

| Materi RPS | Wujud nyata di aplikasi K04 | Lokasi fungsi (rencana) |
|---|---|---|
| Sorting manual (Selection Sort) | Urutkan ranking record VALID berdasarkan S descending; opsi urut indikator lain | `sortByScoreDesc()` / modul sort |
| Searching manual (Linear Search) | Cari record berdasarkan `id` atau nama titik/penerima | `searchById()`, `searchByName()` |
| Pointer | Navigasi node linked list, pointer ke record aktif, passing by pointer/reference untuk update | parameter fungsi & traversal node |
| Linked List manual | Struktur data utama penyimpan 30 record (node + next), CRUD dinamis | `struct Node { Record data; Node* next; }` + insert/delete/update |
| Stack LIFO manual | Riwayat aksi (tambah/ubah/hapus) untuk undo; push saat aksi, pop saat undo | `struct ActionStack` array/manual + `push/pop/isEmpty` |
| Call Stack (fungsi bertingkat) | `main()->menu()->hitungSkor()->hitungM1()/hitungM2()->normalisasi()`; jejak pemanggilan terdokumentasi | rantai fungsi perhitungan & menu |

## 15. Risiko
- Salah normalisasi (membulatkan sebelum agregasi / pakai min-maks termasuk INVALID) -> skor bias.
- Data INCOMPLETE diperlakukan 0 -> ranking keliru.
- Kebocoran memori pointer/linked list.
- Stack overflow logika undo (undo saat kosong).
- Inkonsistensi hasil web demo vs C++.
- Kendala kuota Big Pickle/Codespaces (risiko biaya) -> FULL STOP.

## 16. Batasan
- C++17 standard library saja; tanpa library eksternal.
- Tepat 30 record sintetis, seed 42.
- Tidak ada data nyata/identitas pribadi.
- Tidak ada tindakan berbiaya; tidak ada commit/push tanpa izin eksplisit.
- Kategori/ambang tambahan tidak ditambah tanpa asumsi yang disetujui.

## 17. Acceptance criteria tahap 01 (spesifikasi)
- [x] `PROJECT_SPEC.md` ada dan memuat masalah, tujuan, aktor, ruang lingkup, fitur/non-fitur, kebutuhan fungsional/nonfungsional, IPO, status data, risiko, batasan, acceptance criteria.
- [x] Definisi indikator K04 (satuan, bobot, arah, formula, catatan khusus) disalin lengkap; bobot tidak diubah (M1 40/35/25, M2 45/30/25, S=0.50M1+0.50M2).
- [x] Pemetaan 6 materi RPS ke fungsi nyata ada.
- [x] Status `VALID`/`DATA_INCOMPLETE`/`INVALID` didefinisikan; hanya VALID dihitung/diranking.
- [x] `AGENTS.md` dan `PROGRESS.md` ada.
- [x] Tidak ada coding fitur aplikasi pada tahap ini.

## 18. Sumber yang digunakan (tahap 01)
- `/workspaces/feim/00_README.md` (aturan umum UAS).
- `/workspaces/feim/01_analisis_spesifikasi.md` (spesifikasi K04).
- `/workspaces/feim/AGENTS.md` (aturan workspace, sudah ada).
- Catatan: tidak ditemukan workbook/data dictionary terpisah di workspace; definisi indikator diambil dari spesifikasi K04 di prompt 01.
