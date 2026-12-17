#include "../src/algorithms.h"
#include "../src/utils.h"
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

static const int N = 30;
static const char* DATA_PATH = "data/dataset_synthetic.csv";
static const char* EXPECTED_HEADER = "id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed";

struct VRecord {
    std::string id;
    std::string nama;
    std::string status;
    std::string origin;
    int seed = 0;
    double volume = 0.0;
    double quality = 0.0;
    double continuity = 0.0;
    double need = 0.0;
    double distance = 0.0;
    double deficit = 0.0;
};

struct IndepMinMax {
    double volMin=0, volMax=0;
    double qMin=0, qMax=0;
    double cMin=0, cMax=0;
    double nMin=0, nMax=0;
    double dMin=0, dMax=0;
    double distMin=0, distMax=0;
};

struct ScoreRow {
    std::string id;
    double volumeScore = 0.0;
    double qualityScore = 0.0;
    double continuityScore = 0.0;
    double needScore = 0.0;
    double deficitScore = 0.0;
    double distanceScore = 0.0;
    double deficit = 0.0;
    double m1 = 0.0;
    double m2 = 0.0;
    double s = 0.0;
};

struct Summary {
    double mn = 0.0;
    double mx = 0.0;
    double mean = 0.0;
    double median = 0.0;
    double q1 = 0.0;
    double q3 = 0.0;
    int outliers = 0;
};

struct Scenario {
    const char* name;
    double wVol, wQual, wCont;
    double wNeed, wDef, wDist;
    double wM1, wM2;
};

struct RankRow {
    std::string id;
    double m1 = 0.0;
    double m2 = 0.0;
    double s = 0.0;
    int idx = 0;
};

static std::string trimText(const std::string& s) {
    size_t a = 0;
    while (a < s.size() && std::isspace(static_cast<unsigned char>(s[a]))) a++;
    size_t b = s.size();
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) b--;
    return s.substr(a, b - a);
}

static bool parseDoubleIndep(const std::string& s, double& out) {
    std::string t = trimText(s);
    if (t.empty()) return false;
    char* end = nullptr;
    out = std::strtod(t.c_str(), &end);
    if (end == t.c_str() || *end != '\0') return false;
    return std::isfinite(out);
}

static bool parseIntIndep(const std::string& s, int& out) {
    std::string t = trimText(s);
    if (t.empty()) return false;
    char* end = nullptr;
    long v = std::strtol(t.c_str(), &end, 10);
    if (end == t.c_str() || *end != '\0') return false;
    out = static_cast<int>(v);
    return true;
}

static bool splitCsvIndep(const std::string& line, std::vector<std::string>& cols, std::string& err) {
    cols.clear();
    std::string field;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    field += '"';
                    i++;
                    continue;
                }
                inQuotes = false;
                continue;
            }
            field += ch;
            continue;
        }
        if (ch == '"') {
            if (!field.empty()) { err = "quote di tengah field"; return false; }
            inQuotes = true;
            continue;
        }
        if (ch == ',') {
            cols.push_back(field);
            field.clear();
            continue;
        }
        field += ch;
    }
    if (inQuotes) { err = "quote tidak ditutup"; return false; }
    cols.push_back(field);
    return true;
}

static bool expectedId(const std::string& id, int index) {
    std::string want = "K04-";
    if (index + 1 < 10) want += "0";
    want += std::to_string(index + 1);
    return id == want;
}

static bool expectedNama(const std::string& nama, int index) {
    return nama == "Titik_" + std::to_string(index + 1);
}

