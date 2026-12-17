#include "../src/algorithms.h"
#include "../src/utils.h"
#include <iostream>
#include <cassert>
#include <cmath>

static bool approx(double a, double b, double eps = 0.0001) {
    return std::fabs(a - b) <= eps;
}

static void testDefisitDerived() {
    assert(approx(hitungDefisit(3000, 1000), 2000.0));
    assert(approx(hitungDefisit(1000, 1000), 0.0));
    assert(approx(hitungDefisit(800, 1000), 0.0)); // clamp to 0
    std::cout << "[PASS] defisit = max(0, kebutuhan-volume)\n";
}

static void testUrgencyAsBenefit() {
    // URGENCY: higher value => higher score (benefit direction)
    assert(approx(scoreKebutuhanAir(1000, 1000, 5000), 0.0));
    assert(approx(scoreKebutuhanAir(5000, 1000, 5000), 100.0));
    assert(approx(scoreKebutuhanAir(3000, 1000, 5000), 50.0));
    assert(approx(scoreDefisitKebutuhan(0, 0, 2000), 0.0));
    assert(approx(scoreDefisitKebutuhan(2000, 0, 2000), 100.0));
    assert(approx(scoreDefisitKebutuhan(1000, 0, 2000), 50.0));
    std::cout << "[PASS] URGENCY normalized as benefit (higher=more urgent)\n";
}

static void testCostJarak() {
    // COST: shorter distance => higher score
    assert(approx(scoreJarakDistribusi(1, 1, 11), 100.0));
    assert(approx(scoreJarakDistribusi(11, 1, 11), 0.0));
    assert(approx(scoreJarakDistribusi(6, 1, 11), 50.0));
    std::cout << "[PASS] COST jarak (shorter=higher score)\n";
}

static void testMaxEqualsMin() {
    assert(approx(scoreKebutuhanAir(500, 500, 500), 50.0));
    assert(approx(scoreDefisitKebutuhan(0, 0, 0), 50.0));
    assert(approx(scoreJarakDistribusi(2, 2, 2), 50.0));
    std::cout << "[PASS] max==min => 50 for M2 indicators\n";
}

static void testM2ManualExample() {
    // Manual example:
    // min/max from VALID set: kebutuhan 1000-5000, defisit 0-2000, jarak 1-11
    // Record B: kebutuhan=3000, volume=1000 => defisit=2000, jarak=6
    // scoreKebutuhan = (3000-1000)/(5000-1000)*100 = 50
    // scoreDefisit   = (2000-0)/(2000-0)*100 = 100
    // scoreJarak     = (11-6)/(11-1)*100 = 50
    // M2 = 0.45*50 + 0.30*100 + 0.25*50 = 22.5 + 30 + 12.5 = 65.0
    double keb = 3000, vol = 1000, jarak = 6;
    double def = hitungDefisit(keb, vol);
    double sk = scoreKebutuhanAir(keb, 1000, 5000);
    double sd = scoreDefisitKebutuhan(def, 0, 2000);
    double sj = scoreJarakDistribusi(jarak, 1, 11);
    double m2 = calculateM2Score(sk, sd, sj);
    assert(approx(def, 2000.0));
    assert(approx(sk, 50.0));
    assert(approx(sd, 100.0));
    assert(approx(sj, 50.0));
    assert(approx(m2, 65.0));
    std::cout << "[PASS] manual M2 calculation example\n";
}

static void testBoundaries() {
    // zero defisit boundary
    assert(approx(scoreDefisitKebutuhan(0, 0, 500), 0.0));
    // zero distance means closest (best for COST) when min is 0
    assert(approx(scoreJarakDistribusi(0, 0, 10), 100.0));
    assert(approx(scoreJarakDistribusi(10, 0, 10), 0.0));
    std::cout << "[PASS] boundary values\n";
}

static void testExtremeValidValues() {
    // extreme but valid values should compute without overflow/NaN
    double def = hitungDefisit(1000000.0, 0.0);
    double sk = scoreKebutuhanAir(1000000.0, 0.0, 1000000.0);
    double sd = scoreDefisitKebutuhan(def, 0.0, 1000000.0);
    double sj = scoreJarakDistribusi(0.0, 0.0, 999.0);
    double m2 = calculateM2Score(sk, sd, sj);
    assert(approx(def, 1000000.0));
    assert(approx(sk, 100.0));
    assert(approx(sd, 100.0));
    assert(approx(sj, 100.0));
    assert(approx(m2, 100.0));
    std::cout << "[PASS] extreme valid values\n";
}

