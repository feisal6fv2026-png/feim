# Catatan Tahap 04 — Pointer, Linked List Manual, CRUD (K04)

## Struktur
- `struct Candidate` (`src/candidate.h`): menyimpan field K04 (id, nama, volume, indeks kualitas, kontinuitas, kebutuhan, defisit, jarak, status, alasan, skor).
- `struct Node` (`src/linked_list.h`): `Candidate data; Node* next;` (singly linked list manual).
- `head` bertipe `Node*`, awal `nullptr` (list kosong).

## Pointer & alamat (konseptual)
- `head` menyimpan alamat node pertama (atau `nullptr`).
- `cur->next` menyimpan alamat node berikutnya; node terakhir menunjuk `nullptr`.
- Traversal: `Node* cur = head; while (cur != nullptr) { ...; cur = cur->next; }`
- Insert: `new Node(c)` mengalokasikan node di heap; pointer `next` dihubungkan.
- Delete: simpan `prev` dan `cur`; relink `prev->next = cur->next`; lalu `delete cur; cur=nullptr;` untuk cegah dangling pointer.
- Clear: loop delete semua node, set `head=nullptr`.
- Pemeriksaan `nullptr` dilakukan sebelum dereference (list kosong, tidak ditemukan, akhir list).

## Operasi & kompleksitas (n = jumlah node)
| Operasi | Kompleksitas | Catatan |
|---|---:|---|
| `insertBack` | O(n) | tanpa tail pointer; traversal ke akhir |
| `insertFront` | O(1) | sambung sebelum head |
| `displayList` / traversal | O(n) | kunjungi tiap node |
| `findById` / `idExists` | O(n) | linear scan |
| `updateById` | O(n) | cari lalu update data |
| `deleteById` (awal/tengah/akhir) | O(n) | cari node + relink |
| `countNodes` | O(n) | traversal |
| `clearList` | O(n) | delete tiap node |

## CRUD (K04)
- Create: insert node (cek ID duplikat dulu).
- Read: traverse/display, find by ID.
- Update: cari ID lalu ganti field (dengan validasi).
- Delete: hapus node awal/tengah/akhir, aman saat kosong/tidak ditemukan.

## Validasi muat CSV
- `loadCsvToList` membaca `data/dataset_synthetic.csv` (header + 30 baris).
- Validasi: header, jumlah kolom, parse numerik ketat, rentang K04, data_origin=SYNTHETIC, seed=42, status dikenal, ID unik.
- Jika satu baris gagal parse/validasi: laporkan nomor baris + alasan, `clearList`, tidak memasukkan record parsial.

## Bukti uji (aktual)
- Build: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_linked_list.cpp src/linked_list.cpp src/utils.cpp -o /tmp/test_linked_list` (EXIT 0).
- Run: `/tmp/test_linked_list` => PASS semua skenario: list kosong, 1 node, banyak node, delete awal/tengah/akhir/hapus semua, ID duplikat, ID tidak ditemukan, load CSV 30 row valid, baris CSV buruk ditolak tanpa partial load, ID duplikat CSV ditolak.

## Catatan ketidaksesuaian instruksi
- Teks prompt tahap 04 menyebut "CRUD sesuai spesifikasi K02" (kemungkinan salah ketik template). Implementasi mengikuti spesifikasi proyek ini: **K04 Pemantauan dan Distribusi Air Bersih**.