static bool loadIndependent(const std::string& path, VRecord out[], int& count, std::string& err) {
    std::ifstream in(path);
    if (!in) { err = "gagal membuka " + path; return false; }
    std::string line;
    int lineNo = 0;
    bool headerSeen = false;
    count = 0;
    while (std::getline(in, line)) {
        lineNo++;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (trimText(line).empty()) continue;
        if (!headerSeen) {
            headerSeen = true;
            if (trimText(line) != EXPECTED_HEADER) { err = "header tidak sesuai pada baris 1"; return false; }
            continue;
        }
        if (count >= N) { err = "lebih dari 30 baris data"; return false; }
        std::vector<std::string> cols;
        if (!splitCsvIndep(line, cols, err)) { err = "baris " + std::to_string(lineNo) + ": " + err; return false; }
        if (cols.size() != 10) { err = "baris " + std::to_string(lineNo) + ": jumlah kolom bukan 10"; return false; }
        for (size_t i = 0; i < cols.size(); i++) cols[i] = trimText(cols[i]);
        VRecord r;
        r.id = cols[0];
        r.nama = cols[1];
        r.status = cols[7];
        r.origin = cols[8];
        if (!expectedId(r.id, count)) { err = "baris " + std::to_string(lineNo) + ": ID tidak sesuai urutan/unik"; return false; }
        if (!expectedNama(r.nama, count)) { err = "baris " + std::to_string(lineNo) + ": nama tidak sesuai";
            return false; }
        for (int i = 0; i < count; i++) {
            if (out[i].id == r.id) { err = "ID duplikat: " + r.id; return false; }
            if (out[i].nama == r.nama) { err = "nama duplikat: " + r.nama; return false; }
        }
        if (!parseDoubleIndep(cols[2], r.volume) || !parseDoubleIndep(cols[3], r.quality) ||
            !parseDoubleIndep(cols[4], r.continuity) || !parseDoubleIndep(cols[5], r.need) ||
            !parseDoubleIndep(cols[6], r.distance)) {
            err = "baris " + std::to_string(lineNo) + ": numerik tidak valid";
            return false;
        }
        if (!parseIntIndep(cols[9], r.seed)) { err = "baris " + std::to_string(lineNo) + ": seed bukan integer"; return false; }
        if (r.status != "VALID") { err = "baris " + std::to_string(lineNo) + ": status bukan VALID"; return false; }
        if (r.origin != "SYNTHETIC") { err = "baris " + std::to_string(lineNo) + ": origin bukan SYNTHETIC"; return false; }
        if (r.seed != 42) { err = "baris " + std::to_string(lineNo) + ": seed bukan 42"; return false; }
        if (r.volume < 0.0 || r.quality < 0.0 || r.quality > 100.0 || r.continuity < 0.0 ||
            r.continuity > 24.0 || r.need < 0.0 || r.distance < 0.0) {
            err = "baris " + std::to_string(lineNo) + ": nilai di luar rentang";
            return false;
        }
        r.deficit = r.need - r.volume;
        if (r.deficit < 0.0) r.deficit = 0.0;
        out[count++] = r;
    }
    if (in.bad()) { err = "gagal membaca file"; return false; }
    if (!headerSeen) { err = "file kosong"; return false; }
    if (count != N) { err = "jumlah baris data bukan 30"; return false; }
    return true;
}

static IndepMinMax collectIndepMinMax(const VRecord recs[], int n) {
    IndepMinMax mm;
    for (int i = 0; i < n; i++) {
        const VRecord& r = recs[i];
        if (i == 0) {
            mm.volMin = mm.volMax = r.volume;
            mm.qMin = mm.qMax = r.quality;
            mm.cMin = mm.cMax = r.continuity;
            mm.nMin = mm.nMax = r.need;
            mm.dMin = mm.dMax = r.deficit;
            mm.distMin = mm.distMax = r.distance;
            continue;
        }
        if (r.volume < mm.volMin) mm.volMin = r.volume;
        if (r.volume > mm.volMax) mm.volMax = r.volume;
        if (r.quality < mm.qMin) mm.qMin = r.quality;
        if (r.quality > mm.qMax) mm.qMax = r.quality;
        if (r.continuity < mm.cMin) mm.cMin = r.continuity;
        if (r.continuity > mm.cMax) mm.cMax = r.continuity;
        if (r.need < mm.nMin) mm.nMin = r.need;
        if (r.need > mm.nMax) mm.nMax = r.need;
        if (r.deficit < mm.dMin) mm.dMin = r.deficit;
        if (r.deficit > mm.dMax) mm.dMax = r.deficit;
        if (r.distance < mm.distMin) mm.distMin = r.distance;
        if (r.distance > mm.distMax) mm.distMax = r.distance;
    }
    return mm;
}

static double normalizeIndep(double x, double mn, double mx, bool higherIsBetter) {
    if (mx == mn) return 50.0;
    if (higherIsBetter) return 100.0 * (x - mn) / (mx - mn);
    return 100.0 * (mx - x) / (mx - mn);
}

