#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

enum class Status { VALID, DATA_INCOMPLETE, INVALID };

struct Candidate {
    std::string id;
    std::string nama;
    double volumeTersedia = 0.0;
    double indeksKualitas = 0.0;
    double kontinuitas = 0.0;
    double kebutuhan = 0.0;
    double defisit = 0.0;
    double jarak = 0.0;
    Status status = Status::VALID;
    std::string alasanStatus;
    double scoreVolume = 0.0;
    double scoreKualitas = 0.0;
    double scoreKontinuitas = 0.0;
    double scoreKebutuhan = 0.0;
    double scoreDefisit = 0.0;
    double scoreJarak = 0.0;
    double m1 = 0.0;
    double m2 = 0.0;
    double s = 0.0;
};

std::string statusToString(Status st) {
    if (st == Status::VALID) return "VALID";
    if (st == Status::DATA_INCOMPLETE) return "DATA_INCOMPLETE";
    return "INVALID";
}

// [Linked List manual] Node menyimpan Candidate + pointer next; bukan std::list.
// [Pointer] head/cur/prev dipakai untuk traversal, update, dan relink saat hapus.
struct Node {
    Candidate data;
    Node* next;
    explicit Node(const Candidate& c) : data(c), next(nullptr) {}
};

enum class ActionType { ADD, UPDATE, DELETE_REC };

struct Action {
    ActionType type = ActionType::ADD;
    Candidate before;
    Candidate after;
    std::string description;
};

// [Stack LIFO manual] Array tetap + top; push saat aksi, pop saat undo (bukan std::stack).
struct ActionStack {
    static const int MAX = 200;
    Action items[MAX];
    int top = -1;
};

struct MinMax {
    double volMin = 0.0, volMax = 0.0;
    double kualMin = 0.0, kualMax = 0.0;
    double kontMin = 0.0, kontMax = 0.0;
    double kebMin = 0.0, kebMax = 0.0;
    double defMin = 0.0, defMax = 0.0;
    double jarMin = 0.0, jarMax = 0.0;
    bool initialized = false;
};

std::string trim(const std::string& input) {
    std::size_t begin = 0;
    while (begin < input.size() &&
           std::isspace(static_cast<unsigned char>(input[begin])) != 0) {
        ++begin;
    }
    std::size_t end = input.size();
    while (end > begin &&
           std::isspace(static_cast<unsigned char>(input[end - 1])) != 0) {
        --end;
    }
    return input.substr(begin, end - begin);
}

std::vector<std::string> splitCSV(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    bool inQuotes = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current += '"';
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                current += ch;
            }
        } else if (ch == '"') {
            inQuotes = true;
        } else if (ch == ',') {
            fields.push_back(current);
            current.clear();
        } else {
            current += ch;
        }
    }
    fields.push_back(current);
    return fields;
}

bool parseDoubleStrict(const std::string& raw, double& value) {
    std::string text = trim(raw);
    if (text.empty()) return false;
    std::istringstream stream(text);
    if (!(stream >> value)) return false;
    char extra = '\0';
    if (stream >> extra) return false;
    return std::isfinite(value);
}

Status combineStatus(Status current, Status added) {
    if (current == Status::INVALID || added == Status::INVALID) return Status::INVALID;
    if (current == Status::DATA_INCOMPLETE || added == Status::DATA_INCOMPLETE) {
        return Status::DATA_INCOMPLETE;
    }
    return Status::VALID;
}

void applyNumber(const std::string& raw, double& target, double low, double high,
                 const std::string& name, Status& status, std::string& reason) {
    std::string text = trim(raw);
    if (text.empty()) {
        status = combineStatus(status, Status::DATA_INCOMPLETE);
        reason += name + " kosong; ";
        target = 0.0;
        return;
    }
    double value = 0.0;
    if (!parseDoubleStrict(text, value) || value < low || value > high) {
        status = Status::INVALID;
        reason += name + " di luar rentang; ";
        target = 0.0;
        return;
    }
    target = value;
}

