# PROGRESS.md — K04 Pemantauan dan Distribusi Air Bersih

> Bukti aktual per tahap. Status: `TODO` | `IN_PROGRESS` | `PASS` | `FAIL` | `NOT RUN` | `BLOCKED` | `PUBLISH_BLOCKED` | `DEPLOY_BLOCKED`

| # | Tahap | Status | Bukti ringkas | Catatan |
|---|---|---|---|---|
| 01 | Analisis kebutuhan & spesifikasi | PASS | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md` dibuat; sumber: 00_README.md + 01_analisis_spesifikasi.md; `find` cek sumber data | Tidak ada workbook eksternal di repo; indikator disalin dari spesifikasi K04 (prompt 01). Tidak ada coding/build/test (sesuai tahap). |
| 02 | Desain IPO & flowchart | PASS | `docs/design.md` dibuat (IPO umum+M1+M2, struktur Candidate/Node/Stack, pointer+linked list, pseudocode, Mermaid, kompleksitas, aturan ranking) | Tidak ada source code aplikasi; build/test: NOT RUN (tahap desain). |
| 03 | Generator 30 data sintetis (C++17) | PASS | `tools/generate_data.cpp`, `data/dataset_synthetic.csv` (30 baris data), `docs/data_dictionary.md`; compile+run OK; validasi 30 unik/VALID/rentang OK | Seed 42; edge case deterministik; defisit nol=10/positif=20. |
| 04 | Pointer, linked list manual, CRUD | PASS | `src/candidate.h`,`src/linked_list.h/.cpp`,`src/utils.h/.cpp`,`tests/test_linked_list.cpp`,`docs/linked_list_notes.md`; build+run test PASS (kosong/1/banyak/duplikat/tidak ditemukan/delete awal-tengah-akhir/load CSV 30/bad line/dup CSV) | CRUD mengikuti spesifikasi K04 (prompt user menyebut K02, tapi repo/proyek K04). |
| 05 | Sort/search manual + call stack | PASS | `src/algorithms.h/.cpp`, `tests/test_algorithms.cpp`, `docs/algorithm_notes.md`; kompilasi+run uji PASS (empty/single/reverse/tie/search/CSV 30) | Tie-break sesuai prompt 05: S desc -> M1 desc -> ID asc (catatan: beda dari desain 02 yang pakai M2/defisit). |
| 06 | Implementasi M1 | PASS | `src/algorithms.h/.cpp` (fungsi M1 terpisah), `tests/test_m1.cpp`, `docs/m1_method.md`; compile+run test M1 PASS; regresi `tests/test_algorithms.cpp` PASS | Bobot M1 40/35/25; normalisasi BENEFIT min-max pada VALID; max==min=>50; INVALID/DATA_INCOMPLETE tidak dihitung. |
| 07 | Implementasi M2 | PASS | `src/algorithms.h/.cpp` (fungsi M2 terpisah + `hitungDefisit`), `tests/test_m2.cpp`, `docs/m2_method.md`; compile+run test M2 PASS; regresi M1+algorithms PASS | Bobot M2 45/30/25 (K04). URGENCY=benefit, jarak=COST, max==min=>50, defisit=max(0,kebutuhan-volume), INVALID/DATA_INCOMPLETE tidak dihitung. |
| 08 | Integrasi menu + ranking | PASS | `src/main.cpp`, `src/io.h/.cpp`, `src/stack.h/.cpp`, `tests/test_integration.cpp`; build aplikasi + test integrations PASS; regresi 04/05/06/07 PASS; uji menu E2E 30 record + input invalid/EOF | S=0.50M1+0.50M2; hanya VALID ranking; CRUD+search+stack LIFO+simpan/muat; input aman. |
| 09 | Stack LIFO + file handling | PASS | `src/stack.h/.cpp` (push/pop/peek/isEmpty/isFull/stackSize), `src/utils.cpp` (CSV parser aman + transactional load), `src/io.h/.cpp` (save CSV escaping + laporan), `src/main.cpp` (menu 11 laporan), `tests/test_stack_filehandling.cpp`; build+run test PASS; regresi 04-08 PASS; E2E menu muat/hitung/simpan/laporan PASS | Stack manual tanpa `std::stack`; CSV escaping kutip/koma, presisi 10 desimal saat simpan, load gagal tidak mengganti data aktif; laporan ranking + alasan non-VALID. |
| 10 | Pengujian | PASS | `docs/test_plan.md`, `docs/test_report.md`, `docs/test_log_stage10.txt`, `tests/test_dataset.cpp`, `tests/test_formula.cpp`, `tests/run_stage10.sh`; clean build C++17 `-Wall -Wextra -pedantic` + ASan/UBSan EXIT:0; 8 test normal + 8 test sanitizer EXIT:0; E2E saved 3389 byte/report 1577 byte | 17 PASS, 1 NOT RUN (parity web karena `web/` belum ada); defect undo-kosong diperbaiki di `src/main.cpp` tanpa mengubah formula. |
| 11 | Validasi & sensitivitas | PASS | `docs/validation_sensitivity.md` (validasi data, statistik, cek minmax/max==min/pembagian nol/outlier/unit, verifikasi manual contoh K04-01/K04-04/K04-07-08 + aturan max==min/non-VALID, sensitivitas bobot S1–S4) | Hanya skenario WHAT-IF; bobot baseline tidak diubah. Tidak ada klaim validitas empiris. |
| 12 | Dokumentasi, demo web, audit/publikasi | PASS (publikasi: PUBLISH_BLOCKED) | README.md, docs/laporan_teknis.md, docs/demo_guide.md, docs/rps_mapping.md, docs/audit_report.md, web/ + docs/ (copy), TEST_PARITY.md, WEB_DEMO_URL.txt; build/test tahap 10 rerun PASS; audit STL/secret PASS | URL Pages NOT VERIFIED; tidak ada push/publikasi tanpa izin eksplisit |

## Log Tahap 01
- Tanggal: 2026-12-16
- Aksi: Membaca `00_README.md`, `01_analisis_spesifikasi.md`, `AGENTS.md` workspace; memeriksa file yang ada.
- Temuan: `PROJECT_SPEC.md`, `AGENTS.md` (file proyek), `PROGRESS.md` belum ada; dibuat pada tahap ini. Tidak ada workbook/data dictionary eksternal di workspace selain 00–12 prompt.
- Perintah/bukti: `ls -la`, `sed` baca prompt, `find` cek sumber data (lihat laporan).
- Hasil: Dokumen spesifikasi disusun dari spesifikasi K04 di prompt (sumber yang tersedia). Belum ada build/test (tahap ini tidak coding).
- Kendala: Tidak ditemukan dokumen workbook/data dictionary terpisah dalam repo; definisi indikator disalin dari spesifikasi K04 yang tertulis di `01_analisis_spesifikasi.md` (sesuai instruksi prompt).

## Status FULL STOP
- Tidak terjadi. Big Pickle tersedia (sesi aktif).

## Log Tahap 03
- Tanggal: 2026-12-16
- Aksi: buat `tools/generate_data.cpp` (C++17, mt19937 seed 42), generate `data/dataset_synthetic.csv`, buat `docs/data_dictionary.md`.
- Perintah: `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o /tmp/generate_data` (EXIT:0); `/tmp/generate_data` => `Generated 30 records to data/dataset_synthetic.csv (seed=42)` (EXIT:0).
- Validasi: `lines_total=31` (1 header+30 data), `data_rows=30`, `unique_ids=30`, `invalid_status=0`, semua nilai dalam rentang (cek Python). PASS.
- Catatan: 30 record utama VALID; edge case (batas 0/24, defisit 0/besar, jarak min/max, 2 record identik untuk tie) disisipkan deterministik; tidak ada data kosong disamarkan sebagai 0.

## Log Tahap 04
- Tanggal: 2026-12-16
- Aksi: implementasi `Candidate`/`Node` singly linked list manual + CRUD + loader CSV validasi per baris; buat test skenario.
- File: `src/candidate.h`, `src/linked_list.h`, `src/linked_list.cpp`, `src/utils.h`, `src/utils.cpp`, `tests/test_linked_list.cpp`, `docs/linked_list_notes.md`.
- Perintah: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_linked_list.cpp src/linked_list.cpp src/utils.cpp -o /tmp/test_linked_list` (EXIT:0). `/tmp/test_linked_list` (EXIT:0, ALL TESTS PASSED).
- Bukti skenario PASS: list kosong, 1 node insert/update/delete, banyak node delete awal/tengah/akhir/hapus semua, duplikat ID terdeteksi, ID tidak ditemukan, load CSV 30 row valid, bad CSV line ditolak tanpa partial load, duplicate ID CSV ditolak.
- Catatan: Prompt tahap 04 menyebut "K02" pada butir CRUD; implementasi disesuaikan ke spesifikasi K04 proyek ini.

