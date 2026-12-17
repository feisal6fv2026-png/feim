# Catatan Algoritma — Tahap 05 (K04)

## Ringkasan
- Sorting: **Selection Sort manual**, sortir array `Candidate` (seluruh record ditukar).
- Searching: **Linear Search manual** untuk `id` dan `nama`.
- Tidak using `std::sort`, `std::find`, `std::list`, `std::stack`.
- Tie-break sesuai prompt tahap 05: `S` menurun; jika sama `M1` menurun; jika masih sama `ID` menaik. (Catatan: desain tahap 02 sempat memakai `M2`/`defisit` sebagai tie-break; pada tahap 05 dipakai aturan eksplisit prompt: S -> M1 -> ID.)

## Lokasi kode (bukti)
- `src/algorithms.h` — deklarasi `normalizeScore`, `collectMinMax`, `calculateScores`, `collectValidToArray`, `isBetterRanking`, `selectionSortRanking`, `linearSearchById`, `linearSearchByNama`, `buildRanking`, `showRanking`.
- `src/algorithms.cpp` — implementasi.
- `tests/test_algorithms.cpp` — pengujian.
- `docs/design.md` (tahap 02) — rancangan fungsi bertingkat.

## Pseudocode

### normalizeScore
```
IF max == min: RETURN 50
IF higherIsBetter: RETURN 100*(x-min)/(max-min)
ELSE: RETURN 100*(max-x)/(max-min)
```

### collectMinMax(head)
```
inited=false
FOR cur=head; cur != NULL; cur=cur->next:
  IF cur.status == VALID:
     def=max(0, kebutuhan-volume)
     update min/max volume,kualitas,kontinuitas,kebutuhan,defisit,jarak
RETURN mm
```

### calculateScores(head)
```
mm = collectMinMax(head)
FOR cur=head; cur != NULL; cur=cur->next:
  IF cur.status == VALID:
     calculateM1(cur): skor volume/kualitas/kontinuitas (BENEFIT) -> M1=0.40*v+0.35*k+0.25*kont
     calculateM2(cur): defisit + skor kebutuhan/defisit (URGENCY), jarak (COST) -> M2=0.45*keb+0.30*def+0.25*jar
     S=0.50*M1+0.50*M2
  ELSE: nolkan skor (tidak diranking)
```

### selectionSortRanking(arr,n)
```
FOR i=0..n-2:
  best=i
  FOR j=i+1..n-1:
     IF isBetterRanking(arr[j], arr[best]): best=j
  IF best != i: SWAP whole record arr[i], arr[best]
```
`isBetterRanking(a,b)`: `a.s>b.s`, lalu `a.m1>b.m1`, lalu `a.id<b.id`.

### linearSearchById / ByNama
```
cur=head
WHILE cur != NULL:
  IF cur.field == key: RETURN cur
  cur=cur->next
RETURN NULL
```

### buildRanking(head)
```
calculateScores(head)              // level bawah call stack
n = collectValidToArray(head, arr) // hanya VALID
selectionSortRanking(arr,n)
```

## Trace Call Stack (runtime nyata, bukan struktur palsu)
Contoh pemanggilan menu ranking (alur direncanakan di `docs/design.md`):
```
showRanking(head)            // frame 1: tampilkan tabel
 -> buildRanking(head, arr, n)   // frame 2: siapkan data
    -> calculateScores(head)     // frame 3: hitung skor seluruh record
       -> collectMinMax(head)    // frame 4: kumpulkan min/max VALID
       -> calculateM1(c, mm)     // frame 4: agregasi M1
          -> normalizeScore(...) // frame 5: normalisasi per indikator
       -> calculateM2(c, mm)     // frame 4: agregasi M2
          -> normalizeScore(...) // frame 5
       -> calculateFinalScore(c) // frame 4: S=0.50M1+0.50M2
    -> collectValidToArray(head) // frame 3: salin record VALID
    -> selectionSortRanking(arr) // frame 3: urutkan
       -> isBetterRanking(a,b)   // frame 4: komparator + tie-break
 -> (kembali) cetak tabel ranking // frame 1
```
Frame keluar saat fungsi return (LIFO call stack mesin). `linearSearchById` dipanggil terpisah dari menu cari.

## Kompleksitas
| Fungsi | Waktu | Ruang | Catatan |
|---|---:|---:|---|
| `normalizeScore` | O(1) | O(1) |  |
| `collectMinMax` | O(n) | O(1) | sekali traversal linked list |
| `calculateScores` | O(n) | O(1) | satu pass + normalisasi O(1) tiap indikator |
| `collectValidToArray` | O(n) | O(n) | array berisi record VALID |
| `selectionSortRanking` | O(m^2) | O(1) tambahan | m = jumlah VALID, swap seluruh record O(1) |
| `isBetterRanking` | O(1) | O(1) |  |
| `linearSearchById`/`ByNama` | O(n) | O(1) |  |
| `buildRanking` | O(n + m^2) | O(m) |  |

## Bukti Pengujian (aktual)
- Build: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_algorithms.cpp src/algorithms.cpp src/linked_list.cpp src/utils.cpp -o /tmp/test_algorithms2` (EXIT 0).
- Run: `/tmp/test_algorithms2` (EXIT 0),Output:
```
== Test Algorithms K04 ==
[PASS] empty data
[PASS] single element (max==min => 50)
[PASS] reverse-order input sorted desc
[PASS] tie-break (S desc, M1 desc, ID asc)
[PASS] linear search found/not-found (ID & nama)
[PASS] real CSV 30 records sorted + search
ALL TESTS PASSED
```
- Catatan tie-break: sesuai instruksi tahap 05 (`S` desc, `M1` desc, `ID` asc). Jika dosen menetapkan aturan lain, ubah `isBetterRanking` + test.
