# K04 — Pemantauan dan Distribusi Air Bersih (Simulasi UAS)

Aplikasi console **C++17** untuk simulasi pemantauan dan prioritas distribusi air bersih berbasis 30 data sintetis. Termasuk demo web statis (`web/`/`docs/`) untuk uji antarmuka.

> **Batasan penting:** ini simulasi data sintetis/fiktif (seed 42), bukan sistem operasional nyata, bukan hasil lab, bukan standar air minum, dan bukan rekomendasi profesional. Demo web adalah HTML/CSS/JS statis (bukan eksekusi binary C++).

## Fitur
- Load dataset sintetis 30 record (`data/dataset_synthetic.csv`) secara transaksional.
- Tampil/CRUD record (linked list manual + pointer).
- Validasi status: `VALID`, `DATA_INCOMPLETE`, `INVALID` (hanya VALID dihitung/ranking).
- Hitung M1, M2, S (`S = 0.50*M1 + 0.50*M2`), tampil 2 desimal (presisi internal tidak dibulatkan).
- Ranking Selection Sort manual (S desc, M1 desc, ID asc).
- Pencarian Linear Search manual (ID/nama).
- Stack LIFO manual untuk riwayat/undo aksi.
- Simpan CSV dan simpan laporan ranking (termasuk alasan non-VALID).
- Demo web statis: lihat data, CRUD sementara, hitung/ranking/cari, status invalid/incomplete.

## Kebutuhan
- Linux/Codespaces, `g++` (C++17), standard library saja.
- Tidak perlu dependency eksternal/berbayar.

## Build & Run (C++17, Codespaces)
```bash
# build aplikasi
g++ -std=c++17 -Wall -Wextra -pedantic -I. src/main.cpp src/algorithms.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/io.cpp -o k04_app

# jalankan
./k04_app
```
Menu utama (1-11, 0 keluar): muat CSV, tampil, tambah/ubah/hapus, hitung skor, ranking, cari ID/nama, riwayat/undo, simpan CSV, simpan laporan.

## Generator Dataset (reproducible)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data
./generate_data
# output: data/dataset_synthetic.csv (30 record, seed 42)
```

## Pengujian
```bash
# uji tahap 10 (build + test + ASan/UBSan + E2E + input invalid/EOF)
bash tests/run_stage10.sh
```
Hasil aktual tahap 10: `ALL STAGE 10 CHECKS PASSED` (lihat `docs/test_report.md`, `docs/test_log_stage10.txt`).

## Struktur Folder
```text
.
├── src/                 # source C++17 (main, algorithms, linked_list, stack, io, utils)
├── tests/               # test C++ + run_stage10.sh
├── tools/generate_data.cpp
├── data/dataset_synthetic.csv
├── docs/                # desain, metode, test, validasi, laporan teknis; juga salinan web untuk Pages
├── web/                 # demo web statis (sumber)
├── PROJECT_SPEC.md
├── PROGRESS.md
├── TEST_PARITY.md
└── WEB_DEMO_URL.txt
```

## Cara Pakai Dataset
- Default load: `data/dataset_synthetic.csv` (menu 1, Enter).
- Format 10 kolom: `id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed`.
- Record bermasalah (baris rusak/duplikat/kolom tidak 10) ditolak; load transaksional (data aktif tidak diganti saat gagal).

## Demo Web (GitHub Pages)
- Sumber: `web/` ; salinan publikasi: `docs/` (untuk konfigurasi Pages `main` / `docs`).
- URL: lihat `WEB_DEMO_URL.txt` (hanya diisi jika sudah diverifikasi aktif tanpa login).
- Batasan: browser tidak menjalankan C++ binary; logic JS mencerminkan C++ dan dicek parity pada `TEST_PARITY.md`.
- Cara dosen mencoba: buka URL (atau buka `web/index.html` lokal), klik **Hitung Skor**, lihat Ranking, coba Cari (ID/Nama), tambah/ubah/hapus record dan lihat status `DATA_INCOMPLETE`/`INVALID`.

## Troubleshooting
- `gagal membuka file`: pastikan path CSV benar (jalankan dari root repo).
- Input menu bukan angka/EOF: aplikasi menolak dan keluar aman.
- `Skor belum dihitung`: jalankan menu 6 sebelum ranking/laporan.
- Undo saat riwayat kosong: aman, skor/laporan tidak rusak.
- Deploy Pages tidak aktif: jangan mengarang URL; catat status di `WEB_DEMO_URL.txt`/`PROGRESS.md`.

## Keamanan & Batasan
- Tidak ada token/password/API key/secret di repo. Jangan commit data pribadi.
- Tidak ada `std::sort/std::find/std::list/std::stack` untuk menggantikan algoritma manual.
- Full online/free-tier only; jika Big Pickle/Codespaces limit/berbiaya: FULL STOP (lihat `AGENTS.md`).