static void computeIndependentScores(const VRecord recs[], int n, ScoreRow out[]) {
    IndepMinMax mm = collectIndepMinMax(recs, n);
    for (int i = 0; i < n; i++) {
        const VRecord& r = recs[i];
        ScoreRow& s = out[i];
        s.id = r.id;
        s.deficit = r.deficit;
        s.volumeScore = normalizeIndep(r.volume, mm.volMin, mm.volMax, true);
        s.qualityScore = normalizeIndep(r.quality, mm.qMin, mm.qMax, true);
        s.continuityScore = normalizeIndep(r.continuity, mm.cMin, mm.cMax, true);
        s.needScore = normalizeIndep(r.need, mm.nMin, mm.nMax, true);
        s.deficitScore = normalizeIndep(r.deficit, mm.dMin, mm.dMax, true);
        s.distanceScore = normalizeIndep(r.distance, mm.distMin, mm.distMax, false);
        s.m1 = 0.40 * s.volumeScore + 0.35 * s.qualityScore + 0.25 * s.continuityScore;
        s.m2 = 0.45 * s.needScore + 0.30 * s.deficitScore + 0.25 * s.distanceScore;
        s.s = 0.50 * s.m1 + 0.50 * s.m2;
    }
}

static bool loadAppScores(ScoreRow out[], int& count, std::string& err) {
    LoadResult lr = loadCsvToList(DATA_PATH);
    if (!lr.error.empty()) { err = lr.error; clearList(lr.head); return false; }
    calculateScores(lr.head);
    count = 0;
    Node* cur = lr.head;
    while (cur != nullptr && count < N) {
        if (cur->data.status != Status::VALID) { err = "app memuat record non-VALID"; clearList(lr.head); return false; }
        ScoreRow& s = out[count++];
        const Candidate& c = cur->data;
        s.id = c.id;
        s.volumeScore = c.scoreVolume;
        s.qualityScore = c.scoreKualitas;
        s.continuityScore = c.scoreKontinuitas;
        s.needScore = c.scoreKebutuhan;
        s.deficitScore = c.scoreDefisit;
        s.distanceScore = c.scoreJarak;
        s.deficit = c.defisit;
        s.m1 = c.m1;
        s.m2 = c.m2;
        s.s = c.s;
        cur = cur->next;
    }
    if (count != N) { err = "app tidak memuat 30 record"; clearList(lr.head); return false; }
    clearList(lr.head);
    return true;
}

static int findIndexById(const ScoreRow rows[], int n, const std::string& id) {
    for (int i = 0; i < n; i++) if (rows[i].id == id) return i;
    return -1;
}

static bool compareScores(const ScoreRow a[], const ScoreRow b[], int n, double& maxDiff, std::string& err) {
    maxDiff = 0.0;
    for (int i = 0; i < n; i++) {
        int j = findIndexById(b, n, a[i].id);
        if (j < 0) { err = "ID " + a[i].id + " tidak ada di hasil aplikasi"; return false; }
        double diffs[] = {
            std::fabs(a[i].volumeScore - b[j].volumeScore),
            std::fabs(a[i].qualityScore - b[j].qualityScore),
            std::fabs(a[i].continuityScore - b[j].continuityScore),
            std::fabs(a[i].needScore - b[j].needScore),
            std::fabs(a[i].deficitScore - b[j].deficitScore),
            std::fabs(a[i].distanceScore - b[j].distanceScore),
            std::fabs(a[i].deficit - b[j].deficit),
            std::fabs(a[i].m1 - b[j].m1),
            std::fabs(a[i].m2 - b[j].m2),
            std::fabs(a[i].s - b[j].s)
        };
        for (int k = 0; k < 10; k++) if (diffs[k] > maxDiff) maxDiff = diffs[k];
    }
    if (maxDiff > 1e-9) { err = "selisih " + std::to_string(maxDiff) + " melebihi toleransi"; return false; }
    return true;
}

static void printVectorComparison(const ScoreRow ind[], const ScoreRow app[], int n, const std::string id) {
    int i = findIndexById(ind, n, id);
    int j = findIndexById(app, n, id);
    if (i < 0 || j < 0) return;
    std::cout << std::fixed << std::setprecision(2)
              << "VECTOR " << id
              << " indep(M1=" << ind[i].m1 << ",M2=" << ind[i].m2 << ",S=" << ind[i].s << ")"
              << " app(M1=" << app[j].m1 << ",M2=" << app[j].m2 << ",S=" << app[j].s << ")"
              << " diff=" << std::fabs(ind[i].s - app[j].s) << "\n";
    if (id == "K04-01") {
        std::cout << std::fixed << std::setprecision(6)
                  << "VECTOR_DETAIL " << id
                  << " volumeScore=" << ind[i].volumeScore
                  << " qualityScore=" << ind[i].qualityScore
                  << " continuityScore=" << ind[i].continuityScore
                  << " needScore=" << ind[i].needScore
                  << " deficitScore=" << ind[i].deficitScore
                  << " distanceScore=" << ind[i].distanceScore
                  << " deficit=" << ind[i].deficit << "\n";
    }
}

