# Panduan / Skenario Demo UAS — K04 (Pemantauan & Distribusi Air Bersih)

Durasi target: **8–12 menit**. Jalankan dari root repo di Codespaces.

## Persiapan (1 menit)
```bash
cd /workspaces/feim
g++ -std=c++17 -Wall -Wextra -pedantic -I. src/main.cpp src/algorithms.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/io.cpp -o k04_app
./k04_app
```
Tunjukkan build berhasil (tanpa error).

## Skenario Demo Console C++17 (6–8 menit)

1. **Load 30 data (menu 1)**: Enter (default `data/dataset_synthetic.csv`) -> tampil "Berhasil muat 30 record".
2. **Tampilkan data (menu 2)**: tunjukkan tabel 30 record, status VALID, field sintetis.
3. **Hitung skor (menu 6)**: tampil `VALID=30, DATA_INCOMPLETE=0, INVALID=0`; jelaskan hanya VALID dihitung.
4. **Ranking (menu 7)**: tunjukkan top rank (K04-01, K04-16, K04-04, ...) dan kolom M1/M2/S/Defisit. Jelaskan tie-break S desc, M1 desc, ID asc.
5. **Search (menu 8)**: cari ID `K04-04` (ditemukan) lalu cari nama `Titik_30` (ditemukan); bisa tunjukkan not found.
6. **CRUD (menu 3/4/5)**: tambah record baru (contoh ID X99), lalu ubah, lalu hapus; tampilkan status/validasi.
7. **Stack/Undo (menu 9)**: tampilkan riwayat, lalu Undo aksi terakhir; tunjukkan riwayat kosong aman.
8. **Simpan/muat (menu 10, lalu 1)**: simpan ke `data/demo_saved.csv`; (opsional) muat ulang file itu.
9. **Laporan (menu 11)**: simpan `data/demo_report.csv` (ranking + alasan non-VALID).
10. **Keluar (0)**: "Keluar. Semua memori dibersihkan."

## Bukti 6 Materi (sebutkan saat demo)
- Sorting manual: Selection Sort di `selectionSortRanking()` (menu 7).
- Searching manual: Linear Search ID/nama (menu 8).
- Pointer: `Node*` traversal/insert/delete.
- Linked list manual: `Node{Candidate; next}` CRUD.
- Stack LIFO manual: riwayat/undo ADD/UPDATE/DELETE (menu 9).
- Call stack: `main -> doCalc -> calculateScores -> calculateM1/M2 -> normalizeScore`.

## Demo Web (1–2 menit)
- Buka `web/index.html` lokal atau URL GitHub Pages (jika `WEB_DEMO_URL.txt` sudah berisi URL terverifikasi).
- Klik **Hitung Skor**, lihat ranking, coba Cari `K04-04`, coba tambah record dengan volume negatif -> status INVALID; kosongkan nama -> DATA_INCOMPLETE.
- Tegaskan: web = JS statis, bukan binary C++; C++ tetap bukti utama.

## Jika Ada Kendala
- Gagal build: cek `g++ --version` dan path.
- File CSV tidak ketemu: jalankan dari root repo.
- Pages belum aktif: tampilkan `web/index.html` lokal; jangan klaim URL aktif.
