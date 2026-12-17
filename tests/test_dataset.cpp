#include "../src/algorithms.h"
#include "../src/utils.h"
#include <iostream>
#include <cassert>
#include <cmath>
#include <fstream>
#include <sstream>
#include <string>

static bool approx(double a, double b, double eps = 0.000001) {
    return std::fabs(a - b) <= eps;
}

static std::string makeId(int n) {
    std::string s = std::to_string(n);
    if (s.size() == 1) s = "0" + s;
    return "K04-" + s;
}

static void testDatasetShapeAndRawMetadata() {
    std::ifstream in("data/dataset_synthetic.csv");
    assert(in.good());
    std::string line;
    int rows = 0;
    bool headerSeen = false;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        if (!headerSeen) {
            assert(line.find("id,") == 0);
            headerSeen = true;
            continue;
        }
        rows++;
        std::stringstream ss(line);
        std::string col;
        std::string cols[10];
        int n = 0;
        while (std::getline(ss, col, ',') && n < 10) {
            cols[n++] = col;
        }
        assert(n == 10);
        assert(cols[7] == "VALID");
        assert(cols[8] == "SYNTHETIC");
        assert(cols[9] == "42");
    }
    assert(headerSeen);
    assert(rows == 30);
    std::cout << "[PASS] dataset: 30 rows, header/VALID/SYNTHETIC/seed=42\n";
}

static void testRangesAndUniqueIds() {
    LoadResult r = loadCsvToList("data/dataset_synthetic.csv");
    assert(r.error.empty());
    assert(r.loaded == 30);
    for (int i = 1; i <= 30; i++) {
        const std::string id = makeId(i);
        Node* node = findById(r.head, id);
        assert(node != nullptr);
        const Candidate& c = node->data;
        assert(c.status == Status::VALID);
        assert(c.volumeTersedia >= 0.0);
        assert(c.indeksKualitas >= 0.0 && c.indeksKualitas <= 100.0);
        assert(c.kontinuitas >= 0.0 && c.kontinuitas <= 24.0);
        assert(c.kebutuhan >= 0.0);
        assert(c.jarak >= 0.0);
    }
    clearList(r.head);
    std::cout << "[PASS] dataset: 30 ID unik K04-01..K04-30 dan semua dalam rentang\n";
}

static void testSyntheticEdgeRowsAndRelations() {
    LoadResult r = loadCsvToList("data/dataset_synthetic.csv");
    assert(r.error.empty());
    calculateScores(r.head);

    Node* n1 = findById(r.head, "K04-01");
    Node* n2 = findById(r.head, "K04-02");
    Node* n3 = findById(r.head, "K04-03");
    Node* n4 = findById(r.head, "K04-04");
    Node* n5 = findById(r.head, "K04-05");
    Node* n6 = findById(r.head, "K04-06");
    Node* n7 = findById(r.head, "K04-07");
    Node* n8 = findById(r.head, "K04-08");
    assert(n1 && n2 && n3 && n4 && n5 && n6 && n7 && n8);

    assert(approx(n1->data.kontinuitas, 24.0));
    assert(approx(n1->data.indeksKualitas, 98.0));
    assert(approx(n2->data.kontinuitas, 0.0));
    assert(approx(n2->data.volumeTersedia, 500.0));
    assert(approx(n3->data.defisit, 0.0));
    assert(approx(n4->data.defisit, 4200.0));
    assert(approx(n5->data.jarak, 0.10));
    assert(approx(n6->data.jarak, 14.50));
    assert(approx(n7->data.volumeTersedia, n8->data.volumeTersedia));
    assert(approx(n7->data.indeksKualitas, n8->data.indeksKualitas));
    assert(approx(n7->data.kontinuitas, n8->data.kontinuitas));
    assert(approx(n7->data.kebutuhan, n8->data.kebutuhan));
    assert(approx(n7->data.jarak, n8->data.jarak));
    assert(approx(n7->data.s, n8->data.s));

    int zeroDefisit = 0;
    int positiveDefisit = 0;
    for (Node* cur = r.head; cur != nullptr; cur = cur->next) {
        const Candidate& c = cur->data;
        assert(approx(c.defisit, hitungDefisit(c.kebutuhan, c.volumeTersedia)));
        if (approx(c.defisit, 0.0)) zeroDefisit++;
        else positiveDefisit++;
    }
    assert(zeroDefisit > 0);
    assert(positiveDefisit > 0);

    clearList(r.head);
    std::cout << "[PASS] dataset: edge rows, tie pair, defisit turunan, variasi sintetis\n";
}

int main() {
    std::cout << "== Test Dataset K04 ==\n";
    testDatasetShapeAndRawMetadata();
    testRangesAndUniqueIds();
    testSyntheticEdgeRowsAndRelations();
    std::cout << "ALL DATASET TESTS PASSED\n";
    return 0;
}