static void sortDoubles(double values[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) if (values[j] < values[best]) best = j;
        if (best != i) {
            double t = values[i];
            values[i] = values[best];
            values[best] = t;
        }
    }
}

static double quantileSorted(const double values[], int n, double q) {
    if (n <= 1) return values[0];
    double pos = (n - 1) * q;
    int lo = static_cast<int>(std::floor(pos));
    int hi = static_cast<int>(std::ceil(pos));
    if (lo == hi) return values[lo];
    return values[lo] + (values[hi] - values[lo]) * (pos - lo);
}

static Summary summarize(double values[], int n) {
    Summary out;
    double sum = 0.0;
    double sorted[N];
    for (int i = 0; i < n; i++) { sum += values[i]; sorted[i] = values[i]; }
    sortDoubles(sorted, n);
    out.mn = sorted[0];
    out.mx = sorted[n - 1];
    out.mean = sum / n;
    out.median = quantileSorted(sorted, n, 0.50);
    out.q1 = quantileSorted(sorted, n, 0.25);
    out.q3 = quantileSorted(sorted, n, 0.75);
    double iqr = out.q3 - out.q1;
    double low = out.q1 - 1.5 * iqr;
    double high = out.q3 + 1.5 * iqr;
    out.outliers = 0;
    for (int i = 0; i < n; i++) if (values[i] < low || values[i] > high) out.outliers++;
    return out;
}

static void printSummary(const char* label, const Summary& s) {
    std::cout << std::fixed << std::setprecision(2)
              << "STAT " << label
              << " min=" << s.mn
              << " max=" << s.mx
              << " mean=" << s.mean
              << " median=" << s.median
              << " q1=" << s.q1
              << " q3=" << s.q3
              << " outliers=" << s.outliers << "\n";
}

static double fieldValue(const VRecord& r, int field) {
    if (field == 0) return r.volume;
    if (field == 1) return r.quality;
    if (field == 2) return r.continuity;
    if (field == 3) return r.need;
    if (field == 4) return r.distance;
    return r.deficit;
}

static double correlation(const double x[], const double y[], int n) {
    double mx = 0.0, my = 0.0;
    for (int i = 0; i < n; i++) { mx += x[i]; my += y[i]; }
    mx /= n;
    my /= n;
    double sxy = 0.0, sxx = 0.0, syy = 0.0;
    for (int i = 0; i < n; i++) {
        double dx = x[i] - mx;
        double dy = y[i] - my;
        sxy += dx * dy;
        sxx += dx * dx;
        syy += dy * dy;
    }
    double den = std::sqrt(sxx * syy);
    if (den == 0.0) return 0.0;
    return sxy / den;
}

static bool betterRank(const RankRow& a, const RankRow& b) {
    if (a.s != b.s) return a.s > b.s;
    if (a.m1 != b.m1) return a.m1 > b.m1;
    return a.id < b.id;
}

static void sortRanks(RankRow rows[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) if (betterRank(rows[j], rows[best])) best = j;
        if (best != i) {
            RankRow t = rows[i];
            rows[i] = rows[best];
            rows[best] = t;
        }
    }
}

static void makeRanks(const ScoreRow scores[], int n, double wVol, double wQual, double wCont,
                      double wNeed, double wDef, double wDist, double wM1, double wM2, RankRow out[]) {
    for (int i = 0; i < n; i++) {
        double m1 = wVol * scores[i].volumeScore + wQual * scores[i].qualityScore + wCont * scores[i].continuityScore;
        double m2 = wNeed * scores[i].needScore + wDef * scores[i].deficitScore + wDist * scores[i].distanceScore;
        out[i].id = scores[i].id;
        out[i].m1 = m1;
        out[i].m2 = m2;
        out[i].s = wM1 * m1 + wM2 * m2;
        out[i].idx = i;
    }
    sortRanks(out, n);
}