bool buildCandidate(const std::string& rawId, const std::string& rawNama,
                    const std::string& rawVolume, const std::string& rawKualitas,
                    const std::string& rawKontinuitas, const std::string& rawKebutuhan,
                    const std::string& rawJarak, Candidate& out) {
    out = Candidate();
    out.id = trim(rawId);
    out.nama = trim(rawNama);
    Status status = Status::VALID;
    std::string reason;
    if (out.id.empty()) {
        status = Status::INVALID;
        reason += "ID kosong; ";
    }
    if (out.nama.empty()) {
        status = combineStatus(status, Status::DATA_INCOMPLETE);
        reason += "nama kosong; ";
    }
    applyNumber(rawVolume, out.volumeTersedia, 0.0, 1e12, "volume", status, reason);
    applyNumber(rawKualitas, out.indeksKualitas, 0.0, 100.0, "indeks kualitas", status, reason);
    applyNumber(rawKontinuitas, out.kontinuitas, 0.0, 24.0, "kontinuitas", status, reason);
    applyNumber(rawKebutuhan, out.kebutuhan, 0.0, 1e12, "kebutuhan", status, reason);
    applyNumber(rawJarak, out.jarak, 0.0, 1e12, "jarak", status, reason);
    if (status == Status::VALID && out.kebutuhan > out.volumeTersedia) {
        out.defisit = out.kebutuhan - out.volumeTersedia;
    }
    out.status = status;
    out.alasanStatus = reason;
    return true;
}

Status statusFromString(const std::string& raw) {
    std::string text = trim(raw);
    if (text == "VALID") return Status::VALID;
    if (text == "DATA_INCOMPLETE") return Status::DATA_INCOMPLETE;
    return Status::INVALID;
}

std::string makeId(int n) {
    std::string digits = std::to_string(n);
    if (digits.size() == 1) digits = "0" + digits;
    return "K04-" + digits;
}

// [Searching manual] Linear Search ID: bandingkan tiap node dari head (bukan std::find).
Node* findNode(Node* head, const std::string& id) {
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.id == id) return cur;
    }
    return nullptr;
}

// [Searching manual] Linear Search nama dengan kunci eksak.
Node* findByName(Node* head, const std::string& nama) {
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.nama == nama) return cur;
    }
    return nullptr;
}

void insertBack(Node*& head, const Candidate& value) {
    Node* node = new Node(value);
    if (head == nullptr) {
        head = node;
        return;
    }
    Node* cur = head;
    while (cur->next != nullptr) cur = cur->next;
    cur->next = node;
}

bool updateById(Node* head, const std::string& id, const Candidate& value) {
    Node* node = findNode(head, id);
    if (node == nullptr) return false;
    node->data = value;
    return true;
}

bool deleteById(Node*& head, const std::string& id, Candidate& removed) {
    Node* cur = head;
    Node* prev = nullptr;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            removed = cur->data;
            if (prev == nullptr) head = cur->next;
            else prev->next = cur->next;
            delete cur;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

int countNodes(Node* head) {
    int count = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next) ++count;
    return count;
}

