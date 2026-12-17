# 02_desain.md — Struktur Data, Rancangan Fungsi, dan Flowchart (K04)

> Tahap 02 (dokumentasi desain). Berdasarkan `01_analisis.md`, `PROJECT_SPEC.md`, prompt `02_desain_ipo_flowchart.md`, dan `docs/data_dictionary.md`.
> **Belum ada source code yang ditulis pada dokumen ini**; build/test dinyatakan **NOT RUN** untuk tahap desain.

## 1. Struktur data

### 1.1 `Candidate` — payload satu record
| Field | Tipe logis | Keterangan |
|---|---|---|
| `id`, `nama` | string | Identitas unik dan nama titik/penerima fiktif |
| `volumeTersedia` | double | liter/hari, M1 BENEFIT |
| `indeksKualitas` | double | 0–100 sintetis, M1 BENEFIT |
| `kontinuitas` | double | jam/hari 0–24, M1 BENEFIT |
| `kebutuhan` | double | liter/hari, M2 URGENCY |
| `defisit` | double | turunan `max(0, kebutuhan - volumeTersedia)`, M2 URGENCY |
| `jarak` | double | km, M2 COST |
| `status` | enum | `VALID`, `DATA_INCOMPLETE`, `INVALID` |
| `alasanStatus` | string | Penjelasan bila tidak VALID |
| `scoreVolume`, `scoreKualitas`, `scoreKontinuitas` | double | Skor indikator M1 0–100 |
| `scoreKebutuhan`, `scoreDefisit`, `scoreJarak` | double | Skor indikator M2 0–100 |
| `m1`, `m2`, `s` | double | Skor modul dan akhir; presisi penuh disimpan |

Aturan representasi: field wajib yang kosong/tidak diketahui ditandai sebagai `DATA_INCOMPLETE` (bukan 0). Skor disimpan sebagai `double` tanpa pembulatan; pembulatan 2 desimal hanya saat ditampilkan.

### 1.2 `Node` — linked list manual
- `Node` berisi `Candidate data` dan penunjuk `Node* next`.
- `head` (`Node*`) menunjuk node pertama; `nullptr` berarti list kosong.
- Tanpa `std::list`; traversal memakai pointer `cur = cur->next`.
- Penambahan, update, dan penghapusan mengubah tautan pointer secara eksplisit; node dihapus dibebaskan memori agar tidak bocor.

### 1.3 `Action` dan `ActionStack` — stack LIFO manual
| Struktur | Field | Keterangan |
|---|---|---|
| `Action` | `type` | `ADD`, `UPDATE`, `DELETE_REC` |
| | `before`, `after` | Snapshot record sebelum/sesudah aksi |
| | `description` | Teks ringkas untuk riwayat |
| `ActionStack` | `items[MAX]` | Array tetap berisi aksi |
| | `top` | Indeks teratas; `-1` berarti kosong |

- Operasi: `initStack`, `isEmpty`, `isFull`, `stackSize`, `push`, `pop`, `peek`, `printStack`.
- `push` saat aksi CRUD; `pop` saat undo; `peek` hanya membaca aksi teratas.
- Tanpa `std::stack`. Undo saat kosong ditolak dengan pesan, bukan dibuat nullptr.

### 1.4 `MinMax` dan array ranking
- `MinMax`: pasangan minimum–maksimum untuk enam indikator (volume, kualitas, kontinuitas, kebutuhan, defisit, jarak) plus penanda sudah diinisialisasi.
- Array ranking: menampung salinan `Candidate` berstatus `VALID` untuk diurutkan Selection Sort; linked list sumber tetap tidak diubah.
- Konstanta kapasitas stack dan array ranking mengikuti batas dataset (30 record) dengan ruang untuk aksi tambahan.

## 2. Rancangan fungsi (tanpa source code)