static std::string topIds(const RankRow ranked[], int k) {
    std::string out;
    for (int i = 0; i < k; i++) {
        if (i > 0) out += ",";
        out += ranked[i].id;
    }
    return out;
}

static void analyzeScenario(const char* name, const int baseRank[],
                            const ScoreRow scores[], int n, double wVol, double wQual, double wCont,
                            double wNeed, double wDef, double wDist, double wM1, double wM2) {
    RankRow ranked[N];
    int newRank[N];
    makeRanks(scores, n, wVol, wQual, wCont, wNeed, wDef, wDist, wM1, wM2, ranked);
    for (int pos = 0; pos < n; pos++) newRank[ranked[pos].idx] = pos + 1;
    int changed = 0;
    int maxShift = 0;
    std::string biggestId = scores[0].id;
    double sumD2 = 0.0;
    for (int i = 0; i < n; i++) {
        int d = baseRank[i] - newRank[i];
        if (d != 0) changed++;
        int absd = d < 0 ? -d : d;
        if (absd > maxShift) {
            maxShift = absd;
            biggestId = scores[i].id;
        }
        sumD2 += static_cast<double>(d) * d;
    }
    double rho = 1.0 - (6.0 * sumD2) / (n * (n * n - 1));
    std::cout << std::fixed << std::setprecision(4)
              << "SENS " << name
              << " top1=" << ranked[0].id
              << " top3=" << topIds(ranked, 3)
              << " changed=" << changed
              << " maxShift=" << maxShift
              << " biggestMover=" << biggestId
              << " rho=" << rho << "\n";
}

static bool compareMinMax(const IndepMinMax& a, const MinMax& b, double& maxDiff) {
    double pairs[12][2] = {
        {a.volMin, b.volMin}, {a.volMax, b.volMax},
        {a.qMin, b.kualMin}, {a.qMax, b.kualMax},
        {a.cMin, b.kontMin}, {a.cMax, b.kontMax},
        {a.nMin, b.kebMin}, {a.nMax, b.kebMax},
        {a.dMin, b.defMin}, {a.dMax, b.defMax},
        {a.distMin, b.jarMin}, {a.distMax, b.jarMax}
    };
    maxDiff = 0.0;
    for (int i = 0; i < 12; i++) {
        double d = std::fabs(pairs[i][0] - pairs[i][1]);
        if (d > maxDiff) maxDiff = d;
    }
    return maxDiff <= 1e-9;
}

