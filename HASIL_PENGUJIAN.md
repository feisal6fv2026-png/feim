# HASIL_PENGUJIAN.md — `main.cpp` K04

Tanggal: 2026-12-17  
Sumber: `main.cpp` (root), `data.csv` (30 record sintetis, seed 42).  
Biner uji: `/tmp/k04_main_test`.  
Semua blok "Output asli" di bawah adalah salinan apa adanya dari file log `/tmp/opencode/`, tidak diringkas atau diedit.

## 0. Kompilasi

Perintah:
```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o /tmp/k04_main_test 2>&1; printf 'COMPILE_EXIT:%s\n' "$?"
```

Output asli:
```text
COMPILE_EXIT:0
```

Status: **PASS** (tidak ada baris `warning:` atau `error:`, exit 0). Kompilasi dijalankan ulang setelah perbaikan bug dengan perintah yang sama; hasil tetap `COMPILE_EXIT:0`.

## 1. Ringkasan hasil

| TC | Skenario / menu yang diuji | Exit | Status sebelum perbaikan | Status akhir | Bukti log |
|---|---|---:|---|---|---|
| TC01 | Muat CSV (1), hitung (6), ranking (7), keluar (0) | 0 | PASS | PASS | `after_tc01_output.log` (61 baris) |
| TC02 | Tampil (2), cari ID ketemu/tidak ketemu, cari nama ketemu/tidak ketemu, mode salah, keluar (0) | 0 | PASS | PASS | `after_tc02_output.log` (86 baris) |
| TC03 | Tambah (3), ubah (4), hapus (5), riwayat+undo (9), hitung (6), simpan CSV (10), simpan laporan (11), keluar (0) | 0 | PASS | PASS | `after_tc03_output.log` (60 baris) |
| TC04 | Input salah (`abc`, kosong, `99`, `-1`, `12`), muat gagal, cari tidak ketemu, tambah dengan angka di luar rentang, tampil, hitung, undo, laporan, simpan ke path salah, keluar | 0 | PASS | PASS | `after_tc04_output.log` (126 baris) |
| TC05 | Muat fixture 4 record (1), hitung (6), ranking (7), laporan (11), keluar (0) | 0 | **FAIL** (alasan `K04-04` kosong di laporan) | PASS | `after_tc05_output.log` + `tc05_report.csv` |
| TC06 | Muat CSV rusak 9 kolom (1), tampil (2) membuktikan data aktif tidak berubah, keluar (0) | 0 | PASS | PASS | `after_tc06_output.log` (57 baris) |

Kesimpulan: 6/6 skenario **PASS** setelah perbaikan; 1 bug ditemukan dan diperbaiki (TC05).

## 2. Bug ditemukan dan perbaikan

**Bug:** pada `loadCSV`, jika kolom `status` berkata `DATA_INCOMPLETE`/`INVALID` tetapi semua field numerik valid, status gabungan menjadi non-VALID dengan `alasanStatus` kosong. Akibatnya laporan menulis baris non-VALID tanpa alasan, melanggar format laporan.

Bukti sebelum perbaikan — isi laporan yang dibaca saat TC05 dijalankan pertama kali:
```text
Laporan ranking K04 (simulasi)
VALID=1 DATA_INCOMPLETE=2 INVALID=1

1,K04-01,Titik_1,50.00,50.00,50.00

Record non-VALID (alasan):
K04-02,DATA_INCOMPLETE,volume kosong; 
K04-03,INVALID,indeks kualitas di luar rentang; 
K04-04,DATA_INCOMPLETE,
```

**Perbaikan:** `main.cpp:496-507` kini memvalidasi string status dari file, menggabungkannya dengan status hasil validasi field, dan mengisi alasan_default `"status dari file: <status>; "` bila status akhir non-VALID tetapi alasan masih kosong.

Bukti sesudah perbaikan — isi `/tmp/opencode/tc05_report.csv` (dibaca setelah kompilasi ulang dan rerun TC05):
```text
Laporan ranking K04 (simulasi)
VALID=1 DATA_INCOMPLETE=2 INVALID=1

1,K04-01,Titik_1,50.00,50.00,50.00

Record non-VALID (alasan):
K04-02,DATA_INCOMPLETE,volume kosong; 
K04-03,INVALID,indeks kualitas di luar rentang; 
K04-04,DATA_INCOMPLETE,status dari file: DATA_INCOMPLETE; 
```

