#include "algorithms.h"
#include <iostream>
#include <iomanip>
#include <cmath>

double normalizeScore(double x, double minVal, double maxVal, bool higherIsBetter) {
    if (maxVal == minVal) {
        return 50.0;
    }
    if (higherIsBetter) {
        return 100.0 * (x - minVal) / (maxVal - minVal);
    }
    return 100.0 * (maxVal - x) / (maxVal - minVal);
}

static void updateMinMaxInit(double v, double& mn, double& mx, bool& inited) {
    if (!inited) {
        mn = v;
        mx = v;
        inited = true;
    } else {
        if (v < mn) mn = v;
        if (v > mx) mx = v;
    }
}

void collectMinMax(Node* head, MinMax& mm) {
    mm = MinMax();
    bool v1=false, v2=false, v3=false, v4=false, v5=false, v6=false;
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.status == Status::VALID) {
            const Candidate& c = cur->data;
            double def = c.kebutuhan - c.volumeTersedia;
            if (def < 0.0) def = 0.0;
            updateMinMaxInit(c.volumeTersedia, mm.volMin, mm.volMax, v1);
            updateMinMaxInit(c.indeksKualitas, mm.kualMin, mm.kualMax, v2);
            updateMinMaxInit(c.kontinuitas, mm.kontMin, mm.kontMax, v3);
            updateMinMaxInit(c.kebutuhan, mm.kebMin, mm.kebMax, v4);
            updateMinMaxInit(def, mm.defMin, mm.defMax, v5);
            updateMinMaxInit(c.jarak, mm.jarMin, mm.jarMax, v6);
        }
        cur = cur->next;
    }
    mm.initialized = (v1 && v2 && v3 && v4 && v5 && v6);
}

double scoreVolumeTersedia(double volume, double minVal, double maxVal) {
    return normalizeScore(volume, minVal, maxVal, true);
}

double scoreIndeksKualitas(double indeks, double minVal, double maxVal) {
    return normalizeScore(indeks, minVal, maxVal, true);
}

double scoreKontinuitas(double jam, double minVal, double maxVal) {
    return normalizeScore(jam, minVal, maxVal, true);
}

double calculateM1Score(double scoreVolume, double scoreKualitas, double scoreKontinuitas) {
    return 0.40 * scoreVolume + 0.35 * scoreKualitas + 0.25 * scoreKontinuitas;
}

static void calculateM1(Candidate& c, const MinMax& mm) {
    c.scoreVolume = scoreVolumeTersedia(c.volumeTersedia, mm.volMin, mm.volMax);
    c.scoreKualitas = scoreIndeksKualitas(c.indeksKualitas, mm.kualMin, mm.kualMax);
    c.scoreKontinuitas = scoreKontinuitas(c.kontinuitas, mm.kontMin, mm.kontMax);
    c.m1 = calculateM1Score(c.scoreVolume, c.scoreKualitas, c.scoreKontinuitas);
}

double hitungDefisit(double kebutuhan, double volumeTersedia) {
    double defisit = kebutuhan - volumeTersedia;
    if (defisit < 0.0) defisit = 0.0;
    return defisit;
}

double scoreKebutuhanAir(double kebutuhan, double minVal, double maxVal) {
    return normalizeScore(kebutuhan, minVal, maxVal, true); // URGENCY treated as BENEFIT
}

double scoreDefisitKebutuhan(double defisit, double minVal, double maxVal) {
    return normalizeScore(defisit, minVal, maxVal, true); // URGENCY treated as BENEFIT
}

double scoreJarakDistribusi(double jarak, double minVal, double maxVal) {
    return normalizeScore(jarak, minVal, maxVal, false); // COST
}

double calculateM2Score(double scoreKebutuhan, double scoreDefisit, double scoreJarak) {
    return 0.45 * scoreKebutuhan + 0.30 * scoreDefisit + 0.25 * scoreJarak;
}