## Log Tahap 05
- Tanggal: 2026-12-16
- Aksi: Selection Sort manual (swap seluruh Candidate), Linear Search manual (ID & nama), alur call stack `buildRanking -> calculateScores -> calculateM1/M2 -> normalizeScore`, dokumentasi.
- File: `src/algorithms.h`, `src/algorithms.cpp`, `tests/test_algorithms.cpp`, `docs/algorithm_notes.md`.
- Perintah: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_algorithms.cpp src/algorithms.cpp src/linked_list.cpp src/utils.cpp -o /tmp/test_algorithms2` (EXIT:0). `/tmp/test_algorithms2` (EXIT:0, ALL TESTS PASSED).
- Skenario PASS: kosong, satu elemen (max==min=>50), urutan terbalik terurut desc, tie-break S->M1->ID, search found/not-found (ID & nama), CSV 30 record terurut + search.
- Catatan: Tie-break mengikuti instruksi tahap 05 (S desc, M1 desc, ID asc), bukan desain 02 (M2/defisit). Tidak ada struktur `CallStack` palsu; call stack = frame fungsi nyata C++.

## Log Tahap 06
- Tanggal: 2026-12-16
- Aksi: Implementasi M1 sesuai spesifikasi K04; memisahkan fungsi konversi per indikator + agregasi M1; menambah unit test M1 dan dokumentasi metode.
- File: `src/algorithms.h`, `src/algorithms.cpp`, `tests/test_m1.cpp`, `docs/m1_method.md`, `PROGRESS.md`.
- Perintah: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_m1.cpp src/algorithms.cpp src/linked_list.cpp src/utils.cpp -o /tmp/test_m1` (EXIT:0). `/tmp/test_m1` (EXIT:0, ALL M1 TESTS PASSED).
- Regresi: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_algorithms.cpp src/algorithms.cpp src/linked_list.cpp src/utils.cpp -o /tmp/test_algorithms3` (EXIT:0). `/tmp/test_algorithms3` (EXIT:0, ALL TESTS PASSED).
- Bukti skenario M1 PASS: min/max/tengah BENEFIT, max==min=>50, batas 0/24 & 0/100, contoh hitung manual (M1=66.75), DATA_INCOMPLETE/INVALID tidak dihitung, field wajib kosong => DATA_INCOMPLETE, presisi internal tidak dibulatkan, total bobot 100%.
- Kendala: tidak ada.

## Log Tahap 07
- Tanggal: 2026-12-16
- Aksi: Implementasi M2 sesuai spesifikasi K04; fungsi konversi M2 terpisah + turunan defisit; tambah unit test M2 dan dokumentasi metode.
- File: `src/algorithms.h`, `src/algorithms.cpp`, `tests/test_m2.cpp`, `docs/m2_method.md`, `PROGRESS.md`.
- Perintah: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_m2.cpp src/algorithms.cpp src/linked_list.cpp src/utils.cpp -o /tmp/test_m2` (EXIT:0). `/tmp/test_m2` (EXIT:0, ALL M2 TESTS PASSED).
- Regresi: `/tmp/test_m1` (EXIT:0, ALL M1 TESTS PASSED); `/tmp/test_algorithms3` (EXIT:0, ALL TESTS PASSED).
- Bukti skenario M2 PASS: defisit turunan max(0,kebutuhan-volume), URGENCY=benefit, jarak COST, max==min=>50, batas/nilai ekstrem sah, contoh manual M2=65.00, invalid/incomplete tidak dihitung, field kosong=>DATA_INCOMPLETE, aman pembagian nol, presisi internal, bobot 45/30/25=100%.
- Kendala: permintaan user menyebut "K02 dan bobot M2 40%/35%/25%"; implementasi mengikuti spesifikasi proyek K04 (PROJECT_SPEC/prompt 07) dengan bobot 45/30/25. Tidak ada perubahan bobot.