Perbandingan stdout seluruh TC sebelum dan sesudah perbaikan: `diff -q before_tcXX_output.log after_tcXX_output.log` => `SAME` untuk tc01–tc06 (perbaikan hanya mengubah isi laporan, bukan keluaran console).

## 3. Detail pengujian

### TC01 — Muat, hitung, ranking, keluar
Input asli (`/tmp/opencode/tc01_input.txt`):
```text
1

6
7
0
```

Output asli (`/tmp/opencode/after_tc01_output.log`):
```text
K04 - simulasi air bersih. Data sintetis seed 42 (bukan data nyata).
Memuat data.csv secara otomatis...
Muat 30 record dari data.csv.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Path CSV (Enter untuk data.csv): Muat 30 record berhasil.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Skor dihitung untuk 30 record VALID.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: 1. K04-01 Titik_1 S=68.98 M1=85.71 M2=52.25
2. K04-16 Titik_16 S=63.87 M1=69.19 M2=58.54
3. K04-04 Titik_4 S=63.24 M1=31.93 M2=94.55
4. K04-17 Titik_17 S=58.42 M1=67.47 M2=49.38
5. K04-29 Titik_29 S=55.32 M1=69.37 M2=41.28
6. K04-20 Titik_20 S=51.88 M1=68.68 M2=35.09
7. K04-22 Titik_22 S=50.10 M1=43.28 M2=56.92
8. K04-13 Titik_13 S=49.85 M1=68.90 M2=30.80
9. K04-09 Titik_9 S=48.72 M1=41.49 M2=55.95
10. K04-15 Titik_15 S=48.56 M1=53.16 M2=43.96
11. K04-25 Titik_25 S=48.25 M1=78.35 M2=18.15
12. K04-28 Titik_28 S=47.82 M1=41.32 M2=54.31
13. K04-30 Titik_30 S=46.93 M1=57.42 M2=36.45
14. K04-19 Titik_19 S=45.80 M1=38.00 M2=53.59
15. K04-05 Titik_5 S=45.02 M1=63.09 M2=26.95
16. K04-12 Titik_12 S=43.38 M1=67.92 M2=18.83
17. K04-18 Titik_18 S=42.05 M1=57.11 M2=26.99
18. K04-07 Titik_7 S=41.08 M1=44.28 M2=37.87
19. K04-08 Titik_8 S=41.08 M1=44.28 M2=37.87
20. K04-23 Titik_23 S=39.64 M1=60.37 M2=18.92
21. K04-24 Titik_24 S=37.46 M1=59.26 M2=15.66
22. K04-06 Titik_6 S=35.92 M1=35.47 M2=36.37
23. K04-26 Titik_26 S=35.74 M1=49.59 M2=21.89
24. K04-03 Titik_3 S=32.58 M1=47.32 M2=17.85
25. K04-21 Titik_21 S=31.59 M1=33.50 M2=29.67
26. K04-10 Titik_10 S=31.06 M1=41.21 M2=20.91
27. K04-02 Titik_2 S=28.92 M1=1.19 M2=56.65
28. K04-14 Titik_14 S=28.55 M1=43.87 M2=13.23
29. K04-11 Titik_11 S=28.27 M1=21.18 M2=35.36
30. K04-27 Titik_27 S=27.81 M1=29.20 M2=26.43

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: 
=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Selesai.
```

Status: **PASS** (30 record VALID; peringkat 1 `K04-01` dengan S=68.98; exit 0).

### TC02 — Tampil dan pencarian (ketemu, tidak ketemu, mode salah)
Input asli (`/tmp/opencode/tc02_input.txt`):
```text
2
8
1
K04-01
8
1
K04-99
8
2
Titik_1
8
2
Tidak_Ada
8
3
K04-01
0
```

