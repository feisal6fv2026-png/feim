# TEST_PARITY.md — C++17 vs Demo Web JS (K04)

Tujuan: memastikan rumus/logika inti demo web JS mencerminkan implementasi C++17.

## Batasan
- C++17 = implementasi utama (dijalankan/diuji). JS = demo statis browser (bukan binary C++, bukan backend).
- Parity ini dicek dengan menjalankan program C++ kecil (`/tmp/parity.cpp`) dan menjalankan `web/app.js` via Node (VM) pada data yang sama. **Bukan** uji browser manual oleh manusia.
- Status browser visual: **NOT RUN** (tidak ada bukti screenshot/browser interaktif otomatis di sini).

## Test Vector (aktual)

Dataset: `data/dataset_synthetic.csv` (30 record, seed 42). Min-max dihitung dari record VALID.

| ID | C++ M1 | JS M1 | C++ M2 | JS M2 | C++ S | JS S | C++ Status | JS Status | Hasil |
|---|---:|---:|---:|---:|---:|---:|---|---|---|
| K04-01 | 85.711155 | 85.711155 | 52.248913 | 52.248913 | 68.980034 | 68.980034 | VALID | VALID | PASS |
| K04-04 | 31.928991 | 31.928991 | 94.548611 | 94.548611 | 63.238801 | 63.238801 | VALID | VALID | PASS |
| K04-07 | 44.281796 | 44.281796 | 37.869151 | 37.869151 | 41.075474 | 41.075474 | VALID | VALID | PASS |
| K04-08 | 44.281796 | 44.281796 | 37.869151 | 37.869151 | 41.075474 | 41.075474 | VALID | VALID | PASS |
| K04-11 | 21.180370 | 21.180370 | 35.363508 | 35.363508 | 28.271939 | 28.271939 | VALID | VALID | PASS |

Kasus validasi/status:
| Kasus | C++ | JS | Hasil |
|---|---|---|---|
| volume negatif (-1) | INVALID (`nilai di luar rentang`) | INVALID (`nilai di luar rentang`) | PASS |
| field nama kosong | DATA_INCOMPLETE (`field wajib kosong`) | DATA_INCOMPLETE (`field wajib kosong`) | PASS |

## Ranking (top 5, sama)
C++ dan JS menghasilkan urutan sama:
1. K04-01 S=68.980034
2. K04-16 S=63.867677
3. K04-04 S=63.238801
4. K04-17 S=58.423222
5. K04-29 S=55.323680

Tie-break: S desc, M1 desc, ID asc (K04-07 sebelum K04-08) — sama.

## Pencarian (Linear Search)
| Query | C++ | JS | Hasil |
|---|---|---|---|
| ID `K04-04` | K04-04 | K04-04 | PASS |
| Nama `Titik_30` | K04-30 | K04-30 | PASS |
| ID `K04-99` | NOT_FOUND | NOT_FOUND | PASS |

## Bukti Eksekusi
- C++: compile+run `/tmp/parity.cpp` (EXIT:0) pada 2026-12-16, menggunakan `src/algorithms.cpp`, `src/utils.cpp`, `src/linked_list.cpp`.
- JS: `node` menjalankan `web/app.js` via VM (EXIT:0) dengan fungsi yang sama (normalize/minmax/score M1/M2/S/sort/search/validate).
- Selisih numerik: 0.000000 (pada presisi 6 desimal yang dibandingkan).

## Kesimpulan
- Parity logika perhitungan/validasi/ranking/search: **PASS** untuk test vector di atas.
- Parity UI browser manual: **NOT RUN**.
