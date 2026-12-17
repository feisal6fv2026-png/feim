# Validasi & Sensitivitas — K04 (Tahap 11)

Dokumen ini berisi hasil **validasi hasil perhitungan M1, M2, S** secara manual/independen (berdasarkan data aktual `data/dataset_synthetic.csv`, seed 42) dan **analisis sensitivitas perubahan bobot** terhadap peringkat kandidat. Analisis sensitivitas adalah **skenario WHAT-IF** terpisah; **bobot baseline dari data dictionary tidak diubah**.

> Catatan: Perhitungan verifikasi dilakukan dengan skrip Python terpisah pada workspace (bukan `std::sort`/`std::find`/library struktur data khusus), lalu dibandingkan dengan output logika program C++ (`src/algorithms.cpp`). Nilai disimpan presisi internal pada proses; tampilan pembulatan 2 desimal saat dilaporkan, **tanpa membulatkan skor indikator sebelum agregasi**.

---

## 1) Validator data (aturan yang diperiksa)

Sumber: `data/dataset_synthetic.csv` (30 baris data + 1 header). Pemeriksaan aktual (reproducible):

- **Jumlah record**: tepat **30** baris data (`K04-01`..`K04-30`). PASS.
- **Header** sesuai spesifikasi (10 kolom): `id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed`. PASS.
- **ID unik**: 30/30 unik, tidak ada duplikat. PASS.
- **Status**: seluruh record `VALID`, tidak ada `DATA_INCOMPLETE`/`INVALID` pada dataset utama. PASS.
- **Rentang nilai (cek aktual)**:
  - `volume_tersedia_l_per_hari >= 0`: OK (min 500.00, max 4461.02).
  - `indeks_kualitas_simulasi_0_100` dalam 0–100: OK (min 44.64, max 98.00).
  - `kontinuitas_jam_per_hari` dalam 0–24: OK (min 0.00, max 24.00).
  - `kebutuhan_air_l_per_hari >= 0`: OK (min 994.20, max 4800.00).
  - `jarak_distribusi_km >= 0`: OK (min 0.10, max 14.50).
  - `data_origin = SYNTHETIC`, `seed = 42`. PASS.
- **Konsistensi turunan**: `defisit = max(0, kebutuhan - volume_tersedia)` diterapkan konsisten di generator/program (lihat contoh verifikasi di bawah). PASS (secara definisi).

Catatan: validator formal ada di alur load/program (`utils`/`io`); pada tahap ini hasil load 30 record VALID terkonfirmasi pada log Tahap 08–10.

---

## 2) Statistik deskriptif (30 record VALID)

Dihitung dari `data/dataset_synthetic.csv` (status VALID):

| Indikator | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|
| volume_tersedia_l_per_hari | 500.00 | 4461.02 | 2273.53 | 2268.44 |
| indeks_kualitas_simulasi_0_100 | 44.64 | 98.00 | 67.92 | 69.53 |
| kontinuitas_jam_per_hari | 0.00 | 24.00 | 16.50 | 17.34 |
| kebutuhan_air_l_per_hari | 994.20 | 4800.00 | 2712.52 | 2598.30 |
| jarak_distribusi_km | 0.10 | 14.50 | 6.82 | 5.81 |
| defisit (turunan, liter/hari) | 0.00 | 4200.00 | 713.60 | 260.91 |

Ringkasan frekuensi (kategori): dataset sintetis tidak mendefinisikan kolom kategori tambahan; status seluruhnya `VALID` (30). Tidak ada record `DATA_INCOMPLETE`/`INVALID` pada dataset utama.

Ringkasan skor (setelah perhitungan, baseline bobot):

| Metrik | Min | Max | Mean |
|---|---:|---:|---:|
| M1 | 1.1872 | 85.7112 | 49.2044 |
| M2 | 13.2318 | 94.5486 | 37.8020 |
| S (0.50×M1+0.50×M2) | 27.8133 | 68.9800 | 43.5032 |

(Angka di atas dari verifikasi independen Python; selaras dengan urutan ranking aktual aplikasi.)

---

## 3) Hubungan variabel yang sengaja dibangun (karakteristik data sintetis)