Output asli (`/tmp/opencode/after_tc02_output.log`):
```text
K04 - simulasi air bersih. Data sintetis seed 42 (bukan data nyata).
Memuat data.csv secara otomatis...
Muat 30 record dari data.csv.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: ID       Nama        Status            M1       M2       S        
------------------------------------------------------------------
K04-01   Titik_1     VALID             -        -        -        
K04-02   Titik_2     VALID             -        -        -        
K04-03   Titik_3     VALID             -        -        -        
K04-04   Titik_4     VALID             -        -        -        
K04-05   Titik_5     VALID             -        -        -        
K04-06   Titik_6     VALID             -        -        -        
K04-07   Titik_7     VALID             -        -        -        
K04-08   Titik_8     VALID             -        -        -        
K04-09   Titik_9     VALID             -        -        -        
K04-10   Titik_10    VALID             -        -        -        
K04-11   Titik_11    VALID             -        -        -        
K04-12   Titik_12    VALID             -        -        -        
K04-13   Titik_13    VALID             -        -        -        
K04-14   Titik_14    VALID             -        -        -        
K04-15   Titik_15    VALID             -        -        -        
K04-16   Titik_16    VALID             -        -        -        
K04-17   Titik_17    VALID             -        -        -        
K04-18   Titik_18    VALID             -        -        -        
K04-19   Titik_19    VALID             -        -        -        
K04-20   Titik_20    VALID             -        -        -        
K04-21   Titik_21    VALID             -        -        -        
K04-22   Titik_22    VALID             -        -        -        
K04-23   Titik_23    VALID             -        -        -        
K04-24   Titik_24    VALID             -        -        -        
K04-25   Titik_25    VALID             -        -        -        
K04-26   Titik_26    VALID             -        -        -        
K04-27   Titik_27    VALID             -        -        -        
K04-28   Titik_28    VALID             -        -        -        
K04-29   Titik_29    VALID             -        -        -        
K04-30   Titik_30    VALID             -        -        -        

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Cari berdasarkan: 1.ID  2.Nama
Pilihan: Kunci: Ditemukan: K04-01 | Titik_1 | VALID | volume=3046.06 | kualitas=98.00 | kontinuitas=24.00 | kebutuhan=3444.31 | defisit=398.25 | jarak=2.73

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Cari berdasarkan: 1.ID  2.Nama
Pilihan: Kunci: Record tidak ditemukan.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Cari berdasarkan: 1.ID  2.Nama
Pilihan: Kunci: Ditemukan: K04-01 | Titik_1 | VALID | volume=3046.06 | kualitas=98.00 | kontinuitas=24.00 | kebutuhan=3444.31 | defisit=398.25 | jarak=2.73

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Cari berdasarkan: 1.ID  2.Nama
Pilihan: Kunci: Record tidak ditemukan.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Cari berdasarkan: 1.ID  2.Nama
Pilihan: Kunci: Mode tidak dikenal.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: 
=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Selesai.
```

Status: **PASS** (ID/nama ketemu; `K04-99` dan `Tidak_Ada` menghasilkan "Record tidak ditemukan."; mode `3` ditolak; exit 0).

### TC03 — CRUD, riwayat/undo, hitung ulang, simpan CSV dan laporan
Input asli (`/tmp/opencode/tc03_input.txt`):
```text
3

Titik_31
1000
50
12
1200
3
4
K04-31
Titik_31_edit
1100
60
14
1300
4
5
K04-31
9
y
6
10
/tmp/opencode/tc03_saved.csv
11
/tmp/opencode/tc03_report.csv
0
```

Output asli (`/tmp/opencode/after_tc03_output.log`):
```text
K04 - simulasi air bersih. Data sintetis seed 42 (bukan data nyata).
Memuat data.csv secara otomatis...
Muat 30 record dari data.csv.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: ID (Enter untuk K04-31): Nama: Volume liter/hari: Indeks kualitas 0-100: Kontinuitas jam/hari 0-24: Kebutuhan liter/hari: Jarak km: Record K04-31 ditambahkan (VALID).

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: ID yang diubah: Nama: Volume liter/hari: Indeks kualitas 0-100: Kontinuitas jam/hari 0-24: Kebutuhan liter/hari: Jarak km: Record K04-31 diubah.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: ID yang dihapus: Record K04-31 dihapus.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Jumlah aksi: 3; teratas: Hapus K04-31
  3. HAPUS - Hapus K04-31
  2. UBAH - Ubah K04-31
  1. TAMBAH - Tambah K04-31
Undo aksi terakhir? (y/n): Undo Hapus K04-31 berhasil.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Skor dihitung untuk 31 record VALID.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Path simpan (Enter untuk data.csv): CSV tersimpan. /tmp/opencode/tc03_saved.csv

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Path laporan (Enter untuk laporan_ranking.csv): Laporan tersimpan. /tmp/opencode/tc03_report.csv

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: 
=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Selesai.
```

Status: **PASS** (tambah/ubah/hapus berhasil; stack LIFO menampilkan 3 aksi; undo hapus berhasil; 31 VALID dihitung ulang; kedua file tersimpan; exit 0).

### TC04 — Input salah, data tidak ditemukan, nilai di luar rentang, path salah
Input asli (`/tmp/opencode/tc04_input.txt`):
```text
abc

99
-1
12
1
/tmp/opencode/tidak_ada.csv
8
1
K04-404
3

Titik_99
1000
150
12
1200
3
2
6
9
n
11
/tmp/opencode/tc04_report.csv
10
/salt/path/does/not/exist/out.csv
0
```