static void testNonNumericOrUnknownCategory() {
    // M2 indicators numeric; unknown/non-numeric handled by parse/validation (not default score)
    Candidate c; c.id="X"; c.nama=""; c.volumeTersedia=100; c.indeksKualitas=50; c.kontinuitas=10; c.kebutuhan=100; c.jarak=1;
    c = validateCandidate(c);
    assert(c.status == Status::DATA_INCOMPLETE);
    std::cout << "[PASS] empty required field => DATA_INCOMPLETE (no default score)\n";
}

static void testM2WeightTotal() {
    assert(approx(calculateM2Score(100, 100, 100), 100.0));
    assert(approx(calculateM2Score(0, 0, 0), 0.0));
    // 45+30+25
    assert(approx(calculateM2Score(10, 20, 30), 0.45*10 + 0.30*20 + 0.25*30));
    std::cout << "[PASS] M2 weight total = 100% (45/30/25)\n";
}

static void testInvalidAndIncompleteNotScored() {
    Node* head = nullptr;
    Candidate a; a.id="A"; a.nama="A"; a.volumeTersedia=1000; a.indeksKualitas=80; a.kontinuitas=12; a.kebutuhan=2000; a.jarak=5; a.status=Status::VALID;
    Candidate b; b.id="B"; b.nama="B"; b.volumeTersedia=500; a.indeksKualitas=70; b.kontinuitas=10; b.kebutuhan=1500; b.jarak=3;
    b.status = Status::DATA_INCOMPLETE; b.alasanStatus="field wajib kosong";
    Candidate c; c.id="C"; c.nama="C"; c.volumeTersedia=100; c.indeksKualitas=50; c.kontinuitas=10; c.kebutuhan=100; c.jarak=-1;
    c = validateCandidate(c); // INVALID (jarak < 0)
    assert(c.status == Status::INVALID);

    head = insertBack(head, a);
    head = insertBack(head, b);
    head = insertBack(head, c);
    calculateScores(head);

    Node* na = findById(head, "A");
    Node* nb = findById(head, "B");
    Node* nc = findById(head, "C");
    assert(na && nb && nc);
    // A is only VALID => max==min => 50
    assert(approx(na->data.scoreKebutuhan, 50.0));
    assert(approx(na->data.scoreDefisit, 50.0));
    assert(approx(na->data.scoreJarak, 50.0));
    assert(approx(na->data.m2, 50.0));
    // b/c not scored
    assert(approx(nb->data.m2, 0.0));
    assert(approx(nc->data.m2, 0.0));
    // defisit computed for A
    assert(approx(na->data.defisit, 1000.0));
    clearList(head);
    std::cout << "[PASS] INVALID/DATA_INCOMPLETE excluded from M2 scoring\n";
}

static void testDivisionByZeroSafe() {
    // all same values across valid records => max==min => 50, no crash
    Node* head = nullptr;
    Candidate a; a.id="A"; a.nama="A"; a.volumeTersedia=1000; a.indeksKualitas=80; a.kontinuitas=12; a.kebutuhan=1000; a.jarak=5; a.status=Status::VALID;
    Candidate b2; b2.id="B"; b2.nama="B"; b2.volumeTersedia=1000; b2.indeksKualitas=80; b2.kontinuitas=12; b2.kebutuhan=1000; b2.jarak=5; b2.status=Status::VALID;
    head = insertBack(head, a);
    head = insertBack(head, b2);
    calculateScores(head);
    Node* na = findById(head, "A");
    assert(na);
    assert(approx(na->data.scoreKebutuhan, 50.0));
    assert(approx(na->data.scoreDefisit, 50.0)); // defisit both 0
    assert(approx(na->data.scoreJarak, 50.0));
    assert(approx(na->data.m2, 50.0));
    clearList(head);
    std::cout << "[PASS] division-by-zero safe (max==min) no crash\n";
}

static void testInternalPrecision() {
    double sd = scoreDefisitKebutuhan(1.0, 0.0, 3.0);
    double m2 = calculateM2Score(100.0/3.0, sd, 100.0/3.0);
    assert(approx(sd, 100.0/3.0, 0.000001));
    // verify not rounded to integer
    assert(std::fabs(m2 - 33.33) < 0.01);
    assert(std::fabs(m2 - 33.0) > 0.1);
    std::cout << "[PASS] internal precision preserved\n";
}

int main() {
    std::cout << "== Test M2 K04 ==\n";
    testDefisitDerived();
    testUrgencyAsBenefit();
    testCostJarak();
    testMaxEqualsMin();
    testM2ManualExample();
    testBoundaries();
    testExtremeValidValues();
    testNonNumericOrUnknownCategory();
    testM2WeightTotal();
    testInvalidAndIncompleteNotScored();
    testDivisionByZeroSafe();
    testInternalPrecision();
    std::cout << "ALL M2 TESTS PASSED\n";
    return 0;
}