| Grup | Fungsi logis | Input → Output | Ringkasan langkah | Kompleksitas |
|---|---|---|---|---|
| Validasi | `validateRecord` | field mentah → `status` + alasan | Cek kelengkapan → cek rentang → tetapkan status; kosong ≠ 0 | O(1) per record |
| Validasi | `hitungDefisit` | kebutuhan, volume → defisit | `max(0, kebutuhan - volume)` | O(1) |
| Normalisasi | `collectMinMax` | `head` → `MinMax` | Traversal VALID, perbarui min/max per indikator | O(n) |
| Normalisasi | `normalizeScore` | `x, min, max, arah` → skor 0–100 | BENEFIT/URGENCY naik, COST turun; `max == min` → 50 | O(1) |
| M1 | `scoreVolumeTersedia`, `scoreIndeksKualitas`, `scoreKontinuitas` | nilai + min/max → skor | Panggil `normalizeScore` dengan arah BENEFIT | O(1) |
| M1 | `calculateM1Score` | 3 skor → `m1` | `0.40*vol + 0.35*kualitas + 0.25*kontinuitas` | O(1) |
| M2 | `scoreKebutuhanAir`, `scoreDefisitKebutuhan`, `scoreJarakDistribusi` | nilai + min/max → skor | URGENCY seperti BENEFIT; jarak COST | O(1) |
| M2 | `calculateM2Score` | 3 skor → `m2` | `0.45*kebutuhan + 0.30*defisit + 0.25*jarak` | O(1) |
| Agregasi | `calculateScores` | `head` → skor terisi di node | Kumpulkan min/max → skor indikator → M1/M2 → `S` | O(n) |
| Ranking | `collectValidToArray` | `head` → array + jumlah VALID | Salin hanya record `VALID` | O(n) |
| Ranking | `isBetterRanking` | dua record → boolean | Bandingkan S desc → M1 desc → ID asc | O(1) |
| Ranking | `selectionSortRanking` | array, n → array terurut | Cari indeks terbaik di sisa array, tukar | O(n²) |
| Ranking | `buildRanking`, `showRanking` | `head` → tabel ranking | Kumpulkan VALID → hitung → sort → tampil 2 desimal | O(n²) |
| Pencarian | `linearSearchById`, `linearSearchByNama` | `head`, kunci → `Node*` | Traversal dari head, bandingkan tiap node | O(n) |
| Linked list | `insertBack`, `insertFront` | `head`, record → `head` | Alokasi node, sambung pointer; cek duplikat ID di caller | O(n)/O(1) |
| Linked list | `updateById`, `deleteById` | `head`, ID → status | Telusuri dengan `prev`/`cur`; update data atau relink lalu `delete` | O(n) |
| Linked list | `clearList`, `countNodes`, `idExists` | `head` → hasil | Traversal/bebasan node | O(n) |
| Stack | `push`, `pop`, `peek`, `isEmpty`, `isFull` | stack, aksi → aksi | Indeks `top` diubah LIFO; penuh/kosong ditolak aman | O(1) |
| File | `loadCSV` | path → linked list baru | Buka file → cek header → parsing 10 kolom → validasi → ganti data hanya jika sukses | O(n) |
| File | `saveCSV`, `saveReport` | data/array ranking + path → file | Escaping kutip/koma, tulis presisi penuh; laporan memuat alasan non-VALID | O(n) |
| Menu | `jalankanMenu`, `doHitung`, `doUndo` | pilihan user → aksi/keluaran | Validasi input; tandai skor perlu dihitung ulang setelah perubahan data | O(1) + aksi |

Rantai **call stack** nyata (frame fungsi runtime C++): `main → jalankanMenu → doHitung → calculateScores → collectMinMax → normalizeScore`, lalu `calculateScores → calculateM1 → scoreVolumeTersedia/scoreIndeksKualitas/scoreKontinuitas` dan `calculateScores → calculateM2 → hitungDefisit → scoreKebutuhanAir/scoreDefisitKebutuhan/scoreJarakDistribusi`. Frame kembali secara LIFO saat fungsi selesai; `ActionStack` adalah struktur data terpisah untuk undo, bukan pengganti call stack.

## 3. Validasi dan error handling
| Kasus | Penanganan |
|---|---|
| Field wajib kosong/tidak diketahui | `DATA_INCOMPLETE` + alasan; tidak dihitung/diranking |
| Nilai di luar rentang/format salah | `INVALID` + alasan; tidak dihitung/diranking |
| `max == min` | Skor indikator = 50 untuk semua VALID; alasan dicatat |
| Dataset kosong / belum dimuat | Pesan informatif, kembali ke menu |
| Tidak ada record VALID | Pesan "tidak ada data VALID"; tidak pembagian nol |
| ID duplikat saat tambah / ID tidak ditemukan | Tolak dengan pesan jelas |
| Stack kosong saat undo / stack penuh saat push | Tolak aman, data dan skor tidak rusak |
| File tidak ada/rusak/kolom bukan 10 | Muat transaksional: data aktif tidak diganti |
| Input menu non-numerik/EOF | Bersihkan input, keluar aman |

