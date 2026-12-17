# Metode M1 — Pemantauan (K04)

## Tujuan
M1 menilai kondisi pemantauan titik air bersih secara simulasi berdasarkan 3 indikator numerik. Hasil M1 dipakai sebagai komponen skor akhir: `S = 0.50*M1 + 0.50*M2`.

## Indikator, Bobot, Arah

| Indikator | Field | Bobot | Satuan | Arah | Rentang valid |
|---|---|---:|---|---|---|
| Volume air tersedia | `volumeTersedia` | 40% | liter/hari | BENEFIT | >= 0 |
| Indeks kualitas air simulasi | `indeksKualitas` | 35% | skor 0–100 | BENEFIT | 0–100 |
| Kontinuitas pasokan | `kontinuitas` | 25% | jam/hari | BENEFIT | 0–24 |

Total bobot M1 = 40 + 35 + 25 = **100%**.

## Rumus Konversi Skor Indikator (0–100)

Normalisasi min-maks dilakukan pada **record VALID saja** dalam satu dataset/skenario yang sama.

- BENEFIT: `score = 100 * (x - min) / (max - min)`
- COST: `score = 100 * (max - x) / (max - min)` (tidak dipakai di M1; dipakai di M2 untuk jarak)
- URGENCY: diperlakukan seperti BENEFIT (nilai lebih besar = prioritas lebih tinggi; dipakai di M2)

Aturan khusus:
- Jika `max == min` untuk suatu indikator, semua record VALID mendapat skor **50** untuk indikator itu (diterapkan agar tidak ada pembagian nol; tidak mengklaim perbedaan yang tidak ada).
- Skor indikator disimpan dengan presisi internal (`double`), **tidak dibulatkan sebelum agregasi**. Pembulatan 2 desimal hanya untuk tampilan.

## Rumus Agregasi M1

`M1 = 0.40 * scoreVolume + 0.35 * scoreKualitas + 0.25 * scoreKontinuitas`

Bobot ditulis sebagai proporsi (bobot/100). Karena semua skor indikator 0–100, M1 juga 0–100.

## Implementasi (fungsi terpisah, mudah diuji)

Lokasi: `src/algorithms.h`, `src/algorithms.cpp`.

- `normalizeScore(x, minVal, maxVal, higherIsBetter)` — konversi umum benefit/cost + aturan `max==min`.
- `scoreVolumeTersedia(volume, minVal, maxVal)` — indikator M1 (BENEFIT).
- `scoreIndeksKualitas(indeks, minVal, maxVal)` — indikator M1 (BENEFIT).
- `scoreKontinuitas(jam, minVal, maxVal)` — indikator M1 (BENEFIT).
- `calculateM1Score(scoreVolume, scoreKualitas, scoreKontinuitas)` — agregasi bobot M1.
- `collectMinMax(...)` — ambil min/max hanya dari record `VALID`.
- `calculateM1(...)` (internal) memanggil fungsi indikator di atas per record VALID.

## Contoh Perhitungan Manual

Dataset contoh (min/max dihitung dari record VALID dalam skenario yang sama):

| ID | Volume (L/hari) | Kualitas (0–100) | Kontinuitas (jam/hari) |
|---|---:|---:|---:|
| A | 500 | 40 | 0 |
| B | 1500 | 80 | 18 |
| C | 2500 | 90 | 24 |

Min/max: volume 500–2500, kualitas 40–90, kontinuitas 0–24.

Untuk record B (`volume=1500`, `kualitas=80`, `kontinuitas=18`):

- `scoreVolume = 100 * (1500 - 500) / (2500 - 500) = 100 * 1000 / 2000 = 50.00`
- `scoreKualitas = 100 * (80 - 40) / (90 - 40) = 100 * 40 / 50 = 80.00`
- `scoreKontinuitas = 100 * (18 - 0) / (24 - 0) = 100 * 18 / 24 = 75.00`
- `M1 = 0.40*50.00 + 0.35*80.00 + 0.25*75.00 = 20.00 + 28.00 + 18.75 = 66.75`

Hasil tampilan: M1 = **66.75** (2 desimal), nilai internal tetap presisi penuh.

## Penanganan Data Kosong / Tidak Valid / Kategori

- Field wajib kosong/tidak diketahui => `DATA_INCOMPLETE` (bukan skor 0).
- Nilai di luar rentang (mis. volume < 0, kualitas < 0 atau > 100, kontinuitas < 0 atau > 24) => `INVALID`.
- Record `DATA_INCOMPLETE`/`INVALID` **tidak masuk** normalisasi min/max, tidak dihitung M1/M2/S, dan tidak masuk ranking.
- Indikator M1 K04 adalah numerik (bukan kategori/ordinal). Jika ada input kategori/teks tidak dikenal untuk field numerik, parsing/validasi menolak sebagai `DATA_INCOMPLETE` atau `INVALID` sesuai kondisi; tidak ada angka default diam-diam.

## Asumsi & Keterbatasan

- Indeks kualitas air adalah **skor simulasi 0–100**, bukan hasil uji laboratorium, bukan parameter kesehatan, dan bukan standar air minum.
- Normalisasi min-maks bersifat relatif terhadap dataset/skenario yang sama; skor tidak dibandingkan lintas dataset yang berbeda.
- Formula/bobot adalah simulasi UAS dari spesifikasi K04; bukan kebijakan operasional atau bukti empiris.
- M1 tidak memasukkan faktor biaya/distribusi (itu bagian M2).
