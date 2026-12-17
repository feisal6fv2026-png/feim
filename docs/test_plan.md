# Test Plan — Tahap 10 (K04)

Tanggal: 2026-12-16. Compiler: `g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0`. Jumlah kasus: 17 `PASS`, 1 `NOT RUN`.
Eksekusi: `cd /workspaces/feim && bash tests/run_stage10.sh 2>&1`.
Status: `PASS` hanya jika perintah benar-benar dijalankan dan EXIT:0 dengan bukti di `docs/test_log_stage10.txt`.

| ID | Tujuan | Prasyarat | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|---|
| T01 | Clean build C++17 dengan warning aktif | `g++` tersedia; source lengkap | `g++ -std=c++17 -Wall -Wextra -pedantic` untuk generator, aplikasi, 8 test; ulang dengan sanitizer | Semua kompilasi EXIT:0, tanpa warning/error | 19 kompilasi EXIT:0; grep log tidak menemukan `warning:`/`error:` | PASS |
| T02 | Larangan API bawaan yang menggantikan algoritma manual | File `.h`/`.cpp` di `src`, `tests`, `tools` | Cari `std::sort`, `std::find`, `std::list`, `std::stack` | Tidak ada kecocokan | `EXIT:0 (tidak ada std::sort/std::find/std::list/std::stack)` | PASS |
| T03 | Reproducibility dataset seed 42 | `data/dataset_synthetic.csv` ada | Jalankan ulang `tools/generate_data.cpp`; bandingkan SHA-256 sebelum/sesudah | SHA-256 identik | `0f3cb6303a9958aa6a2af3a61938d197baa75a9823e70ca8f096b4276673473a` sebelum = sesudah | PASS |
| T04 | Struktur dan metadata dataset | CSV tersedia | `tests/test_dataset.cpp` | 30 baris data + header, semua `VALID`, `SYNTHETIC`, seed 42 | `[PASS] dataset: 30 rows, header/VALID/SYNTHETIC/seed=42` | PASS |
| T05 | ID unik dan rentang nilai | CSV tersedia | `tests/test_dataset.cpp` | 30 ID `K04-01`..`K04-30`; semua indikator dalam rentang | `[PASS] dataset: 30 ID unik K04-01..K04-30 dan semua dalam rentang` | PASS |
| T06 | Edge case dan relasi sintetis | CSV tersedia | `tests/test_dataset.cpp` | Baris batas (0/24, defisit 0/besar, jarak min/max), pasangan tie, defisit turunan | `[PASS] dataset: edge rows, tie pair, defisit turunan, variasi sintetis` | PASS |
| T07 | Pointer/linked list manual + CRUD + validasi CSV | Source tahap 04 | `tests/test_linked_list.cpp` | Kosong, 1 node, banyak node, duplikat, tidak ditemukan, baris/ID CSV rusak ditolak tanpa partial load | `ALL TESTS PASSED` | PASS |
| T08 | Selection Sort dan Linear Search manual + call stack | Source tahap 05 | `tests/test_algorithms.cpp` | Kosong, single, reverse, tie, search ID/nama found/not-found, CSV 30 | `ALL TESTS PASSED` | PASS |
| T09 | Konversi dan agregasi M1 | Source tahap 06 | `tests/test_m1.cpp` | BENEFIT min/max/tengah, max==min=>50, bobot 40/35/25, presisi internal, INVALID/incomplete dikecualikan | `ALL M1 TESTS PASSED` | PASS |
| T10 | Konversi dan agregasi M2 | Source tahap 07 | `tests/test_m2.cpp` | Defisit `max(0,kebutuhan-volume)`, URGENCY, COST, max==min=>50, bobot 45/30/25, INVALID/incomplete dikecualikan | `ALL M2 TESTS PASSED` | PASS |
| T11 | Formula akhir dan tie-break | M1/M2 tersedia | `tests/test_formula.cpp` | `S=0.50M1+0.50M2`, contoh 66.75/65.00=>65.875=>65.88, tie S/M1/ID, 30 record 0..100 | `ALL FORMULA TESTS PASSED` | PASS |
| T12 | Stack LIFO manual | Source tahap 09 | `tests/test_stack_filehandling.cpp` | push/pop/peek/isEmpty, urutan LIFO, overflow kapasitas tetap | `[PASS] stack LIFO push/pop/peek/isEmpty`, `[PASS] stack overflow check (kapasitas tetap)` | PASS |
| T13 | Save/load CSV dan laporan | Source tahap 09 | `tests/test_stack_filehandling.cpp` | Round-trip escaping kutip/koma + presisi, load transaksional, laporan + alasan non-VALID | `[PASS] save/load CSV round-trip + escaping + presisi Angka`, `[PASS] load transaksional...`, `[PASS] laporan ranking...` | PASS |
| T14 | Integrasi menu/E2E | Aplikasi ter-build | `printf '1\n\n6\n7\n8\n1\nK04-01\n9\n1\n9\n2\n10\n/tmp/k04_t10_saved.csv\n11\n/tmp/k04_t10_report.csv\n0\n'` | Muat 30, hitung, ranking, search, riwayat/undo kosong, simpan CSV dan laporan | EXIT:0; saved 3389 byte, report 1577 byte | PASS |
| T15 | Input invalid, kosong, dan EOF aman | Aplikasi ter-build | `printf 'abc\n\n99\n2\n'` dan `printf '1\n'` | Tidak crash/infinite loop; pesan validasi; EOF keluar aman | `Input kosong.`, `Pilihan menu tidak valid.`, `EOF terdeteksi. Keluar aman.` | PASS |
| T16 | Sanitizer pada unit test | Build ASan+UBSan | Jalankan 8 test dengan `ASAN_OPTIONS=detect_leaks=1:halt_on_error=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1` | Semua EXIT:0; tidak ada runtime error/leak | 8/8 EXIT:0; tidak ada `runtime error`/AddressSanitizer/LeakSanitizer | PASS |
| T17 | Sanitizer pada aplikasi interaktif | Build ASan+UBSan | Menu muat/tambah/ubah/hapus/undo/simpan dengan input valid dan invalid | EXIT:0; tidak ada runtime error/leak | `== APP E2E SANITIZED ==` EXIT:0 tanpa temuan | PASS |
| T18 | Parity web vs C++17 | Folder `web/` harus ada | Test vector M1/M2/S/ranking/search/status di browser | Perbandingan dicatat di `TEST_PARITY.md` | `web/` tidak ada; tidak dijalankan pada tahap 10 | NOT RUN |

Catatan: T18 bukan kegagalan implementasi; parity web merupakan bagian Tahap 12 bila `web/` sudah dibuat. Tidak ada status PASS tanpa bukti eksekusi.