Output asli (`/tmp/opencode/after_tc04_output.log`):
```text
K04 - simulasi air bersih. Data sintetis seed 42 (bukan data nyata).
Memuat data.csv secara otomatis...
Muat 30 record dari data.csv.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Pilihan tidak valid. Masukkan angka 0-11.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Input kosong. Masukkan pilihan 0-11.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Pilihan tidak valid. Masukkan angka 0-11.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Pilihan tidak valid. Masukkan angka 0-11.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Pilihan tidak valid. Masukkan angka 0-11.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Path CSV (Enter untuk data.csv): Gagal muat: gagal membuka /tmp/opencode/tidak_ada.csv. Data aktif tidak diubah.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Cari berdasarkan: 1.ID  2.Nama
Pilihan: Kunci: Record tidak ditemukan.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: ID (Enter untuk K04-31): Nama: Volume liter/hari: Indeks kualitas 0-100: Kontinuitas jam/hari 0-24: Kebutuhan liter/hari: Jarak km: Record K04-31 ditambahkan (INVALID).

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: ID       Nama        Status            M1       M2       S        
------------------------------------------------------------------
K04-01   Titik_1     VALID             -        -        -        
K04-02   Titik_2     VALID             -        -        -        
K04-03   Titik_3     VALID             -        -        -        
K04-04   Titik_4     VALID             -        -        -        
K04-05   Titik_5     VALID             -        -        -        
K04-06   Titik_6     VALID             -        -        -        
K04-07   Titik_7     VALID             -        -        -        
K04-08   Titik_8     VALID             -        -        -        
K04-09   Titik_9     VALID             -        -        -        
K04-10   Titik_10    VALID             -        -        -        
K04-11   Titik_11    VALID             -        -        -        
K04-12   Titik_12    VALID             -        -        -        
K04-13   Titik_13    VALID             -        -        -        
K04-14   Titik_14    VALID             -        -        -        
K04-15   Titik_15    VALID             -        -        -        
K04-16   Titik_16    VALID             -        -        -        
K04-17   Titik_17    VALID             -        -        -        
K04-18   Titik_18    VALID             -        -        -        
K04-19   Titik_19    VALID             -        -        -        
K04-20   Titik_20    VALID             -        -        -        
K04-21   Titik_21    VALID             -        -        -        
K04-22   Titik_22    VALID             -        -        -        
K04-23   Titik_23    VALID             -        -        -        
K04-24   Titik_24    VALID             -        -        -        
K04-25   Titik_25    VALID             -        -        -        
K04-26   Titik_26    VALID             -        -        -        
K04-27   Titik_27    VALID             -        -        -        
K04-28   Titik_28    VALID             -        -        -        
K04-29   Titik_29    VALID             -        -        -        
K04-30   Titik_30    VALID             -        -        -        
K04-31   Titik_99    INVALID           -        -        -        

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Skor dihitung untuk 30 record VALID.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Jumlah aksi: 1; teratas: Tambah K04-31
  1. TAMBAH - Tambah K04-31
Undo aksi terakhir? (y/n): 
=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Path laporan (Enter untuk laporan_ranking.csv): Laporan tersimpan. /tmp/opencode/tc04_report.csv

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Path simpan (Enter untuk data.csv): Gagal menyimpan CSV. /salt/path/does/not/exist/out.csv

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: 
=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Selesai.
```

Status: **PASS** (input `abc`, kosong, `99`, `-1`, `12` ditolak; file hilang ditolak tanpa mengubah data; `K04-404` tidak ditemukan; kualitas `150` menghasilkan status `INVALID` dan tidak masuk hitung; path simpan salah gagal dengan aman; exit 0).

### TC05 — Status dari file, hitung/ranking, laporan (bug ditemukan lalu diperbaiki)
Input asli (`/tmp/opencode/tc05_input.txt`):
```text
1
/tmp/opencode/tc05_fixture.csv
6
7
11
/tmp/opencode/tc05_report.csv
0
```

Fixture CSV asli (`/tmp/opencode/tc05_fixture.csv`):
```csv
id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed
K04-01,Titik_1,1000,50,12,1200,3,VALID,SYNTHETIC,42
K04-02,Titik_2,,50,12,1200,3,DATA_INCOMPLETE,SYNTHETIC,42
K04-03,Titik_3,1000,150,12,1200,3,INVALID,SYNTHETIC,42
K04-04,Titik_4,1000,50,12,1200,3,DATA_INCOMPLETE,SYNTHETIC,42
```