## 4. Aturan ranking
- Hanya record `VALID` yang masuk array ranking.
- Kunci: `S` descending → tie-break `M1` descending → `ID` ascending (mengikuti implementasi tahap 05; menggantikan draf tie-break M2/defisit di `docs/design.md`).
- Normalisasi min–maks memakai dataset/skenario yang sama; tidak lintas kelompok.
- Skor internal tidak dibulatkan sebelum agregasi; tampilan 2 desimal.
- `DATA_INCOMPLETE`/`INVALID` ditampilkan terpisah dengan alasan, bukan diberi peringkat.

## 5. Kompleksitas ringkas
| Operasi | Waktu | Ruang tambahan | Catatan |
|---|---:|---:|---|
| Selection Sort ranking | O(n²) | O(n) untuk array salinan | Swap seluruh `Candidate` |
| Linear Search ID/nama | O(n) | O(1) | Berhenti saat ketemu |
| Traversal/CRUD linked list | O(n) | O(1) per node | Insert tail O(n) tanpa penunjuk tail |
| Collect min–max + hitung skor | O(n) | O(1) | Dua traversals tetap O(n) |
| Push/pop/peek stack | O(1) | O(1) | Array tetap dengan indeks `top` |
| Muat/simpan CSV | O(n) | O(n) | Parsing + escaping per baris |

## 6. Flowchart Mermaid

### 6.1 Alur utama aplikasi
```mermaid
flowchart TD
    A["Mulai"] --> B["Inisialisasi head kosong dan stack kosong"]
    B --> C{"Pilihan menu"}
    C -->|1 Muat CSV| D["Baca CSV dan validasi tiap baris"]
    D --> E{"Semua baris diterima?"}
    E -->|Ya| F["Ganti data aktif secara transaksional"]
    E -->|Tidak| G["Tolak muat, data aktif tetap"]
    F --> C
    G --> C
    C -->|2 Tampil| H["Traversal linked list, tampil status"]
    H --> C
    C -->|3 4 5 CRUD| I["Operasi pointer linked list"]
    I --> J["Push aksi ke stack LIFO"]
    J --> C
    C -->|6 Hitung skor| K["Validasi VALID lalu hitung M1 M2 S"]
    K --> C
    C -->|7 Ranking| L["Selection Sort array VALID"]
    L --> C
    C -->|8 Cari| M["Linear Search ID atau nama"]
    M --> C
    C -->|9 Riwayat undo| N["Pop aksi dan pulihkan data"]
    N --> C
    C -->|10 11 Simpan| O["Tulis CSV atau laporan"]
    O --> C
    C -->|0 Keluar| P["Bebaskan node dan selesai"]
```

### 6.2 Input dan validasi status
```mermaid
flowchart TD
    A["Terima field record"] --> B{"Ada field wajib kosong?"}
    B -->|Ya| C["Status DATA_INCOMPLETE dan simpan alasan"]
    B -->|Tidak| D{"Rentang dan format valid?"}
    D -->|Tidak| E["Status INVALID dan simpan alasan"]
    D -->|Ya| F["Status VALID"]
    C --> G["Tampilkan dengan alasan, tidak dihitung"]
    E --> G
    F --> H["Hitung defisit maksimum antara nol dan kebutuhan dikurangi volume"]
    H --> I["Masuk normalisasi dan ranking"]
```

### 6.3 Perhitungan skor M1, M2, dan S
```mermaid
flowchart TD
    A["Mulai hitung skor"] --> B["Kumpulkan record VALID"]
    B --> C{"Ada record VALID?"}
    C -->|Tidak| D["Pesan tidak ada data VALID"]
    C -->|Ya| E["Kumpulkan min maks enam indikator"]
    E --> F["Untuk tiap VALID normalisasi BENEFIT URGENCY COST"]
    F --> G{"max sama dengan min?"}
    G -->|Ya| H["Skor indikator lima puluh"]
    G -->|Tidak| I["Skor 0 sampai 100 dari posisi x dalam rentang"]
    H --> J["Agregasi M1 bobot 40 35 25"]
    I --> J
    J --> K["Agregasi M2 bobot 45 30 25"]
    K --> L["S separuh M1 ditambah separuh M2"]
    L --> M["Simpan presisi internal, tampil dua desimal"]
```

