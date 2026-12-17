# Pemetaan 6 Materi RPS — K04

| Materi RPS | Lokasi file/fungsi | Bukti nyata | Cara demo |
|---|---|---|---|
| Sorting manual (Selection Sort) | `src/algorithms.cpp`: `isBetterRanking()`, `selectionSortRanking()`, `collectValidToArray()`; dipanggil `buildRanking()/showRanking()/doRanking()` | Swap seluruh `Candidate`; tie-break S desc, M1 desc, ID asc; tidak pakai `std::sort` | Menu 6 lalu 7 (ranking) |
| Searching manual (Linear Search) | `src/algorithms.cpp`: `linearSearchById()`, `linearSearchByNama()`; `src/main.cpp`: `doSearch()` | Loop node satu per satu sampai cocok/null; tidak pakai `std::find` | Menu 8 cari ID/Nama |
| Pointer | `src/linked_list.cpp`/`.h`: `Node*`, `Node*& head`, `new/delete`, traversal `cur=cur->next`; `src/main.cpp` memakai pointer node hasil search | Insert/delete/update via pointer; pointer aktif hasil search | CRUD menu 3/4/5, cari menu 8 |
| Linked list manual (singly) | `src/candidate.h` (data), `src/linked_list.h/.cpp`: `struct Node`, `insertBack/Front`, `findById`, `updateById`, `deleteById`, `clearList`, `displayList` | Tidak pakai `std::list`; node dialokasikan manual | Load 30 data, tampil, CRUD |
| Stack LIFO manual | `src/stack.h/.cpp`: `ActionStack` (array tetap MAX 200, top), `push/pop/peek/isEmpty/isFull/printStack`; `src/main.cpp`: `doAdd/Update/Delete/doUndo` | Aksi ADD/UPDATE/DELETE dipush; undo pop LIFO; overflow/kosong ditangani | Menu 3/4/5 lalu menu 9 (riwayat/undo) |
| Call stack (fungsi bertingkat) | `src/main.cpp` -> `doCalc()` -> `calculateScores()` -> `collectMinMax()/calculateM1()/calculateM2()/normalizeScore()`; juga menu->handler lain | Rantai pemanggilan runtime C++ (frame stack), bukan struktur data stack | Jalankan menu 6; jelaskan trace call |

## Bukti test terkait
- Sorting/search/call stack: `tests/test_algorithms.cpp` (PASS).
- Pointer/linked list/CRUD: `tests/test_linked_list.cpp` (PASS).
- Stack/file handling: `tests/test_stack_filehandling.cpp` (PASS).
- Integrasi menu/E2E: `tests/test_integration.cpp`, `tests/run_stage10.sh` (PASS).