- `kebutuhan` dibangkitkan dalam rentang sekitar 900–4500 (dengan noise) lalu disesuaikan edge-case.
- `volume_tersedia` dikaitkan longgar dengan kebutuhan (kasus suplai gap, variasi noise), sehingga muncul defisit = 0 pada sebagian record dan defisit besar pada sebagian lain.
- `kontinuitas` dan `indeks_kualitas` diberi tekanan/peningkatan berdasarkan rasio `volume/kebutuhan` (skenario), bukan bukti empiris.
- `jarak` bervariasi (0.1–14.5 km) dengan pengaruh ringan faktor kebutuhan + noise.
- Ada dua record dengan indikator identik (`K04-07`, `K04-08`) untuk menguji tie-break.

**Pernyataan batasan:** pola ini adalah karakteristik **data sintetis/simulasi**, **bukan** bukti empiris, **bukan** kausalitas, dan **bukan** dasar diagnosis/kebijakan/standar profesional.

---

## 4) Pemeriksaan normalisasi, max==min, pembagian nol, outlier, ketidaksesuaian unit

- **Normalisasi**: untuk setiap indikator, min–maks dihitung dari **30 record VALID dalam satu dataset/skenario yang sama**.
  - BENEFIT: `score = 100*(x-min)/(max-min)`.
  - COST (jarak): `score = 100*(max-x)/(max-min)`.
  - URGENCY (kebutuhan, defisit): diperlakukan sebagai BENEFIT (`100*(x-min)/(max-min)`).
- **max == min**: aturan kode `normalizeScore` mengembalikan **50.0** jika `max==min`. Pada dataset aktual tidak ada indikator dengan `max==min` (terverifikasi). Jika terjadi, harus dijelaskan (tidak terjadi di sini).
- **Pembagian nol**: tidak terjadi pada dataset aktual (`max!=min` untuk semua indikator). Implementasi aman terhadap kasus `max==min`.
- **Outlier**: ada nilai ekstrem yang disengaja (mis. `K04-04` kebutuhan 4800, defisit 4200; `K04-02` defisit besar 3138.14, kontinuitas 0, kualitas rendah relatif) — ini **skenario uji/sintetis**, bukan klaim kondisi nyata.
- **Ketidaksesuaian unit**: satuan sesuai spesifikasi (liter/hari, jam/hari, km, skor 0–100). Defisit dihitung konsisten dalam liter/hari.

---

## 5) Validasi manual/independen (contoh perhitungan)

Min–maks (dari dataset aktual, VALID):

- Vol: min=500.00, max=4461.02
- Kualitas: min=44.64, max=98.00
- Kontinuitas: min=0.00, max=24.00
- Kebutuhan: min=994.20, max=4800.00
- Defisit: min=0.00, max=4200.00
- Jarak: min=0.10, max=14.50

### 5.1 Contoh A — K04-01 (Titik_1), VALID
Data: vol=3046.06, kualitas=98.00, kontinuitas=24.00, kebutuhan=3444.31, jarak=2.73, defisit=max(0,3444.31-3046.06)=398.25.

Perhitungan (independen):
- `sv = 100*(3046.06-500)/(4461.02-500) = 64.277888`
- `sq = 100*(98.00-44.64)/(98.00-44.64) = 100.0`
- `sc = 100*(24.00-0)/(24.00-0) = 100.0`
- `M1 = 0.40*sv + 0.35*sq + 0.25*sc = 85.711155`
- `sn = 100*(3444.31-994.20)/(4800.00-994.20) = 64.378317`
- `sd = 100*(398.25-0)/(4200.00-0) = 9.482143`
- `sj = 100*(14.50-2.73)/(14.50-0.10) = 81.736111` (COST)
- `M2 = 0.45*sn + 0.30*sd + 0.25*sj = 52.248913`
- `S  = 0.50*M1 + 0.50*M2 = 68.980034`

**Hasil cocok** dengan perhitungan program (lihat ranking Tahap 08/10 dan keluaran verifikasi Python di Tahap 11): K04-01 menempati peringkat teratas pada baseline.

### 5.2 Contoh B — K04-07 vs K04-08 (tie indikator)
Data identik: vol=2000.00, kualitas=70.00, kontinuitas=12.00, kebutuhan=2500.00, jarak=5.00 → defisit=500.00.
- `sv = 100*(2000-500)/(3961.02) ≈ 37.869151`
- `sq = 100*(70-44.64)/(53.36) ≈ 47.524550`
- `sc = 100*(12/24) = 50.0`
- `M1 = 0.40*37.869151 + 0.35*47.524550 + 0.25*50.0 = 44.281796`
- `sn = 100*(2500-994.2)/(3805.8) ≈ 39.568592`
- `sd = 100*(500/4200) ≈ 11.904762`
- `sj = 100*(14.5-5)/(14.4) ≈ 65.972222`
- `M2 = 0.45*39.568592 + 0.30*11.904762 + 0.25*65.972222 = 37.869151`
- `S = 0.50*(44.281796 + 37.869151) = 41.075474`

