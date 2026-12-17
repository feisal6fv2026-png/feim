#include "algorithms.h"
#include "io.h"
#include "stack.h"
#include "utils.h"
#include <iostream>
#include <sstream>
#include <iomanip>

static bool parseIntLine(const std::string& line, int& out) {
    std::string t = trim(line);
    if (t.empty()) return false;
    std::stringstream ss(t); int v; char extra;
    if (!(ss >> v) || (ss >> extra)) return false;
    out = v; return true;
}

struct InputResult { bool eof=false; bool ok=false; std::string line; };
static InputResult ask(const std::string& prompt) {
    InputResult r;
    std::cout << prompt;
    if (!std::getline(std::cin, r.line)) { r.eof = true; return r; }
    r.line = trim(r.line);
    r.ok = true;
    return r;
}
static bool askDouble(const std::string& prompt, double& value) {
    InputResult r = ask(prompt);
    if (r.eof) { std::cout << "\nEOF.\n"; return false; }
    if (!parseMenuDouble(r.line, value)) { std::cout << "Input tidak valid (harus angka).\n"; return false; }
    return true;
}
static bool askString(const std::string& prompt, std::string& value, bool allowEmpty=false) {
    InputResult r = ask(prompt);
    if (r.eof) { std::cout << "\nEOF.\n"; return false; }
    if (!allowEmpty && r.line.empty()) { std::cout << "Input tidak boleh kosong.\n"; return false; }
    value = r.line;
    return true;
}

static bool inputCandidateFields(Candidate& c, bool isEdit) {
    if (!isEdit) {
        if (!askString("ID: ", c.id)) return false;
    } else {
        std::cout << "ID (tetap): " << c.id << "\n";
    }
    if (!askString("Nama: ", c.nama)) return false;
    if (!askDouble("Volume tersedia (L/hari): ", c.volumeTersedia)) return false;
    if (!askDouble("Indeks kualitas (0-100): ", c.indeksKualitas)) return false;
    if (!askDouble("Kontinuitas (jam/hari, 0-24): ", c.kontinuitas)) return false;
    if (!askDouble("Kebutuhan air (L/hari): ", c.kebutuhan)) return false;
    if (!askDouble("Jarak distribusi (km): ", c.jarak)) return false;
    c = validateCandidate(c);
    return true;
}

static void doLoad(Node*& head, bool& dirtyScore) {
    std::string path;
    InputResult r = ask("Path CSV [data/dataset_synthetic.csv]: ");
    if (r.eof) { std::cout << "\nEOF.\n"; return; }
    path = r.line.empty() ? "data/dataset_synthetic.csv" : r.line;
    LoadResult lr = loadCsvToList(path);
    if (!lr.error.empty()) { std::cout << "Gagal muat: " << lr.error << "\n"; return; }
    clearList(head);
    head = lr.head;
    dirtyScore = true;
    std::cout << "Berhasil muat " << lr.loaded << " record dari " << path << "\n";
}

static void doShow(Node* head, bool scoresReady) {
    if (head == nullptr) { std::cout << "(list kosong)\n"; return; }
    if (scoresReady) { printAllWithScores(head); }
    else {
        displayList(head);
        std::cout << "(Skor belum dihitung. Pilih menu 6 untuk hitung skor.)\n";
    }
}

static void doAdd(Node*& head, ActionStack& stack, bool& dirtyScore) {
    Candidate c;
    if (!inputCandidateFields(c, false)) { std::cout << "Tambah dibatalkan.\n"; return; }
    if (idExists(head, c.id)) { std::cout << "Gagal: ID sudah ada.\n"; return; }
    head = insertBack(head, c);
    Action a; a.type = ActionType::ADD; a.after = c; a.description = "ADD " + c.id;
    if (!push(stack, a)) std::cout << "(Peringatan: stack riwayat penuh)\n";
    dirtyScore = true;
    std::cout << "Record ditambah. Status: " << statusToString(c.status);
    if (!c.alasanStatus.empty()) std::cout << " (" << c.alasanStatus << ")";
    std::cout << "\n";
}