Output asli setelah perbaikan (`/tmp/opencode/after_tc05_output.log`):
```text
K04 - simulasi air bersih. Data sintetis seed 42 (bukan data nyata).
Memuat data.csv secara otomatis...
Muat 30 record dari data.csv.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Path CSV (Enter untuk data.csv): Muat 4 record berhasil.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Skor dihitung untuk 1 record VALID.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: 1. K04-01 Titik_1 S=50.00 M1=50.00 M2=50.00

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Path laporan (Enter untuk laporan_ranking.csv): Laporan tersimpan. /tmp/opencode/tc05_report.csv

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: 
=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Selesai.
```

Status akhir: **PASS** (4 record dimuat, hanya 1 VALID dihitung, aturan `max == min` menghasilkan S=50.00, laporan memuat alasan untuk ketiga record non-VALID, exit 0). Status sebelum perbaikan: **FAIL** karena alasan `K04-04` kosong pada laporan.

### TC06 — CSV rusak dan load transaksional
Input asli (`/tmp/opencode/tc06_input.txt`):
```text
1
/tmp/opencode/tc05_bad.csv
2
0
```

Fixture CSV rusak asli (`/tmp/opencode/tc05_bad.csv`):
```csv
id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed
K04-01,Titik_1,1000,50,12,1200,3,VALID,SYNTHETIC
```

Output asli (`/tmp/opencode/after_tc06_output.log`):
```text
K04 - simulasi air bersih. Data sintetis seed 42 (bukan data nyata).
Memuat data.csv secara otomatis...
Muat 30 record dari data.csv.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Path CSV (Enter untuk data.csv): Gagal muat: baris 2 bukan 10 kolom. Data aktif tidak diubah.

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: ID       Nama        Status            M1       M2       S        
------------------------------------------------------------------
K04-01   Titik_1     VALID             -        -        -        
K04-02   Titik_2     VALID             -        -        -        
K04-03   Titik_3     VALID             -        -        -        
K04-04   Titik_4     VALID             -        -        -        
K04-05   Titik_5     VALID             -        -        -        
K04-06   Titik_6     VALID             -        -        -        
K04-07   Titik_7     VALID             -        -        -        
K04-08   Titik_8     VALID             -        -        -        
K04-09   Titik_9     VALID             -        -        -        
K04-10   Titik_10    VALID             -        -        -        
K04-11   Titik_11    VALID             -        -        -        
K04-12   Titik_12    VALID             -        -        -        
K04-13   Titik_13    VALID             -        -        -        
K04-14   Titik_14    VALID             -        -        -        
K04-15   Titik_15    VALID             -        -        -        
K04-16   Titik_16    VALID             -        -        -        
K04-17   Titik_17    VALID             -        -        -        
K04-18   Titik_18    VALID             -        -        -        
K04-19   Titik_19    VALID             -        -        -        
K04-20   Titik_20    VALID             -        -        -        
K04-21   Titik_21    VALID             -        -        -        
K04-22   Titik_22    VALID             -        -        -        
K04-23   Titik_23    VALID             -        -        -        
K04-24   Titik_24    VALID             -        -        -        
K04-25   Titik_25    VALID             -        -        -        
K04-26   Titik_26    VALID             -        -        -        
K04-27   Titik_27    VALID             -        -        -        
K04-28   Titik_28    VALID             -        -        -        
K04-29   Titik_29    VALID             -        -        -        
K04-30   Titik_30    VALID             -        -        -        

=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: 
=== K04 Pemantauan & Distribusi Air Bersih ===
1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus
6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo
10. Simpan CSV     11. Simpan laporan   0. Keluar
Pilihan: Selesai.
```

Status: **PASS** (baris 9 kolom ditolak; tampilan tetap menampilkan 30 record lama, sehingga load bersifat transaksional; exit 0).

## 4. Catatan batas bukti

- Semua eksekusi dijalankan dari `/workspaces/feim` dengan input dialirkan dari file; log disimpan di `/tmp/opencode/`.
- Tidak ada klaim `PASS` tanpa log; satu-satunya kegagalan (TC05 sebelum perbaikan) dicatat sebagai **FAIL** dan bukti perbaikannya disertakan.
- File yang diubah pada sesi ini: `main.cpp` (perbaikan `loadCSV`) dan `HASIL_PENGUJIAN.md` (dokumen ini). Tidak ada commit/push/publikasi.
