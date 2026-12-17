# Laporan Teknis — K04 Pemantauan dan Distribusi Air Bersih

## 1. Masalah
Pengelola air bersih perlu memantau kondisi titik penerima (volume, kualitas simulasi, kontinuitas) dan menentukan prioritas distribusi ketika kebutuhan tidak merata. Diperlukan alat simulasi yang transparan, reproducible, dan mudah diaudit.

## 2. Kebutuhan
- Aplikasi console C++17 (g++, standard library) yang dapat dijalankan di Codespaces.
- 30 data sintetis fiktif (seed 42), reproducible.
- 6 materi RPS terintegrasi: sorting manual, searching manual, pointer, linked list manual, stack LIFO manual, call stack.
- Validasi status `VALID`/`DATA_INCOMPLETE`/`INVALID`; hanya VALID dihitung/ranking.
- Demo web statis untuk uji (bukan pengganti C++).

## 3. Desain IPO
- Input: CSV dataset (30 record) / input menu CRUD.
- Proses: validasi -> normalisasi min-max (VALID) -> hitung M1/M2/S -> ranking (Selection Sort) / pencarian (Linear Search) / undo (stack) / simpan-muat file.
- Output: tabel data, ranking, hasil cari, file CSV/laporan, pesan status.
Detail: `docs/design.md`.

## 4. Struktur Data
- `Candidate` (struct) menyimpan field data + skor.
- `Node` singly linked list manual (`next` pointer) sebagai penyimpanan utama.
- `ActionStack` array tetap (LIFO) untuk undo ADD/UPDATE/DELETE.
- Array sementara untuk ranking (`collectValidToArray`) lalu Selection Sort.

## 5. Formula
- Normalisasi: BENEFIT `100*(x-min)/(max-min)`, COST `100*(max-x)/(max-min)`, URGENCY diperlakukan sebagai BENEFIT. Jika `max==min` => 50.
- M1 (BENEFIT): `0.40*scoreVolume + 0.35*scoreKualitas + 0.25*scoreKontinuitas`.
- Defisit: `max(0, kebutuhan - volumeTersedia)`.
- M2: `0.45*scoreKebutuhan + 0.30*scoreDefisit + 0.25*scoreJarak`.
- Final: `S = 0.50*M1 + 0.50*M2`.
- Presisi internal dipertahankan; tampilan 2 desimal.

## 6. Generator Data
`tools/generate_data.cpp` (C++17, mt19937 seed 42) menghasilkan 30 record fiktif dengan edge case terkontrol (batas 0/24, defisit 0/besar, jarak min/max, tie pair). Output: `data/dataset_synthetic.csv`.

## 7. Enam Materi RPS
| Materi | Bukti implementasi |
|---|---|
| Sorting manual | `selectionSortRanking()` Selection Sort, swap seluruh `Candidate` (`src/algorithms.cpp`) |
| Searching manual | `linearSearchById/linearSearchByNama()` (`src/algorithms.cpp`) |
| Pointer | `Node*`, traversal, parameter `Node*&`, delete node (`src/linked_list.cpp`, `src/main.cpp`) |
| Linked list manual | `struct Node{Candidate; Node* next;}` + insert/delete/update/clear (`src/linked_list.*`) |
| Stack LIFO manual | `ActionStack` array + push/pop/peek, undo (`src/stack.*`, menu 9) |
| Call stack | rantai `main -> menu/doCalc -> calculateScores -> calculateM1/M2 -> normalizeScore` (fungsi bertingkat) |

## 8. Implementasi
- Modul: `candidate.h`, `linked_list.*`, `algorithms.*`, `utils.*` (CSV/validasi), `stack.*`, `io.*`, `main.cpp`.
- Menu console menangani input aman (angka/kosong/EOF) dan kasus list kosong.

## 9. Pengujian
- Tahap 10: clean build C++17 `-Wall -Wextra -pedantic`, 8 test fungsional + 8 ASan/UBSan, E2E menu, input invalid/EOF, reproducibility dataset. **PASS** (lihat `docs/test_report.md`).
- Parity C++ vs JS: 5 vektor + status + ranking + search **PASS** (`TEST_PARITY.md`); uji browser manual **NOT RUN**.

## 10. Validasi & Sensitivitas
- Validasi data 30 record: PASS (rentang/status/unik/seed). Statistik deskriptif dan verifikasi manual K04-01/K04-04/K04-07-08 cocok.
- Sensitivitas bobot S1-S4 (WHAT-IF, bobot baseline tidak diubah): peringkat berubah saat bobot M2/M1 didominasi. Detail: `docs/validation_sensitivity.md`.

## 11. Keterbatasan
- Data sintetis/simulasi; bukan bukti empiris/kausalitas/kebijakan/standar air minum/lab.
- Demo web tidak menjalankan binary C++; hanya cermin logika.
- Tidak ada persistensi database/konkurensi/multi-user.
- Publikasi GitHub Pages diblokir sampai persetujuan eksplisit & verifikasi URL.