void clearList(Node*& head) {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

void initStack(ActionStack& stack) {
    stack.top = -1;
}

bool isEmpty(const ActionStack& stack) {
    return stack.top < 0;
}

bool isFull(const ActionStack& stack) {
    return stack.top >= ActionStack::MAX - 1;
}

bool push(ActionStack& stack, const Action& action) {
    if (isFull(stack)) return false;
    stack.items[++stack.top] = action;
    return true;
}

bool pop(ActionStack& stack, Action& out) {
    if (isEmpty(stack)) return false;
    out = stack.items[stack.top--];
    return true;
}

const Action* peek(const ActionStack& stack) {
    if (isEmpty(stack)) return nullptr;
    return &stack.items[stack.top];
}

std::string actionTypeToString(ActionType type) {
    if (type == ActionType::ADD) return "TAMBAH";
    if (type == ActionType::UPDATE) return "UBAH";
    return "HAPUS";
}

void printHistory(const ActionStack& stack) {
    if (isEmpty(stack)) {
        std::cout << "Riwayat kosong.\n";
        return;
    }
    const Action* top = peek(stack);
    std::cout << "Jumlah aksi: " << (stack.top + 1)
              << "; teratas: " << top->description << "\n";
    for (int i = stack.top; i >= 0; --i) {
        std::cout << "  " << (i + 1) << ". " << actionTypeToString(stack.items[i].type)
                  << " - " << stack.items[i].description << "\n";
    }
}

void collectMinMax(Node* head, MinMax& mm) {
    mm = MinMax();
    bool first = true;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.status != Status::VALID) continue;
        const Candidate& c = cur->data;
        if (first) {
            mm.volMin = mm.volMax = c.volumeTersedia;
            mm.kualMin = mm.kualMax = c.indeksKualitas;
            mm.kontMin = mm.kontMax = c.kontinuitas;
            mm.kebMin = mm.kebMax = c.kebutuhan;
            mm.defMin = mm.defMax = c.defisit;
            mm.jarMin = mm.jarMax = c.jarak;
            first = false;
            continue;
        }
        mm.volMin = std::min(mm.volMin, c.volumeTersedia);
        mm.volMax = std::max(mm.volMax, c.volumeTersedia);
        mm.kualMin = std::min(mm.kualMin, c.indeksKualitas);
        mm.kualMax = std::max(mm.kualMax, c.indeksKualitas);
        mm.kontMin = std::min(mm.kontMin, c.kontinuitas);
        mm.kontMax = std::max(mm.kontMax, c.kontinuitas);
        mm.kebMin = std::min(mm.kebMin, c.kebutuhan);
        mm.kebMax = std::max(mm.kebMax, c.kebutuhan);
        mm.defMin = std::min(mm.defMin, c.defisit);
        mm.defMax = std::max(mm.defMax, c.defisit);
        mm.jarMin = std::min(mm.jarMin, c.jarak);
        mm.jarMax = std::max(mm.jarMax, c.jarak);
    }
    mm.initialized = !first;
}

double normalizeScore(double x, double low, double high, bool higherIsBetter) {
    if (std::fabs(high - low) < 1e-12) return 50.0;
    double score = higherIsBetter ? (x - low) / (high - low) : (high - x) / (high - low);
    score = std::clamp(score, 0.0, 1.0) * 100.0;
    return score;
}

double scoreVolumeTersedia(double x, const MinMax& mm) {
    return normalizeScore(x, mm.volMin, mm.volMax, true);
}

double scoreIndeksKualitas(double x, const MinMax& mm) {
    return normalizeScore(x, mm.kualMin, mm.kualMax, true);
}

double scoreKontinuitas(double x, const MinMax& mm) {
    return normalizeScore(x, mm.kontMin, mm.kontMax, true);
}

double scoreKebutuhanAir(double x, const MinMax& mm) {
    return normalizeScore(x, mm.kebMin, mm.kebMax, true);
}

double scoreDefisitKebutuhan(double x, const MinMax& mm) {
    return normalizeScore(x, mm.defMin, mm.defMax, true);
}

double scoreJarakDistribusi(double x, const MinMax& mm) {
    return normalizeScore(x, mm.jarMin, mm.jarMax, false);
}

void calculateM1(Candidate& c) {
    c.m1 = 0.40 * c.scoreVolume + 0.35 * c.scoreKualitas + 0.25 * c.scoreKontinuitas;
}

void calculateM2(Candidate& c) {
    c.m2 = 0.45 * c.scoreKebutuhan + 0.30 * c.scoreDefisit + 0.25 * c.scoreJarak;
}

// [Call Stack] frame: calculateScores -> collectMinMax/normalizeScore -> calculateM1/M2.
void calculateScores(Node* head) {
    MinMax mm;
    collectMinMax(head, mm);
    if (!mm.initialized) return;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        Candidate& c = cur->data;
        if (c.status != Status::VALID) continue;
        c.scoreVolume = scoreVolumeTersedia(c.volumeTersedia, mm);
        c.scoreKualitas = scoreIndeksKualitas(c.indeksKualitas, mm);
        c.scoreKontinuitas = scoreKontinuitas(c.kontinuitas, mm);
        c.scoreKebutuhan = scoreKebutuhanAir(c.kebutuhan, mm);
        c.scoreDefisit = scoreDefisitKebutuhan(c.defisit, mm);
        c.scoreJarak = scoreJarakDistribusi(c.jarak, mm);
        calculateM1(c);
        calculateM2(c);
        c.s = 0.50 * c.m1 + 0.50 * c.m2;
    }
}