static void doUpdate(Node* head, ActionStack& stack, bool& dirtyScore) {
    if (head == nullptr) { std::cout << "List kosong.\n"; return; }
    std::string id;
    if (!askString("ID yang diubah: ", id)) { std::cout << "Ubah dibatalkan.\n"; return; }
    Node* node = findById(head, id);
    if (node == nullptr) { std::cout << "ID tidak ditemukan.\n"; return; }
    Candidate before = node->data;
    Candidate temp = before;
    std::cout << "Masukkan data baru (ID tetap " << id << ")\n";
    if (!askString("Nama: ", temp.nama)) { std::cout << "Ubah dibatalkan.\n"; return; }
    if (!askDouble("Volume tersedia (L/hari): ", temp.volumeTersedia)) { std::cout << "Ubah dibatalkan.\n"; return; }
    if (!askDouble("Indeks kualitas (0-100): ", temp.indeksKualitas)) { std::cout << "Ubah dibatalkan.\n"; return; }
    if (!askDouble("Kontinuitas (jam/hari, 0-24): ", temp.kontinuitas)) { std::cout << "Ubah dibatalkan.\n"; return; }
    if (!askDouble("Kebutuhan air (L/hari): ", temp.kebutuhan)) { std::cout << "Ubah dibatalkan.\n"; return; }
    if (!askDouble("Jarak distribusi (km): ", temp.jarak)) { std::cout << "Ubah dibatalkan.\n"; return; }
    temp.id = id;
    temp = validateCandidate(temp);
    node->data = temp;
    Action a; a.type = ActionType::UPDATE; a.before = before; a.after = temp; a.description = "UPDATE " + id;
    if (!push(stack, a)) std::cout << "(Peringatan: stack riwayat penuh)\n";
    dirtyScore = true;
    std::cout << "Record diubah. Status: " << statusToString(temp.status);
    if (!temp.alasanStatus.empty()) std::cout << " (" << temp.alasanStatus << ")";
    std::cout << "\n";
}

static void doDelete(Node*& head, ActionStack& stack, bool& dirtyScore) {
    if (head == nullptr) { std::cout << "List kosong.\n"; return; }
    std::string id;
    if (!askString("ID yang dihapus: ", id)) { std::cout << "Hapus dibatalkan.\n"; return; }
    Node* node = findById(head, id);
    if (node == nullptr) { std::cout << "ID tidak ditemukan.\n"; return; }
    Candidate before = node->data;
    bool deleted = false;
    head = deleteById(head, id, deleted);
    if (deleted) {
        Action a; a.type = ActionType::DELETE_REC; a.before = before; a.description = "DELETE " + id;
        if (!push(stack, a)) std::cout << "(Peringatan: stack riwayat penuh)\n";
        dirtyScore = true;
        std::cout << "Record " << id << " dihapus.\n";
    } else {
        std::cout << "Gagal menghapus.\n";
    }
}

static void doCalc(Node* head, bool& scoresReady) {
    if (head == nullptr) { std::cout << "List kosong. Muat/tambah data dulu.\n"; return; }
    calculateScores(head); // call stack: calculateScores -> collectMinMax/calculateM1/calculateM2 -> normalizeScore
    scoresReady = true;
    int valid=0, incomplete=0, invalid=0;
    for (Node* cur=head; cur!=nullptr; cur=cur->next) {
        if (cur->data.status==Status::VALID) valid++;
        else if (cur->data.status==Status::DATA_INCOMPLETE) incomplete++;
        else invalid++;
    }
    std::cout << "Skor dihitung. VALID=" << valid << ", DATA_INCOMPLETE=" << incomplete << ", INVALID=" << invalid << "\n";
    std::cout << "Hanya record VALID yang mendapat skor/ranking.\n";
}