## Log Tahap 08
- Tanggal: 2026-12-16
- Aksi: Integrasi aplikasi console: linked list + CRUD + M1/M2 + skor akhir S=0.50M1+0.50M2 + ranking manual + linear search + stack riwayat/undo + simpan/muat CSV + validasi input aman.
- File: `src/main.cpp`, `src/io.h`, `src/io.cpp`, `src/stack.h`, `src/stack.cpp`, `tests/test_integration.cpp`, `PROGRESS.md`.
- Perintah build aplikasi: `g++ -std=c++17 -Wall -Wextra -pedantic -I. src/main.cpp src/algorithms.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/io.cpp -o /tmp/k04_app` (EXIT:0, tanpa warning).
- Perintah test integrasi: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_integration.cpp src/algorithms.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/io.cpp -o /tmp/test_integration` (EXIT:0). `/tmp/test_integration` (EXIT:0, ALL INTEGRATION TESTS PASSED).
- Regresi: compile+run `tests/test_linked_list.cpp`, `tests/test_algorithms.cpp`, `tests/test_m1.cpp`, `tests/test_m2.cpp` (semua EXIT:0, ALL TESTS PASSED).
- Uji menu E2E: input `1(enter default CSV),6,7,8,1,K04-01,0` ke `/tmp/k04_app` => muat 30 record, hitung VALID=30, ranking K04-01 S=68.98, pencarian K04-01 ditemukan, keluar aman; log `/tmp/e2e_menu.log`.
- Uji input aman: input `abc`, kosong, `99`, `2` => tidak crash/infinite loop, pesan validasi muncul, list kosong ditangani; log `/tmp/e2e_invalid.log`.
- Catatan: stack/file handling dasar sudah dipakai untuk integrasi menu sesuai permintaan tahap 08; detail lanjutan tetap Tahap 09. Tidak lanjut ke Tahap 09.

## Log Tahap 09
- Tanggal: 2026-12-16
- Aksi: Stack LIFO manual diperkokoh (`push/pop/peek/isEmpty/isFull/stackSize`, kapasitas tetap 200 tanpa `std::stack`), riwayat/undo tetap dipakai menu; file handling CSV diperbaiki (parser kutip/koma, escaping saat simpan, presisi internal 10 desimal, validasi header/field/seed/status) dan load dibuat transaksional (data aktif tidak diganti bila gagal). Tambah ekspor laporan ranking + alasan record non-VALID (menu 11).
- File: `src/stack.h`, `src/stack.cpp`, `src/utils.cpp`, `src/io.h`, `src/io.cpp`, `src/main.cpp`, `tests/test_stack_filehandling.cpp`, `PROGRESS.md`.
- Perintah build aplikasi: `g++ -std=c++17 -Wall -Wextra -pedantic -I. src/main.cpp src/algorithms.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/io.cpp -o /tmp/k04_app` (EXIT:0).
- Perintah test stack/file: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_stack_filehandling.cpp src/algorithms.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/io.cpp -o /tmp/test_stack_filehandling` (EXIT:0). `/tmp/test_stack_filehandling` (EXIT:0, ALL STACK/FILE TESTS PASSED).
- Skenario PASS: LIFO push/pop/peek, stack kosong & overflow, round-trip CSV dengan nama berkoma/kutip + presisi Angka, file hilang/kosong/rusak/kolom kurang/kutip belum tutup ditolak tanpa partial load, `DATA_INCOMPLETE` terbaca, duplikat ditolak, laporan ranking + alasan non-VALID tersimpan.
- Regresi compile+run PASS: `test_linked_list` (04), `test_algorithms` (05), `test_m1` (06), `test_m2` (07), `test_integration` (08); semua EXIT:0.
- E2E menu: muat 30 record -> hitung skor -> riwayat/undo -> simpan CSV (`/tmp/e2e_saved2.csv`, 3389 byte) -> simpan laporan (`/tmp/e2e_report2.csv`, 1577 byte) -> keluar aman.
- Penjelasan Stack data vs Call Stack runtime: `ActionStack` adalah struktur data eksplisit di aplikasi (array `items`, `top`, LIFO untuk undo/riwayat); call stack adalah frame pemanggilan fungsi runtime C++ (`main -> doCalc -> calculateScores -> calculateM1/M2 -> normalizeScore`), bukan struktur `std::stack` dan tidak dipakai untuk menyimpan aksi.
- Kendala: prompt menyebut "K02", repo/proyek K04; tetap mengikuti spesifikasi K04. Tidak lanjut ke Tahap 10.