int main() {
    std::cout << "== Validasi & Sensitivitas K04 ==\n";
    VRecord recs[N];
    int count = 0;
    std::string err;
    if (!loadIndependent(DATA_PATH, recs, count, err)) {
        std::cout << "FAIL validator independen: " << err << "\n";
        return 1;
    }
    std::cout << "VALIDATOR PASS: 30 record, header sesuai, ID/nama unik K04-01..K04-30, "
                 "tipe/rentang/status/origin/seed valid, defisit turunan konsisten\n";

    ScoreRow indep[N];
    ScoreRow app[N];
    computeIndependentScores(recs, count, indep);
    int appCount = 0;
    if (!loadAppScores(app, appCount, err)) {
        std::cout << "FAIL load aplikasi: " << err << "\n";
        return 1;
    }
    double scoreDiff = 0.0;
    if (!compareScores(indep, app, count, scoreDiff, err)) {
        std::cout << "FAIL perbandingan skor: " << err << "\n";
        return 1;
    }
    std::cout << std::scientific << std::setprecision(2)
              << "CROSSCHECK PASS: " << count << " record, max selisih skor/turunan=" << scoreDiff << "\n";
    std::cout << std::fixed << std::setprecision(2);
    printVectorComparison(indep, app, count, "K04-01");
    printVectorComparison(indep, app, count, "K04-02");
    printVectorComparison(indep, app, count, "K04-03");
    printVectorComparison(indep, app, count, "K04-04");
    printVectorComparison(indep, app, count, "K04-07");
    printVectorComparison(indep, app, count, "K04-08");

    LoadResult lr = loadCsvToList(DATA_PATH);
    if (!lr.error.empty()) { std::cout << "FAIL load minmax: " << lr.error << "\n"; clearList(lr.head); return 1; }
    MinMax appMm;
    collectMinMax(lr.head, appMm);
    clearList(lr.head);
    double mmDiff = 0.0;
    IndepMinMax indepMm = collectIndepMinMax(recs, count);
    if (!compareMinMax(indepMm, appMm, mmDiff)) {
        std::cout << "FAIL minmax: selisih=" << mmDiff << "\n";
        return 1;
    }
    bool anyEqual = indepMm.volMin == indepMm.volMax || indepMm.qMin == indepMm.qMax ||
                    indepMm.cMin == indepMm.cMax || indepMm.nMin == indepMm.nMax ||
                    indepMm.dMin == indepMm.dMax || indepMm.distMin == indepMm.distMax;
    std::cout << "MINMAX PASS: selisih=" << mmDiff << ", max==min=" << (anyEqual ? "YA" : "TIDAK") << "\n";

    const char* labels[] = {"volume", "kualitas", "kontinuitas", "kebutuhan", "jarak", "defisit"};
    for (int f = 0; f < 6; f++) {
        double vals[N];
        for (int i = 0; i < count; i++) vals[i] = fieldValue(recs[i], f);
        printSummary(labels[f], summarize(vals, count));
    }
    double scoreVals[N];
    for (int f = 0; f < 3; f++) {
        for (int i = 0; i < count; i++) {
            if (f == 0) scoreVals[i] = indep[i].m1;
            else if (f == 1) scoreVals[i] = indep[i].m2;
            else scoreVals[i] = indep[i].s;
        }
        const char* sl[] = {"M1", "M2", "S"};
        printSummary(sl[f], summarize(scoreVals, count));
    }

    int statusValid = 0, originSynthetic = 0;
    for (int i = 0; i < count; i++) {
        if (recs[i].status == "VALID") statusValid++;
        if (recs[i].origin == "SYNTHETIC") originSynthetic++;
    }
    std::cout << "FREQ status VALID=" << statusValid << ", DATA_INCOMPLETE=0, INVALID=0; "
                 "origin SYNTHETIC=" << originSynthetic << ", lain=0\n";

    double ratio[N], quality[N], continuity[N], need[N], distance[N], volume[N];
    for (int i = 0; i < count; i++) {
        ratio[i] = recs[i].volume / recs[i].need;
        quality[i] = recs[i].quality;
        continuity[i] = recs[i].continuity;
        need[i] = recs[i].need;
        distance[i] = recs[i].distance;
        volume[i] = recs[i].volume;
    }
    std::cout << std::fixed << std::setprecision(4)
              << "RELASI sintetik r(volume,kebutuhan)=" << correlation(volume, need, count)
              << " r(kualitas,rasio)=" << correlation(quality, ratio, count)
              << " r(kontinuitas,rasio)=" << correlation(continuity, ratio, count)
              << " r(jarak,kebutuhan)=" << correlation(distance, need, count) << "\n";

    RankRow baseRanked[N];
    int baseRank[N];
    makeRanks(indep, count, 0.40, 0.35, 0.25, 0.45, 0.30, 0.25, 0.50, 0.50, baseRanked);
    for (int pos = 0; pos < count; pos++) baseRank[baseRanked[pos].idx] = pos + 1;
    std::cout << std::fixed << std::setprecision(2)
              << "BASE top1=" << baseRanked[0].id
              << " top3=" << topIds(baseRanked, 3)
              << " S=" << baseRanked[0].s << "\n";

    Scenario scenarios[] = {
        {"S_70_30", 0.40, 0.35, 0.25, 0.45, 0.30, 0.25, 0.70, 0.30},
        {"S_30_70", 0.40, 0.35, 0.25, 0.45, 0.30, 0.25, 0.30, 0.70},
        {"M1_VOL_60", 0.60, 0.20, 0.20, 0.45, 0.30, 0.25, 0.50, 0.50},
        {"M2_DEF_50", 0.40, 0.35, 0.25, 0.25, 0.50, 0.25, 0.50, 0.50},
        {"M2_DIST_50", 0.40, 0.35, 0.25, 0.35, 0.15, 0.50, 0.50, 0.50}
    };
    for (unsigned int i = 0; i < sizeof(scenarios) / sizeof(scenarios[0]); i++) {
        Scenario sc = scenarios[i];
        analyzeScenario(sc.name, baseRank, indep, count,
                        sc.wVol, sc.wQual, sc.wCont, sc.wNeed, sc.wDef, sc.wDist, sc.wM1, sc.wM2);
    }

    std::cout << "ALL VALIDATION AND SENSITIVITY CHECKS PASSED\n";
    return 0;
}
