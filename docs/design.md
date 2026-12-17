# Desain — K04 Pemantauan dan Distribusi Air Bersih

> Tahap 02. Dokumen desain (tanpa source code aplikasi). Acuan: `PROJECT_SPEC.md`, `01_analisis_spesifikasi.md`.

## 1. IPO Keseluruhan

| Komponen | Isi |
|---|---|
| **Input** | Perintah menu user; data sintetis (generate seed 42) atau muat file; data record (ID, nama titik/penerima, volume tersedia, indeks kualitas, kontinuitas, kebutuhan, jarak); kunci pencarian (ID/nama); aksi CRUD; perintah undo/simpan. |
| **Proses** | Inisialisasi linked list kosong -> generate/muat 30 record -> validasi tiap record (VALID/DATA_INCOMPLETE/INVALID) -> hitung defisit = max(0, kebutuhan-volume) untuk record VALID -> normalisasi min-maks per indikator pada record VALID (dataset/skenario sama) -> hitung skor indikator 0-100 -> agregasi M1, M2 -> hitung S = 0.50*M1 + 0.50*M2 -> tampilkan/ranking (Selection Sort desc S) -> cari (Linear Search) -> CRUD via pointer linked list -> push aksi ke stack / pop undo -> simpan/muat file. |
| **Output** | Tabel 30 record + status; skor M1/M2/S (tampil 2 desimal); ranking prioritas; hasil pencarian; pesan sukses/gagal/validasi; file data tersimpan; log/konfirmasi undo. |

Catatan: hanya record `VALID` masuk normalisasi, perhitungan, dan ranking. `DATA_INCOMPLETE`/`INVALID` ditampilkan dengan alasan, tidak diberi skor ranking.

## 2. IPO Per Modul

### 2.1 Modul M1 — Pemantauan

| Komponen | Isi |
|---|---|
| **Input** | Volume air tersedia (liter/hari, >=0), Indeks kualitas air simulasi (0-100), Kontinuitas pasokan (jam/hari, 0-24) dari record VALID. |
| **Proses** | Validasi rentang/kelengkapan -> kumpulkan min/max tiap indikator di antara record VALID -> normalisasi BENEFIT: `score = 100*(x-min)/(max-min)`; jika `max==min` maka 50 -> `M1 = 0.40*score_volume + 0.35*score_kualitas + 0.25*score_kontinuitas`. Presisi internal dipertahankan; pembulatan hanya saat tampil. |
| **Output** | Skor indikator M1 (0-100) dan nilai M1 per record VALID. |

### 2.2 Modul M2 — Distribusi

| Komponen | Isi |
|---|---|
| **Input** | Kebutuhan air penerima (liter/hari, >=0), Volume tersedia (untuk defisit), Jarak distribusi (km, >=0). Defisit turunan: `max(0, kebutuhan - volume_tersedia)`. |
| **Proses** | Validasi rentang/kelengkapan -> hitung defisit -> kumpulkan min/max indikator M2 di antara record VALID -> normalisasi URGENCY (kebutuhan, defisit) sebagai BENEFIT: `100*(x-min)/(max-min)`; COST (jarak): `100*(max-x)/(max-min)`; jika `max==min` maka 50 -> `M2 = 0.45*score_kebutuhan + 0.30*score_defisit + 0.25*score_jarak`. |
| **Output** | Skor indikator M2 (0-100) dan nilai M2 per record VALID. |

### 2.3 Agregasi Akhir

- `S = 0.50*M1 + 0.50*M2` (hanya record VALID; M1/M2 sudah skala 0-100).
- Bobot per modul total 100% (M1: 40+35+25; M2: 45+30+25). Bobot tidak diubah.

## 3. Struktur Data

### 3.1 `Candidate` (record data)

| Field | Tipe (rencana) | Keterangan |
|---|---|---|
| `id` | `string`/`char[]` | ID unik, mis. `K04-001` |
| `nama` | `string`/`char[]` | Nama titik/penerima fiktif |
| `volumeTersedia` | `double` | liter/hari (M1, BENEFIT) |
| `indeksKualitas` | `double` | 0-100 sintetis (M1, BENEFIT) |
| `kontinuitas` | `double` | jam/hari 0-24 (M1, BENEFIT) |
| `kebutuhan` | `double` | liter/hari (M2, URGENCY) |
| `defisit` | `double` | `max(0, kebutuhan-volumeTersedia)` (M2, URGENCY), dihitung saat validasi/hitung |
| `jarak` | `double` | km (M2, COST) |
| `status` | `enum`/`int` | `VALID`, `DATA_INCOMPLETE`, `INVALID` |
| `alasanStatus` | `string` | alasan kosong/invalid |
| `scoreVolume`, `scoreKualitas`, `scoreKontinuitas` | `double` | skor indikator M1 |
| `scoreKebutuhan`, `scoreDefisit`, `scoreJarak` | `double` | skor indikator M2 |
| `m1`, `m2`, `s` | `double` | skor modul dan akhir |