static void doRanking(Node* head, bool scoresReady) {
    if (head == nullptr) { std::cout << "List kosong.\n"; return; }
    if (!scoresReady) { std::cout << "Skor belum dihitung. Jalankan menu 6 dulu.\n"; return; }
    Candidate ranked[1000];
    int nValid = collectValidToArray(head, ranked, 1000);
    selectionSortRanking(ranked, nValid);
    if (nValid == 0) {
        std::cout << "Tidak ada record VALID untuk diranking.\n";
    } else {
        std::cout << std::left << std::setw(5) << "Rank" << std::setw(10) << "ID" << std::setw(12) << "Nama"
                  << std::right << std::setw(10) << "M1" << std::setw(10) << "M2" << std::setw(10) << "S" << std::setw(10) << "Defisit" << "\n";
        std::cout << std::string(67, '-') << "\n";
        for (int i = 0; i < nValid; i++) {
            const Candidate& c = ranked[i];
            std::cout << std::left << std::setw(5) << (i+1) << std::setw(10) << c.id << std::setw(12) << c.nama
                      << std::right << std::fixed << std::setprecision(2)
                      << std::setw(10) << c.m1 << std::setw(10) << c.m2 << std::setw(10) << c.s << std::setw(10) << c.defisit << "\n";
        }
    }
    printNonRankingReasons(head);
}

static void doSearch(Node* head) {
    if (head == nullptr) { std::cout << "List kosong.\n"; return; }
    std::string mode;
    if (!askString("Cari berdasarkan (1=ID, 2=Nama): ", mode)) { std::cout << "Cari dibatalkan.\n"; return; }
    if (mode == "1") {
        std::string id;
        if (!askString("Masukkan ID: ", id)) { std::cout << "Cari dibatalkan.\n"; return; }
        Node* found = linearSearchById(head, id);
        if (!found) { std::cout << "Data tidak ditemukan untuk ID: " << id << "\n"; return; }
        std::cout << "Data ditemukan:\n";
        printCandidateDetail(found->data);
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "M1: " << found->data.m1 << " | M2: " << found->data.m2 << " | S: " << found->data.s << "\n";
    } else if (mode == "2") {
        std::string nama;
        if (!askString("Masukkan Nama: ", nama)) { std::cout << "Cari dibatalkan.\n"; return; }
        Node* found = linearSearchByNama(head, nama);
        if (!found) { std::cout << "Data tidak ditemukan untuk nama: " << nama << "\n"; return; }
        std::cout << "Data ditemukan:\n";
        printCandidateDetail(found->data);
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "M1: " << found->data.m1 << " | M2: " << found->data.m2 << " | S: " << found->data.s << "\n";
    } else {
        std::cout << "Pilihan cari tidak valid.\n";
    }
}

static bool doUndo(Node*& head, ActionStack& stack, bool& dirtyScore) {
    Action a;
    if (!pop(stack, a)) { std::cout << "Riwayat kosong, tidak ada yang bisa di-undo.\n"; return false; }
    if (a.type == ActionType::ADD) {
        bool deleted=false;
        head = deleteById(head, a.after.id, deleted);
        std::cout << "Undo ADD: " << a.after.id << (deleted ? " dihapus kembali." : " (gagal hapus).") << "\n";
    } else if (a.type == ActionType::DELETE_REC) {
        if (idExists(head, a.before.id)) {
            std::cout << "Undo DELETE gagal: ID sudah ada.\n";
        } else {
            head = insertBack(head, a.before);
            std::cout << "Undo DELETE: " << a.before.id << " dikembalikan.\n";
        }
    } else if (a.type == ActionType::UPDATE) {
        Node* node = findById(head, a.after.id);
        if (!node) node = findById(head, a.before.id);
        if (!node) std::cout << "Undo UPDATE gagal: record tidak ditemukan.\n";
        else { node->data = a.before; std::cout << "Undo UPDATE: " << a.before.id << " dikembalikan.\n"; }
    }
    dirtyScore = true;
    return true;
}