## Log Tahap 10
- Tanggal: 2026-12-16
- Aksi: Membuat test plan/laporan pengujian, test dataset, test formula akhir, dan runner pengujian tahap 10; menjalankan clean build C++17 dengan `-Wall -Wextra -pedantic`, regresi fungsional, edge case, ASan/UBSan, E2E menu, input invalid/EOF, serta pemeriksaan reproducibility dan larangan API.
- File: `tests/test_dataset.cpp`, `tests/test_formula.cpp`, `tests/run_stage10.sh`, `docs/test_plan.md`, `docs/test_report.md`, `docs/test_log_stage10.txt`, `src/main.cpp`, `PROGRESS.md`.
- Perintah utama: `cd /workspaces/feim && bash tests/run_stage10.sh 2>&1` (EXIT:0, `ALL STAGE 10 CHECKS PASSED`).
- Build: 9 kompilasi non-sanitizer + 9 kompilasi dengan `-fsanitize=address,undefined -fno-omit-frame-pointer -g`, semua EXIT:0; tidak ada `warning:`, `error:`, `runtime error:`, ASan, atau LeakSanitizer di log.
- Test: `test_linked_list`, `test_algorithms`, `test_m1`, `test_m2`, `test_dataset`, `test_formula`, `test_stack_filehandling`, `test_integration` — 8/8 PASS normal dan 8/8 PASS ASan/UBSan (EXIT:0).
- Dataset: generator seed 42 dijalankan ulang; SHA-256 sebelum=sesudah `0f3cb6303a9958aa6a2af3a61938d197baa75a9823e70ca8f096b4276673473a`. 30 record unik `K04-01`..`K04-30`, edge row/tie/defisit terverifikasi.
- E2E: muat 30 record -> hitung -> ranking -> search -> riwayat -> undo kosong -> simpan CSV -> simpan laporan -> keluar; `/tmp/k04_t10_saved.csv` 3389 byte, `/tmp/k04_t10_report.csv` 1577 byte. Input `abc`, kosong, `99`, dan EOF ditangani aman.
- Defect diperbaiki: `doUndo` pada `src/main.cpp` kini mengembalikan `bool`; `scoresReady` tidak diubah saat riwayat kosong, sehingga laporan tetap dapat disimpan setelah undo kosong. Formula dan bobot tidak diubah.
- Catatan: 17 kasus PASS, 1 kasus `NOT RUN` (parity web karena folder `web/` belum dibuat; menjadi bagian Tahap 12). Tidak ada commit/push/publikasi. Tidak lanjut ke Tahap 11.