Catatan: field numerik yang "tidak diketahui" direpresentasikan dengan sentinel (mis. `NaN`/flag terpisah) agar bisa dibedakan dari 0 (DATA_INCOMPLETE bukan 0). Representasi final ditetapkan saat implementasi, tetapi aturan status tetap.

### 3.2 `Node` (Linked List manual)

```text
struct Node {
    Candidate data;   // payload record
    Node* next;       // pointer ke node berikutnya
};
```

- `head` (`Node*`) menunjuk node pertama; `nullptr` bila kosong.
- Tidak memakai `std::list`.

### 3.3 Stack LIFO manual (riwayat undo)

```text
struct Action {
    string type;      // "ADD" | "UPDATE" | "DELETE"
    Candidate before; // snapshot sebelum (untuk UPDATE/DELETE)
    Candidate after;  // snapshot sesudah (untuk ADD/UPDATE)
}
struct ActionStack {
    Action items[MAX]; // array tetap / kapasitas cukup
    int top;           // -1 jika kosong
}
```

- Operasi: `push`, `pop`, `peek`, `isEmpty`, `isFull` — O(1).
- Tidak memakai `std::stack`.

### 3.4 Penggunaan Pointer & Linked List

- `Node* head` sebagai entry point; traversal: `for (Node* cur = head; cur != nullptr; cur = cur->next)`.
- CRUD:
  - Tambah: alokasi `new Node`, isi data, sambung ke tail/head.
  - Ubah: cari node by ID (pointer `cur`), update `cur->data` lewat pointer.
  - Hapus: cari node dengan pointer `prev` dan `cur`, relink `prev->next = cur->next`, `delete cur`.
- Pointer juga dipakai untuk passing record ke fungsi hitung/validasi (`Candidate*`/`Candidate&`) agar tidak salin berlebihan dan perubahan tercermin.
- Semua memori `new` harus di-`delete` saat hapus/keluar (hindari leak).

## 4. Menu Aplikasi (rencana)

1. Generate dataset sintetis (30 record, seed 42)
2. Tampilkan semua data + status
3. Tambah record (CREATE)
4. Ubah record (UPDATE)
5. Hapus record (DELETE)
6. Cari record (Linear Search by ID/nama)
7. Hitung skor M1/M2/S (record VALID)
8. Tampilkan ranking (Selection Sort desc S)
9. Undo aksi terakhir (Stack LIFO)
10. Simpan data ke file
11. Muat data dari file
0. Keluar

Setelah aksi yang mengubah data (1,3,4,5,11), status skor/ranking ditandai "perlu hitung ulang".

## 5. Validasi & Error Handling

| Kasus | Penanganan |
|---|---|
| Field wajib kosong/tidak diketahui | Set `DATA_INCOMPLETE`, simpan alasan, jangan masuk hitung/ranking |
| Nilai di luar rentang (kualitas <0/>100, kontinuitas <0/>24, volume/kebutuhan/jarak <0, format salah) | Set `INVALID`, simpan alasan, jangan masuk hitung/ranking |
| `max == min` saat normalisasi | Skor indikator = 50 untuk semua record VALID pada indikator itu; catat di output/log |
| Dataset kosong / belum generate | Tampilkan pesan, kembali ke menu |
| Tidak ada record VALID saat hitung/ranking | Tampilkan pesan "tidak ada data VALID", jangan bagi nol |
| ID duplikat saat tambah | Tolak, pesan error |
| ID tidak ditemukan saat ubah/hapus/cari | Pesan "tidak ditemukan" |
| Undo saat stack kosong | Pesan "tidak ada aksi untuk di-undo" |
| Stack penuh | Tolak push dengan pesan (atau kebijakan jelas) |
| File tidak bisa dibuka | Pesan error, tidak crash; data di memori tetap aman |
| Input menu non-numerik/di luar opsi | Bersihkan input, minta ulang |
| Hapus node | Relink pointer benar, `delete` node, hindari dangling pointer |

## 6. Aturan Ranking

