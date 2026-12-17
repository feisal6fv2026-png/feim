# 01_analisis.md — Spesifikasi Kebutuhan dan IPO (K04)

> Tahap 01 (dokumentasi). Kelompok **K04 — Pemantauan dan Distribusi Air Bersih**.
> Sumber: `README.md`, `00_README.md`, `01_analisis_spesifikasi.md`, `PROJECT_SPEC.md`, `AGENTS.md`, `docs/data_dictionary.md`.
> Dokumen ini **hanya spesifikasi**; tidak berisi source code aplikasi dan tidak menjalankan build/test.

## 1. Konteks studi kasus
- Masalah: pengelola/petugas simulasi perlu memantau ketersediaan, kualitas sintetis, dan kontinuitas pasokan pada 30 titik, lalu menentukan prioritas distribusi ketika kebutuhan tidak merata.
- Modul: **M1-Pemantauan** dan **M2-Distribusi**.
- Skor akhir: `S = 0.50*M1 + 0.50*M2` (hanya untuk record `VALID`).
- Implementasi utama: aplikasi console **C++17** (`g++`, standard library saja). Demo web di `web/`/`docs/` hanya antarmuka uji statis, bukan bukti eksekusi algoritma C++.
- Batasan domain: data sintetis fiktif (seed 42), indeks kualitas **bukan** hasil laboratorium/standar air minum; formula dan bobot adalah simulasi UAS, bukan kebijakan resmi, diagnosis, rekomendasi klinis/agronomi, atau bukti empiris.

## 2. Aktor
| Aktor | Peran |
|---|---|
| Operator/Petugas simulasi | Mengelola data, menjalankan perhitungan, melihat ranking, menyimpan/memuat data, undo aksi. |
| Dosen/Penguji | Menjalankan program, memverifikasi enam materi wajib, membandingkan hasil dengan demo web. |

## 3. Ruang lingkup dan non-fitur
**Ruang lingkup:** 30 record sintetis reproducible (seed 42); validasi status; perhitungan M1/M2/S; ranking manual; pencarian manual; CRUD linked list manual; stack LIFO untuk riwayat/undo; file handling CSV dan laporan; menu teks modular.

**Non-fitur:** SCADA/IoT nyata, pengendali pompa/katup, uji kualitas laboratorium, standar kesehatan/air minum, UI grafis native, backend/server produksi, database berbayar, koneksi jaringan, data pribadi nyata.

## 4. Kebutuhan fungsional
| ID | Kebutuhan | Acceptance sederhana |
|---|---|---|
| F01 | Menghasilkan/memuat tepat 30 record sintetis dengan seed default 42 | Jumlah baris data = 30, ID unik, hasil reproducible untuk seed sama |
| F02 | Menampilkan seluruh record beserta status dan alasan | Tabel ringkas menampilkan ID, nama, status; non-VALID tetap terlihat |
| F03 | CRUD record melalui linked list manual (tanpa `std::list`) | Tambah/ubah/hapus berjalan, duplikat ID ditolak, memori dibebaskan |
| F04 | Menentukan status `VALID` / `DATA_INCOMPLETE` / `INVALID` | Field kosong != 0; nilai di luar rentang ditandai INVALID |
| F05 | Normalisasi min–maks per indikator pada record VALID dalam satu dataset/skenario | BENEFIT/COST/URGENCY sesuai arah; `max == min` menghasilkan skor 50 |
| F06 | Menghitung skor indikator, M1, M2, dan `S = 0.50*M1 + 0.50*M2` | Bobot M1 40/35/25 dan M2 45/30/25; presisi internal tidak dibulatkan |
| F07 | Ranking manual Selection Sort dengan tie-break deterministik | Urutan `S` descending, then `M1` descending, then `ID` ascending |
| F08 | Pencarian manual Linear Search berdasarkan ID/nama | Record ditemukan atau pesan "tidak ditemukan" tanpa `std::find` |
| F09 | Mencatat aksi ke stack LIFO manual dan melakukan undo | Push saat aksi, pop saat undo; undo saat kosong aman; tanpa `std::stack` |
| F10 | Menyimpan/memuat CSV dan menyimpan laporan ranking | Muat gagal bersifat transaksional; laporan memuat alasan non-VALID |
| F11 | Menolak record non-VALID dari perhitungan/ranking | Hanya VALID dinormalisasi, diagregasi, dan diranking |