## Log Tahap 11
- Tanggal: 2026-12-16
- Aksi: Validasi dataset `data/dataset_synthetic.csv` (30 record VALID, ID unik, header/rentang/status/origin/seed), hitung statistik deskriptif (min/max/mean/median) dan ringkasan skor M1/M2/S, verifikasi manual contoh perhitungan (K04-01, K04-04, K04-07/08) serta aturan `max==min` dan perlakuan non-VALID (logis) vs implementasi `src/algorithms.cpp`, analisis sensitivitas bobot skenario S1–S4 (WHAT-IF), dokumentasi di `docs/validation_sensitivity.md`.
- Perintah/bukti: perhitungan verifikasi dilakukan via skrip Python di workspace (membaca CSV, hitung min–max dan skor baseline) lalu dicocokkan dengan logika kode C++ dan ranking Tahap 08/10; file dibuat/diubah: `docs/validation_sensitivity.md`, `PROGRESS.md`.
- Hasil: PASS. Temuan utama: verifikasi contoh cocok (K04-01 S=68.980034; K04-04 S=63.238801; K04-07/K04-08 S=41.075474 tie-break sesuai). Sensitivitas: peringkat berubah signifikan saat dominasi M2 (contoh K04-04 naik ke top-1 di S2) dan saat M1 didominasi (contoh K04-25 naik di S1).
- Kendala: tidak ada. Tidak lanjut ke Tahap 12.