// [Call Stack] frame: menuLoop -> doCalculate -> calculateScores -> calculateM1/M2.
void doCalculate(Node* head, bool& ready) {
    int validCount = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.status == Status::VALID) ++validCount;
    }
    if (validCount == 0) {
        ready = false;
        std::cout << "Tidak ada data VALID untuk dihitung.\n";
        return;
    }
    calculateScores(head);
    ready = true;
    std::cout << "Skor dihitung untuk " << validCount << " record VALID.\n";
}

// [Sorting manual] Selection Sort: cari indeks terbaik lalu tukar (bukan std::sort).
bool isBetterRanking(const Candidate& a, const Candidate& b) {
    if (std::fabs(a.s - b.s) > 1e-12) return a.s > b.s;
    if (std::fabs(a.m1 - b.m1) > 1e-12) return a.m1 > b.m1;
    return a.id < b.id;
}

void selectionSortRanking(std::vector<Candidate>& arr) {
    for (std::size_t i = 0; i + 1 < arr.size(); ++i) {
        std::size_t best = i;
        for (std::size_t j = i + 1; j < arr.size(); ++j) {
            if (isBetterRanking(arr[j], arr[best])) best = j;
        }
        if (best != i) std::swap(arr[i], arr[best]);
    }
}

void buildRanking(Node* head, std::vector<Candidate>& ranked) {
    ranked.clear();
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.status == Status::VALID) ranked.push_back(cur->data);
    }
    selectionSortRanking(ranked);
}

std::string csvEscape(const std::string& value) {
    if (value.find_first_of(",\"\n") == std::string::npos) return value;
    std::string result = "\"";
    for (char ch : value) {
        if (ch == '"') result += "\"\"";
        else result += ch;
    }
    result += '"';
    return result;
}

bool loadCSV(Node*& head, const std::string& path, std::string& error) {
    std::ifstream in(path);
    if (!in) {
        error = "gagal membuka " + path;
        return false;
    }
    std::string header;
    if (!std::getline(in, header)) {
        error = "file kosong";
        return false;
    }
    std::vector<std::string> columns = splitCSV(header);
    if (columns.size() != 10 || trim(columns[0]) != "id") {
        error = "header bukan 10 kolom";
        return false;
    }

    Node* loaded = nullptr;
    std::string line;
    int lineNumber = 1;
    while (std::getline(in, line)) {
        ++lineNumber;
        if (trim(line).empty()) continue;
        std::vector<std::string> fields = splitCSV(line);
        if (fields.size() != 10) {
            error = "baris " + std::to_string(lineNumber) + " bukan 10 kolom";
            clearList(loaded);
            return false;
        }
        int seed = 0;
        std::istringstream seedStream(trim(fields[9]));
        if (!(seedStream >> seed) || seed != 42) {
            error = "baris " + std::to_string(lineNumber) + " seed bukan 42";
            clearList(loaded);
            return false;
        }
        Candidate c;
        buildCandidate(fields[0], fields[1], fields[2], fields[3], fields[4],
                       fields[5], fields[6], c);
        std::string rawStatus = trim(fields[7]);
        Status fileStatus = statusFromString(rawStatus);
        if (rawStatus != "VALID" && rawStatus != "DATA_INCOMPLETE" && rawStatus != "INVALID") {
            c.status = Status::INVALID;
            c.alasanStatus += "status tidak dikenal; ";
        } else {
            c.status = combineStatus(c.status, fileStatus);
        }
        if (c.status != Status::VALID && c.alasanStatus.empty()) {
            c.alasanStatus = "status dari file: " + statusToString(fileStatus) + "; ";
        }
        if (trim(fields[8]) != "SYNTHETIC") {
            c.status = Status::INVALID;
            c.alasanStatus += "data_origin bukan SYNTHETIC; ";
        }
        if (findNode(loaded, c.id) != nullptr) {
            error = "baris " + std::to_string(lineNumber) + " ID duplikat";
            clearList(loaded);
            return false;
        }
        insertBack(loaded, c);
    }
    if (countNodes(loaded) == 0) {
        error = "tidak ada baris data";
        clearList(loaded);
        return false;
    }
    clearList(head);
    head = loaded;
    return true;
}

