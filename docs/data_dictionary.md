# Data Dictionary — K04 (Dataset Sintetis)

## Metadata
- Berkas: `data/dataset_synthetic.csv`
- Jumlah record: **30** (tepat)
- `data_origin`: `SYNTHETIC` (seluruhnya fiktif, bukan data nyata)
- `seed`: `42` (default; seed sama + algoritma sama = hasil reproducible)
- Generator: `tools/generate_data.cpp` (C++17, `<random>`)
- Perintah reproduksi: `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data && ./generate_data`

## Definisi Kolom

| Kolom | Tipe | Satuan/Rentang | Wajib | Keterangan |
|---|---|---|---|---|
| `id` | string | pola `K04-01`..`K04-30` | ya | ID unik, tidak duplikat |
| `nama` | string | `Titik_1`..`Titik_30` | ya | Nama titik/penerima fiktif |
| `volume_tersedia_l_per_hari` | number | liter/hari, >= 0 | ya | Indikator M1 (BENEFIT) |
| `indeks_kualitas_simulasi_0_100` | number | skor 0–100 | ya | Indikator M1 (BENEFIT), **sintetis** (bukan lab/standar air minum) |
| `kontinuitas_jam_per_hari` | number | jam/hari, 0–24 | ya | Indikator M1 (BENEFIT) |
| `kebutuhan_air_l_per_hari` | number | liter/hari, >= 0 | ya | Indikator M2 (URGENCY) |
| `jarak_distribusi_km` | number | km, >= 0 | ya | Indikator M2 (COST) |
| `status` | enum | `VALID`/`DATA_INCOMPLETE`/`INVALID` | ya | Status data; dataset utama = VALID semua |
| `data_origin` | string | `SYNTHETIC` | ya | Penanda data sintetis |
| `seed` | int | `42` | ya | Seed generator |

Kolom turunan (dihitung aplikasi, bukan disimpan di CSV utama): `defisit = max(0, kebutuhan_air_l_per_hari - volume_tersedia_l_per_hari)` (liter/hari, URGENCY).

## Rentang Nilai yang Dihasilkan (seed 42, bukti aktual)

| Kolom | Min | Max |
|---|---:|---:|
| volume_tersedia_l_per_hari | 500.00 | 4461.02 |
| indeks_kualitas_simulasi_0_100 | 44.64 | 98.00 |
| kontinuitas_jam_per_hari | 0.00 | 24.00 |
| kebutuhan_air_l_per_hari | 994.20 | 4800.00 |
| jarak_distribusi_km | 0.10 | 14.50 |
| defisit (turunan) | 0.00 | >0 (20 record defisit positif, 10 nol) |

## Distribusi & Hubungan yang Dibangun (simulasi, bukan kausalitas empiris)
- `kebutuhan` dibangkitkan dari distribusi uniform (900–4500) dengan noise.
- `volume_tersedia` berkorelasi longgar dengan kebutuhan (beberapa kasus gap suplai ~55–130% kebutuhan, sebagian lain independen) sehingga muncul kombinasi defisit/nol-defisit.
- `kontinuitas` dan `indeks_kualitas` dipengaruhi oleh rasio `volume/kebutuhan`: rasio rendah cenderung menekan kontinuitas/kualitas; rasio tinggi cenderung menaikkan (dengan noise). Ini relasi skenario wajar, bukan hubungan kausal empiris.
- `jarak` bervariasi (0.3–12 km dasar) dengan sedikit pengaruh faktor kebutuhan + noise.
- Beberapa baris diatur deterministik (pasca-generate, seed tetap) untuk edge case: batas kontinuitas 0/24, kualitas tinggi, defisit 0, defisit besar, jarak min/max, dan dua record bernilai indikator identik (uji tie-break). Semua tetap dalam rentang VALID.

## Aturan Status Data
- `VALID`: semua field ada dan dalam rentang.
- `DATA_INCOMPLETE`: field wajib kosong/tidak diketahui (bukan 0). Tidak masuk hitung/ranking.
- `INVALID`: nilai di luar rentang. Tidak masuk hitung/ranking.
- Dataset utama 30 record ini: **semua VALID**. Record incomplete/invalid (jika dibutuhkan untuk pengujian) akan dibuat sebagai fixture terpisah/ditandai eksplisit pada tahap pengujian, bukan disamarkan sebagai 0.

## Asumsi & Keterbatasan
- Data sepenuhnya fiktif/sintetis untuk simulasi UAS; bukan data operasional nyata.
- Indeks kualitas air adalah skor simulasi 0–100, **bukan** hasil uji laboratorium, bukan parameter kesehatan, dan bukan standar air minum.
- Distribusi/relasi hanya untuk menghasilkan variasi pengujian (ranking, tie-break, batas, edge case); tidak menyatakan kausalitas empiris.
- Normalisasi min-maks dilakukan antar 30 record dalam dataset/skenario yang sama.

## Validasi yang Dilakukan (tahap 03)
- Kompilasi: `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o /tmp/generate_data` (PASS).
- Eksekusi generator: `Generated 30 records...` (PASS).
- Cek: 31 baris total (1 header + 30 data), 30 ID unik, 0 status non-VALID, semua nilai dalam rentang (PASS).
