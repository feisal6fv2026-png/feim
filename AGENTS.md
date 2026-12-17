# AGENTS.md — Aturan Kerja OpenCode (K04)

## Identitas proyek
- Kelompok: **K04 — Pemantauan dan distribusi air bersih**
- Implementasi utama: **C++17** (console), compiler `g++`, standard library saja.
- Demo web (`web/`) hanya antarmuka uji HTML/CSS/JS; bukan pengganti bukti algoritma C++.

## Provider/biaya (WAJIB)
- Satu-satunya AI yang diizinkan: **Big Pickle melalui OpenCode**. Dilarang provider/model lain, fallback, atau auto-switch.
- Gunakan hanya saat akses benar-benar gratis/tersedia. Jangan menganggap kuota gratis tak terbatas.
- **FULL STOP** jika Big Pickle limit/rate limit/tidak tersedia/meminta upgrade/pembayaran/API key berbayar/akses gratis tidak pasti. Saat FULL STOP: jangan retry berulang, jangan switch model, jangan buat akun/layanan baru, jangan aktifkan billing, jangan masukkan kartu, jangan tindakan berbiaya.
- Saat FULL STOP: simpan pekerjaan lokal, catat tahap terakhir & alasan di `PROGRESS.md`, laporkan ke pengguna; jangan lanjut inferensi sampai diminta eksplisit dan Big Pickle gratis tersedia.
- GitHub Codespaces hanya pada kuota gratis. Jika kuota habis/indikasi biaya: hentikan sesi, jangan upgrade/billing.
- Jika Big Pickle tidak muncul di OpenCode: jangan ganti provider; laporkan dan berhenti.

## Batasan teknis
- Data sintetis: **tepat 30 record**, fiktif, bukan data nyata. Default seed `42`; seed+algoritma sama = dataset reproducible.
- 6 materi wajib terintegrasi bermakna: Sorting manual, Searching manual, Pointer, Linked List manual, Stack LIFO manual, Call Stack (fungsi bertingkat).
- Dilarang mengganti algoritma manual dengan `std::sort`, `std::find`, `std::list`, `std::stack`.
- Simpan presisi internal; tampilkan skor 2 desimal. Jangan bulatkan skor indikator sebelum agregasi.
- Status data: `VALID`, `DATA_INCOMPLETE`, `INVALID`. `DATA_INCOMPLETE` bukan 0. `INVALID` = di luar rentang. Hanya `VALID` masuk hitung/ranking.
- Formula/bobot/rubrik = simulasi UAS dari data dictionary; bukan kebijakan resmi/standar keselamatan/diagnosis/rekomendasi klinis/agronomi/bukti empiris.
- Jangan klaim build/test berhasil tanpa bukti eksekusi. Catat `PASS`/`FAIL`/`NOT RUN`.

## Cara kerja per tahap
- Kerjakan **satu prompt per tahap** sesuai urutan 01–12. Jangan lanjut sebelum tahap aktif dilaporkan.
- Baca file proyek relevan sebelum mengubah. Jangan menimpa pekerjaan tanpa memeriksa.
- Ubah hanya file yang diperlukan. Jangan cetak seluruh dataset/source besar ke percakapan.
- Jangan mengarang hasil. Simpan log ringkas sebagai bukti.
- Perbarui `PROGRESS.md` berdasarkan bukti aktual setelah setiap tahap.
- Jangan commit/push/publish tanpa permintaan/izin eksplisit pengguna dan tanpa pemeriksaan secret/data pribadi.
- Jangan menaruh token/password/API key/secret/kredensial di source, config, README, commit, atau repo.