bool saveCSV(Node* head, const std::string& path) {
    std::ofstream out(path);
    if (!out) return false;
    out << "id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,";
    out << "kontinuitas_jam_per_hari,kebutuhan_air_l_per_hari,jarak_distribusi_km,";
    out << "status,data_origin,seed\n";
    out << std::setprecision(10);
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        const Candidate& c = cur->data;
        out << csvEscape(c.id) << ',' << csvEscape(c.nama) << ','
            << c.volumeTersedia << ',' << c.indeksKualitas << ','
            << c.kontinuitas << ',' << c.kebutuhan << ',' << c.jarak << ','
            << statusToString(c.status) << ",SYNTHETIC,42\n";
    }
    return true;
}

bool saveReport(Node* head, const std::string& path) {
    std::ofstream out(path);
    if (!out) return false;
    int valid = 0, incomplete = 0, invalid = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.status == Status::VALID) ++valid;
        else if (cur->data.status == Status::DATA_INCOMPLETE) ++incomplete;
        else ++invalid;
    }
    out << "Laporan ranking K04 (simulasi)\n";
    out << "VALID=" << valid << " DATA_INCOMPLETE=" << incomplete
        << " INVALID=" << invalid << "\n\n";
    std::vector<Candidate> ranked;
    buildRanking(head, ranked);
    out << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < ranked.size(); ++i) {
        out << (i + 1) << ',' << ranked[i].id << ',' << ranked[i].nama << ','
            << ranked[i].s << ',' << ranked[i].m1 << ',' << ranked[i].m2 << '\n';
    }
    out << "\nRecord non-VALID (alasan):\n";
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.status == Status::VALID) continue;
        out << cur->data.id << ',' << statusToString(cur->data.status) << ','
            << cur->data.alasanStatus << '\n';
    }
    return true;
}

bool readLine(const std::string& label, std::string& out) {
    std::cout << label;
    if (!std::getline(std::cin, out)) return false;
    return true;
}

int readMenuChoice() {
    std::string line;
    if (!std::getline(std::cin, line)) return -1;
    line = trim(line);
    if (line.empty()) {
        std::cout << "Input kosong. Masukkan pilihan 0-11.\n";
        return -2;
    }
    std::istringstream stream(line);
    int choice = 0;
    char extra = '\0';
    if (!(stream >> choice) || (stream >> extra) || choice < 0 || choice > 11) {
        std::cout << "Pilihan tidak valid. Masukkan angka 0-11.\n";
        return -2;
    }
    return choice;
}

void printMenu() {
    std::cout << "\n=== K04 Pemantauan & Distribusi Air Bersih ===\n"
              << "1. Muat data.csv   2. Tampil   3. Tambah   4. Ubah   5. Hapus\n"
              << "6. Hitung skor     7. Ranking  8. Cari     9. Riwayat/Undo\n"
              << "10. Simpan CSV     11. Simpan laporan   0. Keluar\n"
              << "Pilihan: ";
}

void showData(Node* head, bool ready) {
    if (head == nullptr) {
        std::cout << "Data belum dimuat.\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(2);
    std::cout << std::left << std::setw(9) << "ID"
              << std::setw(12) << "Nama"
              << std::setw(18) << "Status"
              << std::setw(9) << "M1"
              << std::setw(9) << "M2"
              << std::setw(9) << "S" << "\n";
    std::cout << std::string(66, '-') << "\n";
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        const Candidate& c = cur->data;
        std::cout << std::left << std::setw(9) << c.id
                  << std::setw(12) << c.nama
                  << std::setw(18) << statusToString(c.status);
        if (ready && c.status == Status::VALID) {
            std::cout << std::fixed << std::setprecision(2)
                      << std::setw(9) << c.m1 << std::setw(9) << c.m2
                      << std::setw(9) << c.s;
        } else {
            std::cout << std::setw(9) << "-" << std::setw(9) << "-"
                      << std::setw(9) << "-";
        }
        std::cout << "\n";
    }
}

void showRanking(Node* head, bool ready) {
    if (!ready) {
        std::cout << "Skor belum dihitung. Jalankan menu 6 terlebih dahulu.\n";
        return;
    }
    std::vector<Candidate> ranked;
    buildRanking(head, ranked);
    if (ranked.empty()) {
        std::cout << "Tidak ada record VALID untuk diranking.\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < ranked.size(); ++i) {
        const Candidate& c = ranked[i];
        std::cout << (i + 1) << ". " << c.id << " " << c.nama
                  << " S=" << c.s << " M1=" << c.m1 << " M2=" << c.m2 << "\n";
    }
}