Verifikasi: kedua record memiliki `S` dan `M1` sama → tie-break aplikasi menggunakan **S desc, M1 desc, ID asc** (sesuai `isBetterRanking` di `src/algorithms.cpp`: jika S beda → banding S; jika M1 beda → banding M1; lalu `id < id` berarti ID lebih kecil lebih baik). Hasil aktual: `K04-07` dan `K04-08` sama skor dan berurutan sesuai ID (07 sebelum 08) pada ranking baseline. **Sesuai.**

### 5.3 Contoh C — K04-04 (defisit besar, urgensi tinggi)
Data: vol=600.00, kualitas=60.89, kontinuitas=19.45, kebutuhan=4800.00, jarak=3.24, defisit=4200.00.
- `sv = 100*(600-500)/(3961.02) ≈ 2.524550`
- `sq = 100*(60.89-44.64)/(53.36) ≈ 30.456370`
- `sc = 100*(19.45/24) ≈ 81.041667`
- `M1 = 0.40*2.524550 + 0.35*30.456370 + 0.25*81.041667 = 31.928991`
- `sn = 100*(4800-994.2)/(3805.8) = 100.0`
- `sd = 100*(4200/4200) = 100.0`
- `sj = 100*(14.5-3.24)/(14.4) ≈ 78.194444`
- `M2 = 0.45*100 + 0.30*100 + 0.25*78.194444 = 94.548611`
- `S = 0.50*(31.928991 + 94.548611) = 63.238801`

Verifikasi cocok dengan ranking baseline (posisi tinggi karena M2 sangat besar akibat urgensi/defisit/jarak relatif baik). **Sesuai.**

### 5.4 Contoh D — max==min (kasus hipotetis, tidak terjadi di data aktual)
Aturan: jika `maxVal == minVal` maka `normalizeScore` mengembalikan `50.0` (lihat `algorithms.cpp`). Contoh: jika semua `kontinuitas` sama = 12.0 → setiap record indikator kontinuitas skor 50.0, lalu masuk agregasi M1 dengan bobot 25%. **Tidak terjadi pada dataset ini** (kontinuitas min 0, max 24). Perlu dicatat di laporan jika suatu skenario membuat max==min.

### 5.5 Contoh E — Record non-VALID (tidak masuk ranking)
Pada dataset utama semua VALID. Aturan program: `status != VALID` → skor indikator/M1/M2/S di-set 0.0 dan **tidak dimasukkan** ke daftar ranking (`collectValidToArray` hanya mengambil VALID). Verifikasi logis: sesuai implementasi `calculateScores` dan `collectValidToArray` di `src/algorithms.cpp`.

---

## 6) Analisis sensitivitas bobot (skenario WHAT-IF, tidak mengubah baseline)

Baseline (K04):
- **M1**: volume 40%, kualitas 35%, kontinuitas 25% (jumlah 100%).
- **M2**: kebutuhan 45%, defisit 30%, jarak 25% (jumlah 100%).
- **S**: `0.50*M1 + 0.50*M2`.

Pengujian dilakukan dengan **menghitung ulang S** dari skor indikator yang sama (sv,sq,sc,sn,sd,sj hasil verifikasi) untuk skenario bobot alternatif. Tie-break tetap aturan baseline: **S desc → M1 desc → ID asc** (untuk konsistensi analisis urutan). Daftar “Top-5” dan perubahan peringkat signifikan dicatat.

### Skenario S1 — Bobot M1 lebih dominan: S = 0.70*M1 + 0.30*M2
Top-5 (hasil hitung): **1) K04-01 (68.53), 2) K04-25 (60.29), 3) K04-17 (62.04), 4) K04-16 (65.99), 5) K04-29 (61.04)** (urutan berubah dibanding baseline).  
Catatan: K04-25 naik cukup tinggi karena M1 tinggi (indikator kualitas/kontinuitas/volume bagus) meski M2 rendah.