- Hanya record berstatus `VALID` yang masuk ranking.
- Kunci utama: `S` descending (lebih besar = prioritas lebih tinggi).
- Tie-breaker (deterministik): `M2` desc, lalu `defisit` desc, lalu `ID` asc.
- `DATA_INCOMPLETE` / `INVALID` ditampilkan terpisah (bukan di ranking) dengan alasan.
- Normalisasi min-maks dihitung dari record VALID dalam dataset/skenario yang sama; tidak dibandingkan lintas kelompok.
- Skor internal tidak dibulatkan sebelum agregasi; tampilan 2 desimal.

## 7. Pseudocode

### 7.1 Alur utama

```text
FUNCTION main():
    head <- NULL; stack.top <- -1; seed <- 42
    LOOP
        tampilkanMenu()
        pilih <- bacaPilihan()
        SWITCH pilih
            CASE 1: head <- generateDataset(head, 30, seed); tandaiPerluHitung()
            CASE 2: tampilkanSemua(head)
            CASE 3: tambahRecord(head, stack)
            CASE 4: ubahRecord(head, stack)
            CASE 5: hapusRecord(head, stack)
            CASE 6: menuCari(head)
            CASE 7: hitungSemuaSkor(head)
            CASE 8: ranking(head)
            CASE 9: undo(head, stack)
            CASE 10: simpanFile(head)
            CASE 11: head <- muatFile(head); tandaiPerluHitung()
            CASE 0: bersihkanList(head); EXIT
            DEFAULT: tampilkan "Pilihan tidak valid"
    END LOOP
```

### 7.2 Validasi record

```text
FUNCTION validasiRecord(r):
    r.alasan <- ""
    IF ada field wajib kosong/tidak diketahui:
        r.status <- DATA_INCOMPLETE; r.alasan <- "field ... kosong"; RETURN
    IF r.volumeTersedia < 0 OR r.kebutuhan < 0 OR r.jarak < 0
       OR r.indeksKualitas < 0 OR r.indeksKualitas > 100
       OR r.kontinuitas < 0 OR r.kontinuitas > 24:
        r.status <- INVALID; r.alasan <- "nilai di luar rentang"; RETURN
    r.defisit <- max(0, r.kebutuhan - r.volumeTersedia)
    r.status <- VALID
```

### 7.3 Hitung skor (call stack bertingkat)

```text
FUNCTION hitungSemuaSkor(head):            // level 1
    kumpulkanMinMax(head, minMax)           // level 2
    FOR cur <- head; cur != NULL; cur <- cur.next:
        IF cur.data.status == VALID:
            hitungM1(cur.data, minMax)      // level 2 -> normalisasi (level 3)
            hitungM2(cur.data, minMax)      // level 2 -> normalisasi (level 3)
            cur.data.s <- 0.50*cur.data.m1 + 0.50*cur.data.m2

FUNCTION normalisasi(x, min, max, arah):    // level 3
    IF max == min: RETURN 50
    IF arah == BENEFIT OR arah == URGENCY: RETURN 100*(x-min)/(max-min)
    IF arah == COST: RETURN 100*(max-x)/(max-min)

FUNCTION hitungM1(r, minMax):
    r.scoreVolume <- normalisasi(r.volumeTersedia, minMax.volMin, minMax.volMax, BENEFIT)
    r.scoreKualitas <- normalisasi(r.indeksKualitas, minMax.kualMin, minMax.kualMax, BENEFIT)
    r.scoreKontinuitas <- normalisasi(r.kontinuitas, minMax.kontMin, minMax.kontMax, BENEFIT)
    r.m1 <- 0.40*r.scoreVolume + 0.35*r.scoreKualitas + 0.25*r.scoreKontinuitas

FUNCTION hitungM2(r, minMax):
    r.scoreKebutuhan <- normalisasi(r.kebutuhan, minMax.kebMin, minMax.kebMax, URGENCY)
    r.scoreDefisit <- normalisasi(r.defisit, minMax.defMin, minMax.defMax, URGENCY)
    r.scoreJarak <- normalisasi(r.jarak, minMax.jarMin, minMax.jarMax, COST)
    r.m2 <- 0.45*r.scoreKebutuhan + 0.30*r.scoreDefisit + 0.25*r.scoreJarak
```

Call stack contoh: `main -> menu/hitungSemuaSkor -> hitungM1 -> normalisasi`.

### 7.4 Selection Sort ranking (desc S)