void doSearch(Node* head) {
    std::cout << "Cari berdasarkan: 1.ID  2.Nama\n";
    std::string mode;
    if (!readLine("Pilihan: ", mode)) return;
    std::string key;
    if (!readLine("Kunci: ", key)) return;
    key = trim(key);
    if (key.empty()) {
        std::cout << "Kunci kosong.\n";
        return;
    }
    Node* found = nullptr;
    if (trim(mode) == "1") found = findNode(head, key);
    else if (trim(mode) == "2") found = findByName(head, key);
    else {
        std::cout << "Mode tidak dikenal.\n";
        return;
    }
    if (found == nullptr) {
        std::cout << "Record tidak ditemukan.\n";
        return;
    }
    const Candidate& c = found->data;
    std::cout << std::fixed << std::setprecision(2)
              << "Ditemukan: " << c.id << " | " << c.nama
              << " | " << statusToString(c.status)
              << " | volume=" << c.volumeTersedia
              << " | kualitas=" << c.indeksKualitas
              << " | kontinuitas=" << c.kontinuitas
              << " | kebutuhan=" << c.kebutuhan
              << " | defisit=" << c.defisit
              << " | jarak=" << c.jarak << "\n";
    if (!c.alasanStatus.empty()) std::cout << "Alasan: " << c.alasanStatus << "\n";
}

void doAdd(Node*& head, ActionStack& history, bool& ready) {
    std::string defaultId = makeId(countNodes(head) + 1);
    std::string id;
    if (!readLine("ID (Enter untuk " + defaultId + "): ", id)) return;
    id = trim(id);
    if (id.empty()) id = defaultId;
    if (findNode(head, id) != nullptr) {
        std::cout << "ID sudah ada. Tambah dibatalkan.\n";
        return;
    }
    std::string nama, volume, kualitas, kontinuitas, kebutuhan, jarak;
    if (!readLine("Nama: ", nama) ||
        !readLine("Volume liter/hari: ", volume) ||
        !readLine("Indeks kualitas 0-100: ", kualitas) ||
        !readLine("Kontinuitas jam/hari 0-24: ", kontinuitas) ||
        !readLine("Kebutuhan liter/hari: ", kebutuhan) ||
        !readLine("Jarak km: ", jarak)) {
        std::cout << "Input terputus. Tambah dibatalkan.\n";
        return;
    }
    Candidate c;
    buildCandidate(id, nama, volume, kualitas, kontinuitas, kebutuhan, jarak, c);
    insertBack(head, c);
    Action action;
    action.type = ActionType::ADD;
    action.after = c;
    action.description = "Tambah " + c.id;
    if (!push(history, action)) std::cout << "Riwayat penuh; aksi tidak dapat di-undo.\n";
    ready = false;
    std::cout << "Record " << c.id << " ditambahkan (" << statusToString(c.status) << ").\n";
}

void doUpdate(Node*& head, ActionStack& history, bool& ready) {
    std::string id;
    if (!readLine("ID yang diubah: ", id)) return;
    id = trim(id);
    Node* node = findNode(head, id);
    if (node == nullptr) {
        std::cout << "ID tidak ditemukan.\n";
        return;
    }
    Candidate before = node->data;
    std::string nama, volume, kualitas, kontinuitas, kebutuhan, jarak;
    if (!readLine("Nama: ", nama) ||
        !readLine("Volume liter/hari: ", volume) ||
        !readLine("Indeks kualitas 0-100: ", kualitas) ||
        !readLine("Kontinuitas jam/hari 0-24: ", kontinuitas) ||
        !readLine("Kebutuhan liter/hari: ", kebutuhan) ||
        !readLine("Jarak km: ", jarak)) {
        std::cout << "Input terputus. Ubah dibatalkan.\n";
        return;
    }
    Candidate updated;
    buildCandidate(id, nama, volume, kualitas, kontinuitas, kebutuhan, jarak, updated);
    if (!updateById(head, id, updated)) {
        std::cout << "Gagal mengubah record.\n";
        return;
    }
    Action action;
    action.type = ActionType::UPDATE;
    action.before = before;
    action.after = updated;
    action.description = "Ubah " + id;
    if (!push(history, action)) std::cout << "Riwayat penuh; aksi tidak dapat di-undo.\n";
    ready = false;
    std::cout << "Record " << id << " diubah.\n";
}