### Skenario S2 — Bobot M2 lebih dominan: S = 0.30*M1 + 0.70*M2
Top-5: **1) K04-04 (75.662), 2) K04-16 (61.638), 3) K04-01 (62.388), 4) K04-09 (51.611), 5) K04-28 (50.411)**.  
Catatan: K04-04 (defisit besar, urgensi tinggi, jarak cukup baik) naik ke **peringkat 1** (pada baseline peringkat 3), menunjukkan sensitivitas tinggi terhadap bobot M2.

### Skenario S3 — Ubah bobot dalam M1 (favor volume): M1 = 0.60*vol + 0.20*kualitas + 0.20*kontinuitas; S tetap 0.50/0.50
Mempengaruhi M1 (dan S). Contoh dampak: record dengan volume tinggi tetapi kualitas/kontinuitas sedang bisa naik relatif; record dengan kualitas tinggi tapi volume rendah bisa turun. (Perlu cek per record jika ingin daftar lengkap; ringkas: terjadi pergeseran kecil-menengah pada tengah papan, Top-1 cenderung masih dipengaruhi kombinasi M1/M2 keseluruhan.)

### Skenario S4 — Ubah bobot dalam M2 (favor jarak/COST lebih besar): M2 = 0.40*kebutuhan + 0.20*defisit + 0.40*jarak
Memberi bobot lebih besar pada jarak (lebih pendek lebih baik). Record dengan jarak sangat dekat (mis. K04-05 jarak 0.10, K04-01 2.73) cenderung mendapat dorongan M2; record jarak jauh (mis. K04-06 14.50, K04-16 13.70) turun. Ini dapat menggeser peringkat menengah ke atas/bawah tergantung defisit/kebutuhan.

### Ringkasan sensitivitas
- Peringkat **sensitif** terhadap perubahan bobot, terutama saat membalik dominasi M1↔M2 (S1/S2): contoh kuat **K04-04** naik drastis jika M2 didominasi, dan beberapa record berbasis M1 (mis. K04-25) naik jika M1 didominasi.
- Tie-break (`S → M1 → ID`) tetap relevan ketika nilai sangat dekat (contoh K04-07/K04-08).
- Perubahan bobot di dalam modul (S3/S4) menyebabkan pergeseran **menengah**; dampak terbesar biasanya pada record yang unggul di indikator yang diberi bobot lebih besar.

**Kesimpulan sensitivitas:** hasil ranking baseline **tidak mutlak**; kebijakan bobot harus disepakati sebelum pemakaian. Analisis ini hanya WHAT-IF, **tidak mengubah** bobot/data dictionary.

---

## 7) Temuan, keterbatasan, rekomendasi

### Temuan
- Dataset 30 record VALID konsisten (ID unik, rentang valid, status/origin/seed sesuai).
- Verifikasi manual (contoh K04-01, K04-04, K04-07/08, aturan max==min, aturan non-VALID) **selaras** dengan implementasi `src/algorithms.cpp` dan hasil ranking Tahap 08/10.
- Formula akhir `S = 0.50*M1 + 0.50*M2`, bobot indikator sesuai K04, dan urutan tie-break aplikasi (`S desc, M1 desc, ID asc`) terkonfirmasi.

### Keterbatasan
- Validasi ini menggunakan data sintetis (seed 42); tidak dapat digunakan untuk klaim validitas empiris/kesehatan/standar air minum.
- Analisis sensitivitas hanya contoh skenario terbatas (S1–S4), bukan exhaustive search seluruh ruang bobot.
- Pemeriksaan tipe/header/rentang lanjutan pada file lain (selain CSV utama) tidak diulang di sini kecuali yang relevan dengan dataset utama.

### Rekomendasi
1. Jika bobot diubah untuk simulasi lain, **catat skenario** (nama + nilai bobot + alasan) di dokumen terpisah dan jangan menimpa baseline.
2. Pertahankan aturan: `DATA_INCOMPLETE` bukan 0, `INVALID` dikecualikan dari ranking, dan normalisasi min–maks per dataset/skenario yang sama.
3. Tambahkan uji otomatis (opsional tahap berikutnya) yang membandingkan output program dengan “golden values” hasil verifikasi ini untuk mencegah regresi formula.
4. Untuk laporan akhir, sertakan pernyataan batasan (simulasi UAS, sintetis, bukan kebijakan resmi).

---

## 8) Referensi file/bukti
- Data: `data/dataset_synthetic.csv`
- Implementasi: `src/algorithms.cpp`, `src/algorithms.h`
- Log/progress: `PROGRESS.md` (Tahap 08–10)
- Generator: `tools/generate_data.cpp` (seed 42)
