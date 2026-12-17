#include "utils.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cctype>
#include <cmath>
#include <vector>
#include <iomanip>
#include <cstdlib>

std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) start++;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) end--;
    return s.substr(start, end - start);
}

bool parseDoubleStrict(const std::string& s, double& out) {
    std::string t = trim(s);
    if (t.empty()) return false;
    char* endPtr = nullptr;
    out = std::strtod(t.c_str(), &endPtr);
    if (endPtr == t.c_str() || *endPtr != '\0') return false;
    if (!std::isfinite(out)) return false;
    return true;
}

Candidate validateCandidate(Candidate c) {
    c.alasanStatus.clear();
    c.defisit = 0.0;
    bool hasEmpty = c.id.empty() || c.nama.empty();
    if (hasEmpty) {
        c.status = Status::DATA_INCOMPLETE;
        c.alasanStatus = "field wajib kosong";
        return c;
    }
    if (c.volumeTersedia < 0.0 || c.kebutuhan < 0.0 || c.jarak < 0.0 ||
        c.indeksKualitas < 0.0 || c.indeksKualitas > 100.0 ||
        c.kontinuitas < 0.0 || c.kontinuitas > 24.0) {
        c.status = Status::INVALID;
        c.alasanStatus = "nilai di luar rentang";
        return c;
    }
    c.defisit = c.kebutuhan - c.volumeTersedia;
    if (c.defisit < 0.0) c.defisit = 0.0;
    c.status = Status::VALID;
    return c;
}

static bool splitCsvLine(const std::string& line, std::vector<std::string>& cols, std::string& err) {
    cols.clear();
    std::string field;
    bool inQuotes = false;
    size_t i = 0;
    while (i < line.size()) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    field += '"';
                    i += 2;
                    continue;
                }
                inQuotes = false;
                i++;
                continue;
            }
            field += ch;
            i++;
            continue;
        }
        if (ch == '"') {
            if (!field.empty()) { err = "tanda kutip di tengah field"; return false; }
            inQuotes = true;
            i++;
            continue;
        }
        if (ch == ',') {
            cols.push_back(field);
            field.clear();
            i++;
            continue;
        }
        field += ch;
        i++;
    }
    if (inQuotes) { err = "tanda kutip tidak ditutup"; return false; }
    cols.push_back(field);
    return true;
}

static bool parseSeedStrict(const std::string& s, int& out) {
    std::string t = trim(s);
    if (t.empty()) return false;
    char* endPtr = nullptr;
    long v = std::strtol(t.c_str(), &endPtr, 10);
    if (endPtr == t.c_str() || *endPtr != '\0') return false;
    out = static_cast<int>(v);
    return true;
}

static bool parseLine(const std::string& line, Candidate& out, std::string& err) {
    std::vector<std::string> cols;
    if (!splitCsvLine(line, cols, err)) return false;
    if (cols.size() != 10) {
        err = "jumlah kolom tidak 10";
        return false;
    }
    for (size_t i = 0; i < cols.size(); i++) cols[i] = trim(cols[i]);

    Candidate c;
    c.id = cols[0];
    c.nama = cols[1];
    std::string st = cols[7];
    std::string origin = cols[8];
    std::string seedStr = cols[9];

    bool emptyNumeric = cols[2].empty() || cols[3].empty() || cols[4].empty() || cols[5].empty() || cols[6].empty();
    if (origin != "SYNTHETIC") { err = "data_origin bukan SYNTHETIC"; return false; }
    int seedVal = 0;
    if (!parseSeedStrict(seedStr, seedVal)) { err = "seed tidak valid"; return false; }
    if (seedVal != 42) { err = "seed bukan 42"; return false; }
    if (st != "VALID" && st != "DATA_INCOMPLETE" && st != "INVALID") { err = "status tidak dikenal"; return false; }

    if (emptyNumeric && st == "VALID") { err = "field numerik kosong pada status VALID"; return false; }
    if (!cols[2].empty() && !parseDoubleStrict(cols[2], c.volumeTersedia)) { err = "volume_tersedia tidak valid"; return false; }
    if (!cols[3].empty() && !parseDoubleStrict(cols[3], c.indeksKualitas)) { err = "indeks_kualitas tidak valid"; return false; }
    if (!cols[4].empty() && !parseDoubleStrict(cols[4], c.kontinuitas)) { err = "kontinuitas tidak valid"; return false; }
    if (!cols[5].empty() && !parseDoubleStrict(cols[5], c.kebutuhan)) { err = "kebutuhan tidak valid"; return false; }
    if (!cols[6].empty() && !parseDoubleStrict(cols[6], c.jarak)) { err = "jarak tidak valid"; return false; }

    c = validateCandidate(c);
    if (st == "DATA_INCOMPLETE") {
        c.status = Status::DATA_INCOMPLETE;
        c.alasanStatus = c.alasanStatus.empty() ? "ditandai DATA_INCOMPLETE" : c.alasanStatus;
    } else if (st == "INVALID") {
        c.status = Status::INVALID;
        c.alasanStatus = c.alasanStatus.empty() ? "ditandai INVALID" : c.alasanStatus;
    } else if (st == "VALID" && c.status != Status::VALID) {
        err = "status file VALID tetapi field tidak valid";
        return false;
    }
    out = c;
    return true;
}

LoadResult loadCsvToList(const std::string& path) {
    LoadResult res;
    std::ifstream in(path);
    if (!in) {
        res.error = "gagal membuka file: " + path;
        return res;
    }
    std::string line;
    int lineNo = 0;
    bool headerSeen = false;
    while (std::getline(in, line)) {
        lineNo++;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::string t = trim(line);
        if (t.empty()) continue;
        if (!headerSeen) {
            headerSeen = true;
            if (t.find("id,") != 0) {
                res.error = "header CSV tidak valid pada baris " + std::to_string(lineNo);
                clearList(res.head);
                res.loaded = 0;
                return res;
            }
            continue;
        }
        res.totalRows++;
        Candidate c;
        std::string err;
        if (!parseLine(t, c, err)) {
            res.error = "gagal parse baris " + std::to_string(lineNo) + ": " + err;
            clearList(res.head);
            res.loaded = 0;
            return res;
        }
        if (idExists(res.head, c.id)) {
            res.error = "ID duplikat pada baris " + std::to_string(lineNo) + ": " + c.id;
            clearList(res.head);
            res.loaded = 0;
            return res;
        }
        res.head = insertBack(res.head, c);
        res.loaded++;
    }
    if (in.bad()) {
        res.error = "gagal membaca file: " + path;
        clearList(res.head);
        res.loaded = 0;
        return res;
    }
    if (!headerSeen) {
        res.error = "file CSV kosong";
        clearList(res.head);
        res.loaded = 0;
        return res;
    }
    return res;
}

void printCandidateDetail(const Candidate& c) {
    std::cout << "ID: " << c.id << "\n";
    std::cout << "Nama: " << c.nama << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Volume tersedia (L/hari): " << c.volumeTersedia << "\n";
    std::cout << "Indeks kualitas (0-100): " << c.indeksKualitas << "\n";
    std::cout << "Kontinuitas (jam/hari): " << c.kontinuitas << "\n";
    std::cout << "Kebutuhan (L/hari): " << c.kebutuhan << "\n";
    std::cout << "Defisit (L/hari): " << c.defisit << "\n";
    std::cout << "Jarak (km): " << c.jarak << "\n";
    std::cout << "Status: " << statusToString(c.status) << "\n";
    if (!c.alasanStatus.empty()) std::cout << "Alasan: " << c.alasanStatus << "\n";
}