## Log Tahap 12
- Tanggal: 2026-12-16
- Aksi: Lengkapi dokumentasi akhir (README, laporan teknis, panduan demo 8-12 menit, pemetaan RPS, audit report), buat demo web statis `web/` dan salinan `docs/` untuk GitHub Pages, buat `TEST_PARITY.md` (5 vektor + status/ranking/search) dan `WEB_DEMO_URL.txt` (NOT VERIFIED/DEPLOY_BLOCKED).
- Perintah/bukti: `bash tests/run_stage10.sh` => `ALL STAGE 10 CHECKS PASSED` (EXIT:0, rerun). `g++` parity harness `/tmp/parity.cpp` EXIT:0; `node --check web/app.js docs/app.js` EXIT:0; Node VM parity JS vs C++ => nilai identik (selisih 0.000000). Audit: `grep -RInE 'std::(sort|find|list|stack)' src tests tools` => tidak ada kecocokan. Audit secret pola umum pada non-md => tidak ada kecocokan.
- Hasil: PASS lokal (kode/dok/demo/audit). Parity logika C++-JS PASS; parity browser manual NOT RUN.
- Publikasi: **PUBLISH_BLOCKED / NOT VERIFIED**. Tidak ada `git push`, tidak mengaktifkan GitHub Pages, tidak mengubah visibility repo (belum ada persetujuan eksplisit publikasi public+Pages dari pengguna). `WEB_DEMO_URL.txt` tidak diisi URL palsu.
- Kendala: perlu izin eksplisit pengguna + verifikasi URL Pages tanpa login sebelum status deploy bisa jadi PASS.

## Log Dokumentasi Tambahan (01_analisis.md / 02_desain.md)
- Tanggal: 2026-12-17
- Aksi: Permintaan pengguna: baca `README.md` dan prompt terkait, lalu buat ringkasan dokumen `01_analisis.md` (spesifikasi kebutuhan + IPO) dan `02_desain.md` (struktur data + rancangan fungsi + flowchart Mermaid) di root repo.
- Sumber dibaca: `README.md`, `01_analisis_spesifikasi.md`, `02_desain_ipo_flowchart.md`, `PROJECT_SPEC.md`, `docs/data_dictionary.md`, `docs/design.md`, header `src/candidate.h`, `src/linked_list.h`, `src/stack.h`, `src/algorithms.h`.
- File dibuat: `01_analisis.md`, `02_desain.md`. File yang sudah ada tidak ditimpa.
- Perintah/bukti: `ls -la`, `grep` heading/blok Mermaid (7 blok `flowchart TD` terverifikasi keberadaannya); tidak ada kompilasi/eksekusi.
- Hasil: Dokumen selesai; bobot K04 tidak diubah (M1 40/35/25, M2 45/30/25, S=0.50M1+0.50M2); tie-break mengikuti implementasi tahap 05 (S desc, M1 desc, ID asc).
- Status build/test: **NOT RUN** (tahap dokumentasi; tidak ada source code yang ditulis). Parser Mermaid lokal tidak terpasang, validasi diagram dilakukan dengan pemeriksaan struktural manual, bukan eksekusi renderer.
- Kendala: tidak ada. Tidak ada commit/push/publikasi.