static void calculateM2(Candidate& c, const MinMax& mm) {
    c.defisit = hitungDefisit(c.kebutuhan, c.volumeTersedia);
    c.scoreKebutuhan = scoreKebutuhanAir(c.kebutuhan, mm.kebMin, mm.kebMax);
    c.scoreDefisit = scoreDefisitKebutuhan(c.defisit, mm.defMin, mm.defMax);
    c.scoreJarak = scoreJarakDistribusi(c.jarak, mm.jarMin, mm.jarMax);
    c.m2 = calculateM2Score(c.scoreKebutuhan, c.scoreDefisit, c.scoreJarak);
}

static void calculateFinalScore(Candidate& c) {
    c.s = 0.50 * c.m1 + 0.50 * c.m2;
}

void calculateScores(Node* head) {
    MinMax mm;
    collectMinMax(head, mm);
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.status == Status::VALID) {
            if (!mm.initialized) {
                // should not happen if there is a VALID record, but safe guard
                cur->data.m1 = 0.0;
                cur->data.m2 = 0.0;
                cur->data.s = 0.0;
            } else {
                calculateM1(cur->data, mm);
                calculateM2(cur->data, mm);
                calculateFinalScore(cur->data);
            }
        } else {
            cur->data.scoreVolume = 0.0;
            cur->data.scoreKualitas = 0.0;
            cur->data.scoreKontinuitas = 0.0;
            cur->data.scoreKebutuhan = 0.0;
            cur->data.scoreDefisit = 0.0;
            cur->data.scoreJarak = 0.0;
            cur->data.m1 = 0.0;
            cur->data.m2 = 0.0;
            cur->data.s = 0.0;
            cur->data.defisit = 0.0;
        }
        cur = cur->next;
    }
}

int collectValidToArray(Node* head, Candidate out[], int maxN) {
    int n = 0;
    Node* cur = head;
    while (cur != nullptr && n < maxN) {
        if (cur->data.status == Status::VALID) {
            out[n] = cur->data; // copy whole record
            n++;
        }
        cur = cur->next;
    }
    return n;
}

bool isBetterRanking(const Candidate& a, const Candidate& b) {
    if (a.s != b.s) return a.s > b.s;
    if (a.m1 != b.m1) return a.m1 > b.m1;
    return a.id < b.id;
}

void selectionSortRanking(Candidate arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int bestIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (isBetterRanking(arr[j], arr[bestIdx])) {
                bestIdx = j;
            }
        }
        if (bestIdx != i) {
            Candidate temp = arr[i]; // swap whole record
            arr[i] = arr[bestIdx];
            arr[bestIdx] = temp;
        }
    }
}

Node* linearSearchById(Node* head, const std::string& id) {
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

Node* linearSearchByNama(Node* head, const std::string& nama) {
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.nama == nama) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

void buildRanking(Node* head, Candidate ranked[], int& nValid) {
    calculateScores(head);
    nValid = collectValidToArray(head, ranked, 1000);
    selectionSortRanking(ranked, nValid);
}

void showRanking(Node* head) {
    Candidate ranked[1000];
    int nValid = 0;
    buildRanking(head, ranked, nValid);
    if (nValid == 0) {
        std::cout << "Tidak ada record VALID untuk diranking.\n";
        return;
    }
    std::cout << std::left << std::setw(5) << "Rank"
              << std::setw(10) << "ID"
              << std::setw(12) << "Nama"
              << std::right << std::setw(10) << "M1"
              << std::setw(10) << "M2"
              << std::setw(10) << "S"
              << std::setw(10) << "Defisit" << "\n";
    std::cout << std::string(67, '-') << "\n";
    for (int i = 0; i < nValid; i++) {
        const Candidate& c = ranked[i];
        std::cout << std::left << std::setw(5) << (i + 1)
                  << std::setw(10) << c.id
                  << std::setw(12) << c.nama
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(10) << c.m1
                  << std::setw(10) << c.m2
                  << std::setw(10) << c.s
                  << std::setw(10) << c.defisit << "\n";
    }
}
