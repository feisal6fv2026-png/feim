#include "io.h"
#include "algorithms.h"
#include "utils.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <vector>

bool readLineSafe(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    if (!std::getline(std::cin, out)) return false;
    out = trim(out);
    return true;
}

bool parseMenuInt(const std::string& line, int& out) {
    std::string t = trim(line);
    if (t.empty()) return false;
    std::stringstream ss(t);
    int v; char extra;
    if (!(ss >> v) || (ss >> extra)) return false;
    out = v;
    return true;
}

bool parseMenuDouble(const std::string& line, double& out) {
    return parseDoubleStrict(line, out);
}

void printMenu() {
    std::cout << "\n=== K04 - Pemantauan & Distribusi Air Bersih ===\n";
    std::cout << "1. Muat dataset CSV (transaksional)\n";
    std::cout << "2. Tampilkan semua data\n";
    std::cout << "3. Tambah record\n";
    std::cout << "4. Ubah record\n";
    std::cout << "5. Hapus record\n";
    std::cout << "6. Hitung skor (M1/M2/S)\n";
    std::cout << "7. Tampilkan ranking\n";
    std::cout << "8. Cari record (ID/Nama)\n";
    std::cout << "9. Riwayat aksi (Stack LIFO) / Undo\n";
    std::cout << "10. Simpan data ke CSV\n";
    std::cout << "11. Simpan laporan ranking ke file\n";
    std::cout << "0. Keluar\n";
}

void printAllWithScores(Node* head) {
    if (head == nullptr) { std::cout << "(list kosong)\n"; return; }
    std::cout << std::left << std::setw(8) << "ID" << std::setw(12) << "Nama"
              << std::right << std::setw(10) << "M1" << std::setw(10) << "M2"
              << std::setw(10) << "S" << std::setw(10) << "Defisit"
              << "  " << std::left << std::setw(16) << "Status" << "Alasan\n";
    std::cout << std::string(90, '-') << "\n";
    Node* cur = head;
    while (cur != nullptr) {
        const Candidate& d = cur->data;
        std::cout << std::left << std::setw(8) << d.id << std::setw(12) << d.nama
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(10) << d.m1 << std::setw(10) << d.m2 << std::setw(10) << d.s
                  << std::setw(10) << d.defisit
                  << "  " << std::left << std::setw(16) << statusToString(d.status) << d.alasanStatus << "\n";
        cur = cur->next;
    }
}

void printNonRankingReasons(Node* head) {
    bool any = false;
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.status != Status::VALID) {
            if (!any) { std::cout << "Record yang tidak masuk ranking:\n"; any = true; }
            std::cout << "- " << cur->data.id << " (" << statusToString(cur->data.status) << "): " << cur->data.alasanStatus << "\n";
        }
        cur = cur->next;
    }
    if (!any) std::cout << "Semua record VALID (masuk ranking).\n";
}

static std::string csvField(const std::string& s) {
    bool needQuote = false;
    for (char ch : s) {
        if (ch == ',' || ch == '"' || ch == '\n' || ch == '\r') { needQuote = true; break; }
    }
    if (!needQuote) return s;
    std::string out = "\"";
    for (char ch : s) {
        if (ch == '"') out += "\"\"";
        else out += ch;
    }
    out += "\"";
    return out;
}

bool saveCsv(const std::string& path, Node* head, std::string& err) {
    if (path.empty()) { err = "path kosong"; return false; }
    std::ofstream out(path);
    if (!out) { err = "gagal membuka file untuk tulis: " + path; return false; }
    out << "id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed\n";
    Node* cur = head;
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        out << csvField(c.id) << ',' << csvField(c.nama) << ','
            << std::fixed << std::setprecision(10)
            << c.volumeTersedia << ',' << c.indeksKualitas << ',' << c.kontinuitas << ','
            << c.kebutuhan << ',' << c.jarak << ','
            << statusToString(c.status) << ",SYNTHETIC,42\n";
        if (!out) { err = "gagal menulis CSV: " + path; return false; }
        cur = cur->next;
    }
    out.flush();
    if (!out) { err = "gagal flush CSV: " + path; return false; }
    return true;
}

bool saveReport(const std::string& path, Node* head, std::string& err) {
    if (path.empty()) { err = "path kosong"; return false; }
    std::ofstream out(path);
    if (!out) { err = "gagal membuka file laporan untuk tulis: " + path; return false; }
    out << "Laporan K04 - Pemantauan & Distribusi Air Bersih (simulasi)\n";
    out << "Catatan: skor 2 desimal; presisi internal tidak dibulatkan sebelum agregasi.\n\n";

    int valid=0, incomplete=0, invalid=0;
    for (Node* cur=head; cur!=nullptr; cur=cur->next) {
        if (cur->data.status == Status::VALID) valid++;
        else if (cur->data.status == Status::DATA_INCOMPLETE) incomplete++;
        else invalid++;
    }
    out << "Ringkasan: total=" << countNodes(head) << ", VALID=" << valid
        << ", DATA_INCOMPLETE=" << incomplete << ", INVALID=" << invalid << "\n\n";

    Candidate ranked[1000];
    int n = collectValidToArray(head, ranked, 1000);
    selectionSortRanking(ranked, n);
    out << "Ranking (S = 0.50*M1 + 0.50*M2)\n";
    out << "Rank,ID,Nama,M1,M2,S,Defisit\n";
    for (int i=0; i<n; i++) {
        const Candidate& c = ranked[i];
        out << (i+1) << ',' << csvField(c.id) << ',' << csvField(c.nama) << ','
            << std::fixed << std::setprecision(2)
            << c.m1 << ',' << c.m2 << ',' << c.s << ',' << c.defisit << "\n";
    }
    out << "\nRecord tidak masuk ranking:\n";
    for (Node* cur=head; cur!=nullptr; cur=cur->next) {
        if (cur->data.status != Status::VALID) {
            out << csvField(cur->data.id) << ',' << statusToString(cur->data.status) << ','
                << csvField(cur->data.alasanStatus) << "\n";
        }
    }
    out.flush();
    if (!out) { err = "gagal menulis laporan: " + path; return false; }
    return true;
}