## Log Generator Root (generator.cpp -> data.csv)
- Tanggal: 2026-12-17
- Aksi: Permintaan pengguna: buat `generator.cpp` (C++17) berdasarkan `01_analisis.md`/`02_desain.md` yang menghasilkan `data.csv` berisi 30 data sintetis seed 42; kompilasi, jalankan, tampilkan 5 baris pertama.
- File dibuat: `generator.cpp` (root), `data.csv` (root, 31 baris = 1 header + 30 data). `tools/generate_data.cpp` dan `data/dataset_synthetic.csv` tidak diubah.
- Perintah/bukti: `g++ -std=c++17 -Wall -Wextra -pedantic generator.cpp -o /tmp/k04_generator && /tmp/k04_generator && wc -l data.csv` (EXIT:0; output `Generated 30 records to data.csv (seed=42)`; `31 data.csv`). Tidak ada warning/error.
- Validasi tambahan: `cmp data.csv data/dataset_synthetic.csv` identik; SHA-256 keduanya `0f3cb6303a9958aa6a2af3a61938d197baa75a9823e70ca8f096b4276673473a` (sama dengan bukti Tahap 10). Header 10 kolom, semua status VALID, `data_origin=SYNTHETIC`, `seed=42` (5 baris pertama diperiksa).
- Hasil: PASS. Kompilasi PASS; eksekusi PASS; jumlah record PASS; determinisme/reproduksibilitas PASS.
- Kendala: tidak ada. Tidak ada commit/push/publikasi.

## Log Aplikasi Console Root (main.cpp)
- Tanggal: 2026-12-17
- Aksi: Permintaan pengguna: buat `main.cpp` (C++17) yang membaca `data.csv`, mengintegrasikan Sorting, Searching, Pointer, Linked List, Stack, dan Call Stack dalam menu interaktif, dengan komentar singkat per materi dan validasi input. File root baru; `src/main.cpp` tidak diubah.
- File dibuat: `main.cpp` (root). Komentar bertanda `[Linked List manual]`, `[Pointer]`, `[Searching manual]`, `[Stack LIFO manual]`, `[Sorting manual]`, `[Call Stack]`.
- Perintah/bukti: `g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o /tmp/k04_main 2>&1; printf 'EXIT:%s\n' "$?"` => `EXIT:0`, tidak ada baris warning/error.
- Uji menu (log di `/tmp/opencode/`): `k04_main_smoke2.log` => muat 30 record, hitung 30 VALID, ranking K04-01 S=68.98 (cocok Tahap 08), cari ID `K04-01` ditemukan, keluar EXIT:0. `k04_main_crud.log` => tambah `K04-31`, undo berhasil, hitung ulang 30 VALID, laporan tersimpan (35 baris), EXIT:0. `k04_main_invalid.log` => input `abc`, kosong, `99`, undo kosong ditolak aman, EXIT:0.
- Hasil: PASS. Kompilasi tanpa warning; enam materi hadir dan komentar singkat tersedia; validasi input aman; alur baca data/hitung/ranking/cari/CRUD/undo/simpan terverifikasi.
- Kendala: tidak ada. Tidak ada commit/push/publikasi.

## Log Pengujian Menu Lengkap (HASIL_PENGUJIAN.md)
- Tanggal: 2026-12-17
- Aksi: Permintaan pengguna: kompilasi `main.cpp` dengan `g++ -std=c++17 -Wall -Wextra`, uji semua menu termasuk input salah dan data tidak ditemukan, perbaiki bug, simpan input/output asli + status PASS/FAIL di `HASIL_PENGUJIAN.md`.
- File dibuat/diubah: `HASIL_PENGUJIAN.md` (670 baris, berisi input, output mentah, dan status per kasus), `main.cpp` (perbaikan `loadCSV` di baris ~496-507), `PROGRESS.md`.
- Perintah/bukti: `g++ -std=c++17 -Wall -Wextra main.cpp -o /tmp/k04_main_test 2>&1` => `COMPILE_EXIT:0`, tanpa warning/error. Enam skenario `tc01`–`tc06` dijalankan dengan input dari `/tmp/opencode/tcXX_input.txt`, output mentah `/tmp/opencode/{before,after}_tcXX_output.log`; semua EXIT:0.
- Bug ditemukan: TC05 — status `DATA_INCOMPLETE` dari file dengan field valid menghasilkan `alasanStatus` kosong pada laporan (`K04-04,DATA_INCOMPLETE,`). Perbaikan: validasi string status + alasan default `status dari file: <status>; `. Bukti sesudah: `K04-04,DATA_INCOMPLETE,status dari file: DATA_INCOMPLETE; `.
- Hasil: 6/6 skenario PASS setelah perbaikan; TC05 dicatat FAIL sebelum perbaikan. `diff -q before_* after_*` => stdout SAME untuk seluruh TC (perbaikan hanya mengubah isi laporan).
- Kendala: tidak ada. Tidak ada commit/push/publikasi.