## 5. Kebutuhan nonfungsional
- Kompilabel dengan `g++ -std=c++17 -Wall -Wextra -pedantic`, standard library saja.
- Deterministik untuk seed yang sama; modular (file/fungsi terpisah) dan mudah diuji.
- Output skor ditampilkan 2 desimal; presisi internal dipertahankan sampai agregasi selesai.
- Tidak ada secret, kredensial, API key, atau data pribadi di repo.
- Tidak ada tindakan berbiaya; FULL STOP bila Big Pickle/Codespaces gratis tidak tersedia (lihat `AGENTS.md`).

## 6. Dataset dan variabel
- Berkas: `data/dataset_synthetic.csv`, tepat **30 baris data** + 1 header; `data_origin = SYNTHETIC`, `seed = 42`.
| Kolom | Tipe/satuan | Wajib | Peran |
|---|---|---|---|
| `id` | string, unik (`K04-01`..`K04-30`) | ya | Identitas & tie-break |
| `nama` | string, titik/penerima fiktif | ya | Kunci pencarian |
| `volume_tersedia_l_per_hari` | number, liter/hari, >= 0 | ya | M1 BENEFIT |
| `indeks_kualitas_simulasi_0_100` | number, 0–100 | ya | M1 BENEFIT (sintetis) |
| `kontinuitas_jam_per_hari` | number, jam/hari, 0–24 | ya | M1 BENEFIT |
| `kebutuhan_air_l_per_hari` | number, liter/hari, >= 0 | ya | M2 URGENCY |
| `jarak_distribusi_km` | number, km, >= 0 | ya | M2 COST |
| `status` | enum `VALID`/`DATA_INCOMPLETE`/`INVALID` | ya | Filter hitung/ranking |
| `data_origin`, `seed` | string, int | ya | Penanda reproducible |
- Kolom turunan: `defisit = max(0, kebutuhan - volume_tersedia)` (liter/hari, URGENCY), dihitung aplikasi.

## 7. Spesifikasi indikator dan formula (bobot tidak diubah)
**M1 — Pemantauan**
| Indikator | Bobot | Satuan | Arah | Rubrik |
|---|---:|---|---|---|
| Volume air tersedia | 40% | liter/hari | BENEFIT | Volume lebih tinggi = skor lebih tinggi; dibaca bersama kebutuhan |
| Indeks kualitas air simulasi | 35% | skor 0–100 | BENEFIT | Indeks sintetis dipakai langsung, bukan hasil lab/standar air minum |
| Kontinuitas pasokan | 25% | jam/hari | BENEFIT | Jam lebih tinggi = skor lebih tinggi |

`M1 = 0.40*scoreVolume + 0.35*scoreKualitas + 0.25*scoreKontinuitas` (total 100%).

**M2 — Distribusi**
| Indikator | Bobot | Satuan | Arah | Rubrik |
|---|---:|---|---|---|
| Kebutuhan air penerima | 45% | liter/hari | URGENCY | Kebutuhan lebih besar = prioritas lebih tinggi |
| Defisit kebutuhan | 30% | liter/hari | URGENCY | `max(0, kebutuhan - volume)`; defisit lebih besar = skor lebih tinggi |
| Jarak distribusi | 25% | km | COST | Jarak lebih pendek = skor lebih tinggi |

`M2 = 0.45*scoreKebutuhan + 0.30*scoreDefisit + 0.25*scoreJarak` (total 100%).

**Konversi skor (0–100):**
- BENEFIT / URGENCY: `score = 100*(x - min)/(max - min)`.
- COST: `score = 100*(max - x)/(max - min)`.
- Jika `max == min`: `score = 50` untuk seluruh record VALID pada indikator itu, dan alasan dicatat di output/log.
- Ordinal (jika dipakai): urgency level 0–4 → 0, 25, 50, 75, 100; cost level 0–4 → 100, 75, 50, 25, 0. Indikator K04 saat ini numerik.
- Normalisasi hanya di antara record VALID dalam satu dataset dan satu skenario; skor tidak dibandingkan lintas kelompok seolah skala mentahnya sama.

## 8. Status data
| Status | Definisi | Perlakuan |
|---|---|---|
| `VALID` | Semua field wajib ada dan dalam rentang | Dinormalisasi, diagregasi, dan masuk ranking |
| `DATA_INCOMPLETE` | Ada field wajib kosong/tidak diketahui; **bukan 0** | Ditampilkan dengan alasan, tidak dihitung/diranking |
| `INVALID` | Ada nilai di luar rentang atau format tidak valid | Ditampilkan dengan alasan, tidak dihitung/diranking |