### 6.4 Sorting dan ranking manual
```mermaid
flowchart TD
    A["Salin record VALID ke array"] --> B["i mulai dari nol"]
    B --> C{"i kurang dari n dikurangi satu?"}
    C -->|Tidak| Z["Selesai, array terurut"]
    C -->|Ya| D["minIdx = i"]
    D --> E["j = i ditambah satu"]
    E --> F{"j kurang dari n?"}
    F -->|Tidak| G{"minIdx berbeda dari i?"}
    F -->|Ya| H{"elemen j lebih baik dari elemen minIdx?"}
    H -->|Ya| I["minIdx = j"]
    H -->|Tidak| J["j ditambah satu"]
    I --> J
    J --> F
    G -->|Ya| K["Tukar elemen i dan minIdx"]
    G -->|Tidak| L["i ditambah satu"]
    K --> L
    L --> B
```
Pembanding `isBetterRanking`: `S` lebih besar menang; jika sama, `M1` lebih besar menang; jika masih sama, `ID` secara ascending menang.

### 6.5 Pencarian Linear Search
```mermaid
flowchart TD
    A["Terima kunci ID atau nama"] --> B["cur menunjuk head"]
    B --> C{"cur kosong?"}
    C -->|Ya| D["Kembalikan tidak ditemukan"]
    C -->|Tidak| E{"kunci cocok dengan data cur?"}
    E -->|Ya| F["Kembalikan pointer node"]
    E -->|Tidak| G["cur menjadi cur titik next"]
    G --> C
```

### 6.6 CRUD linked list dan undo stack
```mermaid
flowchart TD
    A["Perintah CRUD"] --> B{"Jenis aksi"}
    B -->|Tambah| C{"ID sudah ada?"}
    C -->|Ya| X["Tolak dengan pesan"]
    C -->|Tidak| D["Alokasi node baru dan sambung ke list"]
    B -->|Ubah| E{"ID ditemukan?"}
    E -->|Tidak| X
    E -->|Ya| F["Simpan before, ubah data, simpan after"]
    B -->|Hapus| G{"ID ditemukan?"}
    G -->|Tidak| X
    G -->|Ya| H["Simpan before, relink pointer, bebas node"]
    D --> I["Push Action ke stack LIFO"]
    F --> I
    H --> I
    I --> J{"Undo diminta?"}
    J -->|Ya| K{"Stack kosong?"}
    K -->|Ya| L["Pesan riwayat kosong, skor tidak berubah"]
    K -->|Tidak| M["Pop aksi dan pulihkan kondisi sebelum aksi"]
    J -->|Tidak| N["Lanjut ke menu"]
```

### 6.7 Penyimpanan dan pemuatan file
```mermaid
flowchart TD
    A["Perintah simpan atau muat"] --> B{"Jenis perintah"}
    B -->|Muat| C["Buka file CSV"]
    C --> D{"File terbuka dan header benar?"}
    D -->|Tidak| E["Pesan error, data aktif tidak diubah"]
    D -->|Ya| F["Parsing sepuluh kolom dan cek duplikat ID"]
    F --> G{"Semua baris diterima?"}
    G -->|Tidak| E
    G -->|Ya| H["Bersihkan list lama dan isi dari file"]
    B -->|Simpan CSV| I["Escaping kutip dan koma, tulis sepuluh kolom"]
    B -->|Simpan laporan| J["Tulis ranking VALID dan alasan non VALID"]
    I --> K["Konfirmasi tersimpan"]
    J --> K
```

## 7. Ketertelusuran enam materi wajib
| Materi | Bukti rancangan | Diagram terkait |
|---|---|---|
| Sorting manual | `selectionSortRanking`, `isBetterRanking` | 6.4 |
| Searching manual | `linearSearchById`, `linearSearchByNama` | 6.5 |
| Pointer | `head`, `cur`, `prev`, `next` pada CRUD | 6.1, 6.5, 6.6 |
| Linked List manual | `Node` + insert/update/delete | 6.6 |
| Stack LIFO manual | `ActionStack` push/pop/peek | 6.6 |
| Call Stack | Rantai `menu → calculateScores → calculateM1/M2 → normalizeScore` | 6.3 |

## 8. Status tahap desain
- File yang dibuat: `01_analisis.md`, `02_desain.md` (dokumentasi saja).
- Tidak ada implementasi atau perubahan source code pada tahap ini.
- Build/test: **NOT RUN** (sesuai instruksi "jangan menulis kode dulu").