```text
FUNCTION selectionSortRanking(arr, n):  // arr = array pointer/index record VALID
    FOR i <- 0 TO n-2:
        best <- i
        FOR j <- i+1 TO n-1:
            IF lebihPrioritas(arr[j], arr[best]): best <- j
        SWAP(arr[i], arr[best])

FUNCTION lebihPrioritas(a, b):
    IF a.s != b.s: RETURN a.s > b.s
    IF a.m2 != b.m2: RETURN a.m2 > b.m2
    IF a.defisit != b.defisit: RETURN a.defisit > b.defisit
    RETURN a.id < b.id
```

### 7.5 Linear Search

```text
FUNCTION searchById(head, key):
    FOR cur <- head; cur != NULL; cur <- cur.next:
        IF cur.data.id == key: RETURN cur
    RETURN NULL

FUNCTION searchByName(head, key):
    FOR cur <- head; cur != NULL; cur <- cur.next:
        IF containsIgnoreCase(cur.data.nama, key): tampilkan cur.data
```

### 7.6 CRUD linked list (contoh hapus)

```text
FUNCTION hapusRecord(headRef, id, stack):
    prev <- NULL; cur <- headRef
    WHILE cur != NULL AND cur.data.id != id:
        prev <- cur; cur <- cur.next
    IF cur == NULL: tampilkan "ID tidak ditemukan"; RETURN
    push(stack, ACTION_DELETE, before=cur.data)
    IF prev == NULL: headRef <- cur.next
    ELSE prev.next <- cur.next
    DELETE cur
```

### 7.7 Stack undo

```text
FUNCTION push(stack, action): IF NOT isFull(stack): stack.top++; stack.items[top] <- action
FUNCTION pop(stack): IF NOT isEmpty(stack): action <- stack.items[top]; stack.top--; RETURN action
FUNCTION undo(headRef, stack):
    IF isEmpty(stack): tampilkan "tidak ada aksi"; RETURN
    a <- pop(stack)
    IF a.type == ADD: hapusById(headRef, a.after.id, tanpaPush)
    IF a.type == DELETE: insertRecord(headRef, a.before, tanpaPush)
    IF a.type == UPDATE: replaceById(headRef, a.before, tanpaPush)
```

### 7.8 Penyimpanan file

```text
FUNCTION simpanFile(head, path):
    buka file untuk tulis
    IF gagal: tampilkan error; RETURN
    tulis header
    FOR cur <- head; cur != NULL; cur <- cur.next:
        tulis baris CSV/TSV field cur.data
    tutup file

FUNCTION muatFile(headRef, path):
    buka file untuk baca
    IF gagal: tampilkan error; RETURN
    bersihkanList(headRef)
    FOR setiap baris data:
        parse -> Candidate r; validasiRecord(r); insertTail(headRef, r)
    tutup file
```

## 8. Flowchart Mermaid

### 8.1 Alur utama

```mermaid
flowchart TD
    A([Mulai]) --> B[Inisialisasi head=NULL, stack kosong, seed=42]
    B --> C[Tampilkan menu]
    C --> D{Pilihan}
    D -->|1| E[Generate 30 data sintetis]
    D -->|2| F[Tampilkan semua data + status]
    D -->|3| G[CRUD: Tambah]
    D -->|4| H[CRUD: Ubah]
    D -->|5| I[CRUD: Hapus]
    D -->|6| J[Cari record]
    D -->|7| K[Hitung skor M1/M2/S]
    D -->|8| L[Ranking]
    D -->|9| M[Undo]
    D -->|10| N[Simpan file]
    D -->|11| O[Muat file]
    D -->|0| P[Bersihkan list & keluar]
    D -->|lain| Q[Pesan pilihan tidak valid]
    E --> C
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> C
    M --> C
    N --> C
    O --> C
    Q --> C
    P --> Z([Selesai])
```

### 8.2 Input/validasi data

```mermaid
flowchart TD
    A([Input/Generate record]) --> B{Field wajib lengkap?}
    B -->|Tidak| C[Set DATA_INCOMPLETE + alasan]
    B -->|Ya| D{Nilai dalam rentang?}
    D -->|Tidak| E[Set INVALID + alasan]
    D -->|Ya| F[Hitung defisit=max(0,kebutuhan-volume)]
    F --> G[Set VALID]
    C --> H[Simpan ke linked list]
    E --> H
    G --> H
    H --> I([Selesai])
```

### 8.3 Hitung skor

