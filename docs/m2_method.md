# Metode M2 — Distribusi (K04)

## Tujuan
M2 menilai prioritas distribusi air bersih (simulasi) berdasarkan kebutuhan, defisit, dan jarak. Hasil M2 dipakai sebagai komponen skor akhir: `S = 0.50*M1 + 0.50*M2`.

## Indikator, Bobot, Arah

| Indikator | Sumber/field | Bobot | Satuan | Arah | Rentang valid |
|---|---|---:|---|---|---|
| Kebutuhan air penerima | `kebutuhan` | 45% | liter/hari | URGENCY | >= 0 |
| Defisit kebutuhan | turunan: `max(0, kebutuhan - volumeTersedia)` | 30% | liter/hari | URGENCY | >= 0 |
| Jarak distribusi | `jarak` | 25% | km | COST | >= 0 |

Total bobot M2 = 45 + 30 + 25 = **100%**.

Catatan kesesuaian: spesifikasi proyek K04 (PROJECT_SPEC/prompt 07 K04) menetapkan bobot 45/30/25. Ini yang diimplementasikan.

## Rumus Turunan

- `defisit = kebutuhan - volumeTersedia`
- Jika `defisit < 0` maka `defisit = 0` (`max(0, ...)`).
- Unit defisit: liter/hari (sama dengan kebutuhan dan volume).

Defisit dihitung dari variabel sumber (`kebutuhan`, `volumeTersedia`) saat validasi/hitung skor; tidak diinput sebagai nilai bebas.

## Rumus Konversi Skor Indikator (0–100)

Normalisasi min-maks dilakukan pada **record VALID saja** dalam satu dataset/skenario yang sama.

- URGENCY (kebutuhan, defisit): `score = 100 * (x - min) / (max - min)` (diperlakukan seperti BENEFIT; nilai lebih besar = prioritas lebih tinggi).
- COST (jarak): `score = 100 * (max - x) / (max - min)` (jarak lebih pendek = skor lebih tinggi).

Aturan khusus:
- Jika `max == min` untuk suatu indikator, semua record VALID mendapat skor **50** (mencegah pembagian nol; tidak mengklaim perbedaan yang tidak ada).
- Skor indikator disimpan dengan presisi internal (`double`), **tidak dibulatkan sebelum agregasi**. Pembulatan 2 desimal hanya untuk tampilan.

## Rumus Agregasi M2

`M2 = 0.45 * scoreKebutuhan + 0.30 * scoreDefisit + 0.25 * scoreJarak`

Bobot sebagai proporsi (bobot/100). Karena skor indikator 0–100, M2 juga 0–100.

## Implementasi (fungsi terpisah, mudah diuji)

Lokasi: `src/algorithms.h`, `src/algorithms.cpp`.

- `normalizeScore(x, minVal, maxVal, higherIsBetter)` — konversi umum + aturan `max==min`.
- `hitungDefisit(kebutuhan, volumeTersedia)` — turunan defisit (clamp >= 0).
- `scoreKebutuhanAir(kebutuhan, minVal, maxVal)` — URGENCY (benefit direction).
- `scoreDefisitKebutuhan(defisit, minVal, maxVal)` — URGENCY (benefit direction).
- `scoreJarakDistribusi(jarak, minVal, maxVal)` — COST.
- `calculateM2Score(scoreKebutuhan, scoreDefisit, scoreJarak)` — agregasi bobot M2.
- `collectMinMax(...)` — min/max hanya dari record `VALID` (termasuk defisit turunan).
- `calculateM2(...)` (internal) memanggil fungsi di atas per record VALID.

## Contoh Perhitungan Manual

Min/max (dari record VALID dalam skenario yang sama): kebutuhan 1000–5000, defisit 0–2000, jarak 1–11 km.

Record B: `kebutuhan=3000`, `volumeTersedia=1000`, `jarak=6`.

- `defisit = max(0, 3000 - 1000) = 2000`
- `scoreKebutuhan = 100 * (3000 - 1000) / (5000 - 1000) = 100 * 2000 / 4000 = 50.00` (URGENCY)
- `scoreDefisit   = 100 * (2000 - 0) / (2000 - 0) = 100.00` (URGENCY)
- `scoreJarak     = 100 * (11 - 6) / (11 - 1) = 100 * 5 / 10 = 50.00` (COST)
- `M2 = 0.45*50.00 + 0.30*100.00 + 0.25*50.00 = 22.50 + 30.00 + 12.50 = 65.00`

Hasil tampilan: M2 = **65.00** (2 desimal), nilai internal presisi penuh.

## Penanganan Data Kosong / Tidak Valid

- Field wajib kosong/tidak diketahui => `DATA_INCOMPLETE` (bukan skor 0).
- Nilai di luar rentang (kebutuhan < 0, jarak < 0, atau indikator M1 terkait invalid) => `INVALID`.
- Record `DATA_INCOMPLETE`/`INVALID` **tidak masuk** normalisasi min/max, tidak dihitung M1/M2/S, dan tidak masuk ranking.
- Kategori tidak digunakan pada indikator M2 K04 (semua numerik). Jika input numerik tidak dapat diparse/di luar rentang, status menjadi `DATA_INCOMPLETE`/`INVALID` (bukan angka default).

## Asumsi & Keterbatasan

- Ini simulasi alokasi/distribusi air bersih; bukan sistem operasional nyata, bukan SCADA/IoT.
- Indeks/keputusan bukan standar kesehatan, bukan hasil laboratorium, bukan rekomendasi klinis/agronomi, bukan bukti empiris.
- Normalisasi min-maks relatif terhadap dataset/skenario yang sama.
- Formula/bobot adalah simulasi UAS dari spesifikasi K04; bukan kebijakan operasional.