## 9. IPO keseluruhan
| Komponen | Isi |
|---|---|
| **Input** | Perintah menu; dataset sintetis seed 42 atau file CSV; field record; kunci pencarian (ID/nama); aksi CRUD; perintah undo/simpan. |
| **Proses** | Inisialisasi linked list kosong → muat/generate 30 record → validasi status → hitung defisit → normalisasi min–maks per indikator pada VALID → skor indikator → agregasi M1/M2 → `S` → ranking Selection Sort → Linear Search → CRUD via pointer → push/pop stack undo → tulis file/laporan. |
| **Output** | Tabel 30 record + status/alasan; M1/M2/S (2 desimal); ranking prioritas; hasil pencarian; pesan validasi/error; file CSV; laporan ranking; konfirmasi undo. |

### IPO per modul
| Modul | Input | Proses | Output |
|---|---|---|---|
| M1 | volume, indeks kualitas, kontinuitas dari record VALID | Validasi → min/max → normalisasi BENEFIT → agregasi 40/35/25 | `scoreVolume`, `scoreKualitas`, `scoreKontinuitas`, `m1` |
| M2 | kebutuhan, volume (untuk defisit), jarak dari record VALID | Hitung defisit → min/max → URGENCY (=BENEFIT) dan COST → agregasi 45/30/25 | `scoreKebutuhan`, `scoreDefisit`, `scoreJarak`, `m2` |
| Agregasi akhir | `m1`, `m2` record VALID | `S = 0.50*m1 + 0.50*m2` (tanpa pembulatan internal) | `s` per record VALID |
| Ranking | array record VALID | Selection Sort manual: S desc → M1 desc → ID asc | Urutan prioritas deterministik |
| Pencarian | linked list + kunci ID/nama | Traversal pointer, bandingkan tiap node | Node ditemukan atau tidak |
| Riwayat/undo | aksi ADD/UPDATE/DELETE + snapshot | Push ke stack LIFO; pop saat undo | Data kembali ke kondisi sebelumnya |
| File | path CSV / data aktif | Parser validasi + load transaksional; escaping saat simpan | Data tersimpan/muat; laporan + alasan non-VALID |

## 10. Pemetaan enam materi wajib
| Materi | Wujud nyata di K04 |
|---|---|
| Sorting manual | Selection Sort ranking record VALID (S desc, M1 desc, ID asc) |
| Searching manual | Linear Search berdasarkan `id` atau `nama` pada linked list |
| Pointer | `Node* head`, traversal `cur = cur->next`, update/hapus lewat pointer |
| Linked List manual | `Node { Candidate data; Node* next; }` + CRUD dinamis |
| Stack LIFO manual | `ActionStack` berisi `Action{before, after, type}`; push/pop undo |
| Call Stack | Rantai pemanggilan `menu → hitungSkor → calculateScores → calculateM1/M2 → normalizeScore` (frame fungsi runtime C++, bukan struktur buatan) |

## 11. Risiko dan asumsi
- Risiko: normalisasi memakai min–maks yang termasuk non-VALID; DATA_INCOMPLETE dianggap 0; pembulatan sebelum agregasi; kebocoran memori node; undo saat stack kosong; ketidaksesuaian demo web versus C++.
- Mitigasi: filter VALID sebelum normalisasi; status + alasan eksplisit; presisi `double` internal; `delete` node saat hapus/keluar; cek `isEmpty` sebelum pop; uji parity C++/JS.
- Asumsi: kategori/ambang tambahan tidak ditambahkan tanpa persetujuan; tie-break mengikuti implementasi tahap 05 (`S desc → M1 desc → ID asc`), menggantikan draf awal `docs/design.md`.

## 12. Acceptance criteria dokumen tahap 01
- [x] `README.md` dan prompt 01/02 dibaca; tema dan kode kelompok sesuai K04.
- [x] Kebutuhan fungsional/nonfungsional, status data, dan IPO tercantum.
- [x] Indikator, satuan, bobot, arah, dan formula disalin tanpa mengubah bobot.
- [x] Pemetaan enam materi wajib ada.
- [x] Tidak ada source code aplikasi yang ditulis; build/test: **NOT RUN** (tahap dokumentasi).