static void doSave(Node* head) {
    if (head == nullptr) { std::cout << "List kosong, tidak ada yang disimpan.\n"; return; }
    InputResult r = ask("Path simpan [data/output_saved.csv]: ");
    if (r.eof) { std::cout << "\nEOF.\n"; return; }
    std::string path = r.line.empty() ? "data/output_saved.csv" : r.line;
    std::string err;
    if (!saveCsv(path, head, err)) { std::cout << "Gagal simpan: " << err << "\n"; return; }
    std::cout << "Data disimpan ke " << path << "\n";
}

static void doSaveReport(Node* head, bool scoresReady) {
    if (head == nullptr) { std::cout << "List kosong, tidak ada laporan.\n"; return; }
    if (!scoresReady) { std::cout << "Skor belum dihitung. Jalankan menu 6 dulu.\n"; return; }
    InputResult r = ask("Path laporan [data/laporan_ranking.csv]: ");
    if (r.eof) { std::cout << "\nEOF.\n"; return; }
    std::string path = r.line.empty() ? "data/laporan_ranking.csv" : r.line;
    std::string err;
    if (!saveReport(path, head, err)) { std::cout << "Gagal simpan laporan: " << err << "\n"; return; }
    std::cout << "Laporan disimpan ke " << path << "\n";
}

int main() {
    Node* head = nullptr;
    ActionStack stack;
    initStack(stack);
    bool scoresReady = false;
    bool dirtyScore = true;

    std::cout << "Aplikasi K04 - Pemantauan & Distribusi Air Bersih (C++17)\n";
    std::cout << "Catatan: simulasi data sintetis; bukan sistem nyata/lab.\n";

    while (true) {
        printMenu();
        std::cout << "Pilih menu: ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            std::cout << "\nEOF terdeteksi. Keluar aman.\n";
            break;
        }
        line = trim(line);
        if (line.empty()) { std::cout << "Input kosong.\n"; continue; }
        int choice = -1;
        if (!parseIntLine(line, choice)) { std::cout << "Input tidak valid. Masukkan angka menu.\n"; continue; }

        if (choice == 1) { doLoad(head, dirtyScore); scoresReady = false; }
        else if (choice == 2) { doShow(head, scoresReady && !dirtyScore); }
        else if (choice == 3) { doAdd(head, stack, dirtyScore); scoresReady = false; }
        else if (choice == 4) { doUpdate(head, stack, dirtyScore); scoresReady = false; }
        else if (choice == 5) { doDelete(head, stack, dirtyScore); scoresReady = false; }
        else if (choice == 6) { doCalc(head, scoresReady); dirtyScore = false; }
        else if (choice == 7) { doRanking(head, scoresReady && !dirtyScore); }
        else if (choice == 8) { doSearch(head); }
        else if (choice == 9) {
            std::cout << "1. Tampilkan riwayat\n2. Undo aksi terakhir\nPilih: ";
            std::string s2;
            if (!std::getline(std::cin, s2)) { std::cout << "\nEOF. Keluar.\n"; break; }
            s2 = trim(s2);
            int sub=0;
            if (!parseIntLine(s2, sub)) { std::cout << "Input tidak valid.\n"; continue; }
            if (sub==1) printStack(stack);
            else if (sub==2) { if (doUndo(head, stack, dirtyScore)) scoresReady = false; }
            else std::cout << "Pilihan tidak valid.\n";
        }
        else if (choice == 10) { doSave(head); }
        else if (choice == 11) { doSaveReport(head, scoresReady && !dirtyScore); }
        else if (choice == 0) { std::cout << "Keluar.\n"; break; }
        else { std::cout << "Pilihan menu tidak valid.\n"; }
    }

    clearList(head);
    std::cout << "Semua memori dibersihkan.\n";
    return 0;
}
