#include "../src/algorithms.h"
#include "../src/utils.h"
#include <iostream>
#include <cassert>
#include <cmath>
#include <string>

static bool approx(double a, double b, double eps = 0.0001) {
    return std::fabs(a - b) <= eps;
}

static void testNormalizeBenefit() {
    // BENEFIT: 100*(x-min)/(max-min)
    assert(approx(normalizeScore(500, 500, 2500, true), 0.0));
    assert(approx(normalizeScore(2500, 500, 2500, true), 100.0));
    assert(approx(normalizeScore(1500, 500, 2500, true), 50.0));
    std::cout << "[PASS] normalize benefit min/max/mid\n";
}

static void testMaxEqualsMin() {
    assert(approx(normalizeScore(10, 10, 10, true), 50.0));
    assert(approx(normalizeScore(10, 10, 10, false), 50.0));
    std::cout << "[PASS] max==min => 50\n";
}

static void testIndicatorFunctions() {
    double v = scoreVolumeTersedia(1500, 500, 2500);
    double k = scoreIndeksKualitas(80, 40, 90);
    double t = scoreKontinuitas(12, 0, 24);
    assert(approx(v, 50.0));
    assert(approx(k, 80.0));   // (80-40)/(90-40)*100 = 80
    assert(approx(t, 50.0));
    std::cout << "[PASS] per-indicator M1 conversion functions\n";
}

static void testM1ManualExample() {
    // Manual example (from docs): minmax volume 500-2500, kualitas 40-90, kontinuitas 0-24
    // Candidate: volume=1500, kualitas=80, kontinuitas=18
    // scoreVolume = (1500-500)/(2500-500)*100 = 50
    // scoreKualitas = (80-40)/(90-40)*100 = 80
    // scoreKontinuitas = (18-0)/(24-0)*100 = 75
    // M1 = 0.40*50 + 0.35*80 + 0.25*75 = 20 + 28 + 18.75 = 66.75
    double sv = scoreVolumeTersedia(1500, 500, 2500);
    double sk = scoreIndeksKualitas(80, 40, 90);
    double st = scoreKontinuitas(18, 0, 24);
    double m1 = calculateM1Score(sv, sk, st);
    assert(approx(sv, 50.0));
    assert(approx(sk, 80.0));
    assert(approx(st, 75.0));
    assert(approx(m1, 66.75));
    std::cout << "[PASS] manual M1 calculation example\n";
}

static void testBoundaries() {
    // Kontinuitas boundaries 0 and 24
    assert(approx(scoreKontinuitas(0, 0, 24), 0.0));
    assert(approx(scoreKontinuitas(24, 0, 24), 100.0));
    // Kualitas boundaries 0 and 100 when range 0-100
    assert(approx(scoreIndeksKualitas(0, 0, 100), 0.0));
    assert(approx(scoreIndeksKualitas(100, 0, 100), 100.0));
    // Volume zero boundary
    assert(approx(scoreVolumeTersedia(0, 0, 1000), 0.0));
    std::cout << "[PASS] boundary values\n";
}

static void testInvalidAndIncompleteNotScored() {
    Node* head = nullptr;
    Candidate a; a.id="A"; a.nama="A"; a.volumeTersedia=1000; a.indeksKualitas=80; a.kontinuitas=12; a.kebutuhan=900; a.jarak=1; a.status=Status::VALID;
    Candidate b; b.id="B"; b.nama="B"; b.volumeTersedia=2000; b.indeksKualitas=90; b.kontinuitas=20; b.kebutuhan=1000; b.jarak=2; a.status=Status::VALID;
    b.status = Status::DATA_INCOMPLETE; b.alasanStatus="field wajib kosong";
    Candidate c; c.id="C"; c.nama="C"; c.volumeTersedia=-1; c.indeksKualitas=50; c.kontinuitas=10; c.kebutuhan=1000; c.jarak=1;
    c = validateCandidate(c); // should become INVALID
    assert(c.status == Status::INVALID);

    head = insertBack(head, a);
    head = insertBack(head, b);
    head = insertBack(head, c);
    calculateScores(head);

    // only A is VALID -> min==max for A alone => score 50
    Node* na = findById(head, "A");
    Node* nb = findById(head, "B");
    Node* nc = findById(head, "C");
    assert(na && nb && nc);
    assert(approx(na->data.scoreVolume, 50.0));
    assert(approx(na->data.scoreKualitas, 50.0));
    assert(approx(na->data.scoreKontinuitas, 50.0));
    assert(approx(na->data.m1, 50.0));
    // incomplete/invalid must not get computed M1
    assert(approx(nb->data.m1, 0.0));
    assert(approx(nc->data.m1, 0.0));

    clearList(head);
    std::cout << "[PASS] INVALID/DATA_INCOMPLETE excluded from scoring\n";
}

static void testUnknownCategoryHandled() {
    // K04 M1 indicators are numeric (no category). Unknown/empty is treated as DATA_INCOMPLETE.
    Candidate c; c.id=""; c.nama="X"; c.volumeTersedia=100; c.indeksKualitas=50; c.kontinuitas=10; c.kebutuhan=100; c.jarak=1;
    c = validateCandidate(c);
    assert(c.status == Status::DATA_INCOMPLETE);
    std::cout << "[PASS] unknown/empty required field => DATA_INCOMPLETE (not default number)\n";
}

static void testInternalPrecision() {
    // 1/3 range gives repeating decimal; m1 should preserve precision
    double sv = scoreVolumeTersedia(1.0, 0.0, 3.0); // 33.333...
    double sk = scoreIndeksKualitas(1.0, 0.0, 3.0);
    double st = scoreKontinuitas(1.0, 0.0, 3.0);
    double m1 = calculateM1Score(sv, sk, st);
    assert(approx(sv, 100.0/3.0, 0.000001));
    assert(approx(m1, 100.0/3.0, 0.000001));
    // not rounded to integer
    assert(std::fabs(m1 - 33.0) > 0.1);
    std::cout << "[PASS] internal precision preserved (no premature rounding)\n";
}

static void testM1WeightTotal() {
    // total weight 40+35+25 = 100; when all indicators 100 => M1 100
    double m1 = calculateM1Score(100, 100, 100);
    assert(approx(m1, 100.0));
    double m1b = calculateM1Score(0, 0, 0);
    assert(approx(m1b, 0.0));
    std::cout << "[PASS] M1 weight total = 100%\n";
}

int main() {
    std::cout << "== Test M1 K04 ==\n";
    testNormalizeBenefit();
    testMaxEqualsMin();
    testIndicatorFunctions();
    testM1ManualExample();
    testBoundaries();
    testInvalidAndIncompleteNotScored();
    testUnknownCategoryHandled();
    testInternalPrecision();
    testM1WeightTotal();
    std::cout << "ALL M1 TESTS PASSED\n";
    return 0;
}
