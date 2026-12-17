# Laporan Pengujian — Tahap 10 (K04)

## Ringkasan

| Item | Hasil aktual |
|---|---|
| Tanggal eksekusi | 2026-12-16 |
| Compiler | `g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0` |
| Standar | C++17, `-Wall -Wextra -pedantic` |
| Perintah utama | `cd /workspaces/feim && bash tests/run_stage10.sh 2>&1` |
| Exit script | `ALL STAGE 10 CHECKS PASSED`, `EXIT:0` |
| Build | 10 kompilasi non-sanitizer + 9 kompilasi sanitizer, semua `EXIT:0` |
| Unit/regresi | 8 file test non-sanitizer + 8 file test ASan/UBSan, semua `EXIT:0` |
| Warning/error | Tidak ada `warning:`, `error:`, `runtime error:`, `ERROR: AddressSanitizer`, atau `LeakSanitizer` di log |
| Parity web | `NOT RUN` karena `web/` belum ada; dijadwalkan pada Tahap 12 |

Status akhir tahap: **PASS** untuk pengujian C++17 console. Tidak ada klaim PASS untuk parity web.

## Cakupan

- CRUD, pointer, linked list manual, duplikat, tidak ditemukan, delete awal/tengah/akhir, dan load CSV transaksional di `test_linked_list.cpp`.
- Selection Sort manual, Linear Search manual, dan pemanggilan fungsi bertingkat (call stack runtime) di `test_algorithms.cpp`.
- M1: BENEFIT, min/max, `max==min=>50`, batas 0/24 dan 0/100, bobot 40/35/25, presisi internal, `INVALID`/`DATA_INCOMPLETE` dikecualikan di `test_m1.cpp`.
- M2: defisit `max(0,kebutuhan-volume)`, URGENCY, COST jarak, bobot 45/30/25, batas/ekstrem, pembagian nol aman, presisi internal di `test_m2.cpp`.
- Dataset 30 record: header, status `VALID`, `SYNTHETIC`, seed 42, ID unik `K04-01`..`K04-30`, rentang, baris batas, pasangan tie, dan relasi defisit di `test_dataset.cpp`.
- Formula akhir: `S=0.50M1+0.50M2`, contoh `M1=66.75`, `M2=65.00`, `S=65.875` ditampilkan `65.88`, tie-break `S desc -> M1 desc -> ID asc`, dan rentang skor 0..100 di `test_formula.cpp`.
- Stack LIFO manual, overflow, save/load CSV dengan escaping, presisi, duplikat ditolak, laporan ranking + alasan non-VALID di `test_stack_filehandling.cpp`.
- E2E menu: muat 30 record, hitung skor, ranking, search ID, riwayat, undo kosong, simpan CSV, simpan laporan, keluar aman.
- Edge input: bukan angka, kosong, menu di luar rentang, dan EOF.
- Reproducibility: generator dijalankan ulang dengan seed 42; SHA-256 CSV sebelum/sesudah identik.

## Temuan dan perbaikan

1. Defect ditemukan saat E2E: undo pada riwayat kosong masih mengubah `scoresReady=false`, sehingga menu 11 menolak penyimpanan laporan (`Skor belum dihitung`).
2. Perbaikan tanpa mengubah formula: `doUndo` di `src/main.cpp` diubah menjadi `bool`; `scoresReady` hanya diubah jika undo benar-benar terjadi.
3. Regresi setelah perbaikan: E2E non-sanitizer dan sanitizer `EXIT:0`; laporan tersimpan 1577 byte.
4. `tests/run_stage10.sh` awalnya salah mendeteksi string larangan di file script sendiri; pemeriksaan API dibatasi pada `*.cpp`/`*.h`.
5. `tests/test_formula.cpp` awalnya gagal kompilasi karena `LoadResult` ada di `src/utils.h`; include ditambahkan, lalu build `EXIT:0`.

## Bukti ringkas

- Source API: `EXIT:0 (tidak ada std::sort/std::find/std::list/std::stack)`.
- Reproducibility: SHA-256 `0f3cb6303a9958aa6a2af3a61938d197baa75a9823e70ca8f096b4276673473a` sebelum = sesudah.
- Non-sanitizer: `test_linked_list`, `test_algorithms`, `test_m1`, `test_m2`, `test_dataset`, `test_formula`, `test_stack_filehandling`, `test_integration` — semua `EXIT:0`.
- Sanitizer: delapan test yang sama dengan `-fsanitize=address,undefined -fno-omit-frame-pointer -g` — semua `EXIT:0`.
- E2E non-sanitizer: `saved=3389 bytes`, `report=1577 bytes`.
- E2E sanitizer: `EXIT:0`, tanpa temuan ASan/UBSan.
- Log eksekusi ringkas: `docs/test_log_stage10.txt`.
- Rincian test plan: `docs/test_plan.md`.

## File dibuat/diubah

- Dibuat: `tests/test_dataset.cpp`, `tests/test_formula.cpp`, `tests/run_stage10.sh`, `docs/test_plan.md`, `docs/test_report.md`, `docs/test_log_stage10.txt`.
- Diubah: `src/main.cpp` (perbaikan defect undo), `PROGRESS.md`.
- Tidak diubah: formula/bobot/rubrik, dataset (regenerasi menghasilkan hash identik).
- Tidak ada commit, push, atau publikasi pada tahap ini.

## Masalah belum selesai

- `TEST_PARITY.md` dan pengujian browser belum dibuat karena `web/` belum ada; status `NOT RUN`, bukan PASS/FAIL. Ini menjadi bagian Tahap 12.
- Tidak ada blocker lain untuk tahap 10.