void doDelete(Node*& head, ActionStack& history, bool& ready) {
    std::string id;
    if (!readLine("ID yang dihapus: ", id)) return;
    id = trim(id);
    Candidate removed;
    if (!deleteById(head, id, removed)) {
        std::cout << "ID tidak ditemukan.\n";
        return;
    }
    Action action;
    action.type = ActionType::DELETE_REC;
    action.before = removed;
    action.description = "Hapus " + id;
    if (!push(history, action)) std::cout << "Riwayat penuh; aksi tidak dapat di-undo.\n";
    ready = false;
    std::cout << "Record " << id << " dihapus.\n";
}

void doUndo(Node*& head, ActionStack& history, bool& ready) {
    printHistory(history);
    if (isEmpty(history)) return;
    std::string answer;
    if (!readLine("Undo aksi terakhir? (y/n): ", answer)) return;
    if (trim(answer) != "y" && trim(answer) != "Y") return;
    Action action;
    if (!pop(history, action)) {
        std::cout << "Riwayat kosong.\n";
        return;
    }
    Candidate ignored;
    if (action.type == ActionType::ADD) {
        deleteById(head, action.after.id, ignored);
    } else if (action.type == ActionType::UPDATE) {
        updateById(head, action.before.id, action.before);
    } else {
        insertBack(head, action.before);
    }
    ready = false;
    std::cout << "Undo " << action.description << " berhasil.\n";
}

int main() {
    Node* head = nullptr;
    ActionStack history;
    initStack(history);
    bool ready = false;

    std::cout << "K04 - simulasi air bersih. Data sintetis seed 42 (bukan data nyata).\n";
    std::cout << "Memuat data.csv secara otomatis...\n";
    std::string error;
    if (loadCSV(head, "data.csv", error)) {
        std::cout << "Muat " << countNodes(head) << " record dari data.csv.\n";
    } else {
        std::cout << "Gagal memuat otomatis: " << error << ". Gunakan menu 1.\n";
    }

    while (true) {
        printMenu();
        int choice = readMenuChoice();
        if (choice == -1) break;
        if (choice == -2) continue;
        std::string path;
        switch (choice) {
            case 1:
                if (!readLine("Path CSV (Enter untuk data.csv): ", path)) break;
                if (trim(path).empty()) path = "data.csv";
                if (loadCSV(head, trim(path), error)) {
                    ready = false;
                    std::cout << "Muat " << countNodes(head) << " record berhasil.\n";
                } else {
                    std::cout << "Gagal muat: " << error << ". Data aktif tidak diubah.\n";
                }
                break;
            case 2:
                showData(head, ready);
                break;
            case 3:
                doAdd(head, history, ready);
                break;
            case 4:
                doUpdate(head, history, ready);
                break;
            case 5:
                doDelete(head, history, ready);
                break;
            case 6:
                doCalculate(head, ready);
                break;
            case 7:
                showRanking(head, ready);
                break;
            case 8:
                doSearch(head);
                break;
            case 9:
                doUndo(head, history, ready);
                break;
            case 10:
                if (!readLine("Path simpan (Enter untuk data.csv): ", path)) break;
                if (trim(path).empty()) path = "data.csv";
                std::cout << (saveCSV(head, trim(path)) ? "CSV tersimpan. " : "Gagal menyimpan CSV. ")
                          << trim(path) << "\n";
                break;
            case 11:
                if (!ready) {
                    std::cout << "Skor belum dihitung. Jalankan menu 6 terlebih dahulu.\n";
                    break;
                }
                if (!readLine("Path laporan (Enter untuk laporan_ranking.csv): ", path)) break;
                if (trim(path).empty()) path = "laporan_ranking.csv";
                std::cout << (saveReport(head, trim(path)) ? "Laporan tersimpan. " : "Gagal menyimpan laporan. ")
                          << trim(path) << "\n";
                break;
            default:
                break;
        }
    }

    clearList(head);
    std::cout << "Selesai.\n";
    return 0;
}