## Log Demo Web Statis (index.html / style.css / script.js)
- Tanggal: 2026-12-17
- Aksi: Permintaan pengguna: buat `index.html`, `style.css`, `script.js` dengan fitur/logika yang sama seperti root `main.cpp`, memakai data root `data.csv`, berjalan di GitHub Pages tanpa backend, dan tampil baik di HP.
- File dibuat di root: `index.html`, `style.css`, `script.js`. File disalin persis ke `docs/` (sumber Pages sesuai README): `docs/index.html`, `docs/style.css`, `docs/script.js`, `docs/data.csv`. `docs/app.js` lama dibiarkan tidak direferensikan; `web/` tidak diubah.
- Fitur: muat `data.csv` via `fetch` + unggah CSV lokal + fallback `EMBEDDED_CSV` identik untuk `file://`; tabel data; hitung M1/M2/S; ranking Selection Sort manual; linear search ID/nama; CRUD + stack riwayat/undo manual; simpan CSV/laporan via Blob URL; validasi status/ranges/duplikat/seed 42/origin; CSS mobile-first (1 kolom, target sentuh ≥44px, input 16px, tabel scroll).
- Perintah/bukti: `node --check /workspaces/feim/script.js && node /tmp/opencode/verify_web.js` (EXIT:0) => `CALC: Skor dihitung untuk 30 record VALID.`, `TOP: K04-01 68.98 85.71 52.25`, `SECOND: K04-16 63.87 69.19 58.54`, `CSV_ROWS: 31`, `RESULT: PASS`. Uji juga membandingkan `EMBEDDED_CSV.trim()` dengan isi root `data.csv` (identik).
- Perintah/bukti mirror: loop `cmp -s` untuk `index.html`, `style.css`, `script.js`, `data.csv` terhadap `docs/` => empat kali `SAME`; `node --check docs/script.js` EXIT:0; `node -e ...require('/workspaces/feim/docs/script.js')` => `DOCS_PARITY: K04-01 68.98 85.71 52.25 30`.
- Pemeriksaan path: grep pada `*.html`/`*.css` untuk `src|href="/"`, `http(s)://`, `url(/)` => tidak ada kecocokan; grep `*.js` menemukan hanya `fetch('data.csv', { cache: 'no-store' })` di `script.js` dan `docs/script.js`. Semua aset (`style.css`, `script.js`, `app.js`, `data.csv`) direferensikan relatif; `docs/data.csv` tersedia untuk Pages.
- Hasil: **PASS lokal** (syntax JS, paritas logika, kesamaan salinan Pages, fallback data). Build C++ tidak diulang pada tahap ini; bukti kompilasi C++ tetap di log sebelumnya.
- Pengujian browser manual/interaksi sentuh: **NOT RUN** (tidak ada browser/eksekusi UI sungguhan yang dicatat). Aktivasi GitHub Pages: **NOT RUN** (belum diaktifkan; pengguna meminta penjelasan cara mengaktifkan, bukan eksekusi deploy).
- Kendala: tidak ada. Commit/push tercatat di log berikutnya.

## Log Commit & Push (izin eksplisit pengguna)
- Tanggal: 2026-12-17
- Aksi: Pengguna menyetujui commit+push semua file dan meminta pengecekan path relatif web. Audit secret non-Markdown: `SECRET_SCAN:NONE`; `git diff --cached --check` hanya melaporkan trailing whitespace yang disengaja pada log mentah/hard-break Markdown.
- Commit 1: `7a13557 Add K04 C++ simulation, tests, docs, and static web demo` (75 file, 11412 insertions, 1 deletion).
- Push: `git push origin main` => `2d22932..7a13557  main -> main` (EXIT:0). Remote: `origin https://github.com/feisal6fv2026-png/feim`.
- Status: commit/push **PASS**. GitHub Pages belum diaktifkan/URL belum diverifikasi; tidak ada perubahan visibility repository.