```mermaid
flowchart TD
    A([Mulai hitung]) --> B{Ada record VALID?}
    B -->|Tidak| C[Tampilkan pesan: tidak ada data VALID]
    B -->|Ya| D[Kumpulkan min/max indikator dari record VALID]
    D --> E[Ambil node berikutnya]
    E --> F{Node NULL?}
    F -->|Ya| K([Selesai])
    F -->|Tidak| G{Status VALID?}
    G -->|Tidak| E
    G -->|Ya| H[Normalisasi indikator M1 & M2]
    H --> I[M1 = sigma bobot*skor; M2 = sigma bobot*skor]
    I --> J[S = 0.50*M1 + 0.50*M2]
    J --> E
    C --> K
```

### 8.4 Sorting/ranking

```mermaid
flowchart TD
    A([Mulai ranking]) --> B[Kumpulkan pointer record VALID ke array]
    B --> C{n > 0?}
    C -->|Tidak| D[Tampilkan: tidak ada record VALID]
    C -->|Ya| E[Selection Sort desc S + tie-breaker]
    E --> F[Tampilkan tabel ranking S/M1/M2]
    D --> G([Selesai])
    F --> G
```

### 8.5 Searching

```mermaid
flowchart TD
    A([Mulai cari]) --> B[Input kunci ID/nama]
    B --> C[cur = head]
    C --> D{cur == NULL?}
    D -->|Ya| E[Tampilkan: tidak ditemukan]
    D -->|Tidak| F{Cocok?}
    F -->|Ya| G[Tampilkan detail record]
    F -->|Tidak| H[cur = cur.next]
    H --> D
    E --> I([Selesai])
    G --> I
```

### 8.6 Penyimpanan (simpan/muat)

```mermaid
flowchart TD
    A([Mulai simpan/muat]) --> B{Mode}
    B -->|Simpan| C[Buka file tulis]
    C --> D{Berhasil?}
    D -->|Tidak| E[Pesan error file]
    D -->|Ya| F[Traversal linked list tulis tiap record]
    F --> G[Tutup file + pesan sukses]
    B -->|Muat| H[Buka file baca]
    H --> I{Berhasil?}
    I -->|Tidak| E
    I -->|Ya| J[Bersihkan list lama]
    J --> K[Parse baris -> validasi -> insert node]
    K --> L[Tutup file + pesan sukses]
    E --> M([Selesai])
    G --> M
    L --> M
```

## 9. Analisis Kompleksitas

Misal `n` = jumlah record (target 30), `m` = jumlah record VALID.

| Operasi | Kompleksitas Waktu | Ruang | Keterangan |
|---|---:|---:|---|
| Traversal/tampil semua (linked list) | O(n) | O(1) tambahan | Kunjungi tiap node sekali |
| Validasi semua record | O(n) | O(1) | Cek field per node |
| Kumpulkan min/max (record VALID) | O(n) | O(1) | Satu pass |
| Hitung skor semua | O(n) | O(1) | Satu pass setelah min/max |
| Selection Sort ranking | O(m^2) | O(m) untuk array pointer VALID | Dua loop bersarang; swap O(1) |
| Linear Search by ID/nama | O(n) | O(1) | Cek satu per satu sampai ketemu/akhir |
| Tambah node (tail, jika simpan tail) | O(1) / O(n) tanpa tail | O(1) | Alokasi 1 node |
| Ubah/hapus/cari by ID | O(n) | O(1) | Perlu traversal cari node |
| Push/pop/peek stack | O(1) | O(1) per aksi | Akses indeks top |
| Undo | O(1) untuk pop + O(n) untuk apply ke list | O(1) | Pop O(1), cari ID di list O(n) |
| Simpan file | O(n) | O(1) | Traversal tulis |
| Muat file | O(n) (+ parsing per baris) | O(n) | Buat node baru per record |

Catatan: dengan n=30, semua operasi sangat ringan; pemilihan Selection Sort/Linear Search sesuai kebutuhan pembelajaran (manual, mudah dibuktikan), bukan optimasi performa.

## 10. Ketertelusuran ke 6 Materi Wajib

- Selection Sort: bagian ranking (7.4, 8.4).
- Linear Search: pencarian ID/nama (7.5, 8.5).
- Pointer: `Node*`, `head`, `cur`, `prev`, relink delete (3.2, 3.4, 7.6).
- Linked List manual: node+next, CRUD (3.2, 7.6).
- Stack LIFO manual: push/pop/undo (3.3, 7.7).
- Call Stack: `main/menu -> hitungSemuaSkor -> hitungM1/hitungM2 -> normalisasi` (7.3).
