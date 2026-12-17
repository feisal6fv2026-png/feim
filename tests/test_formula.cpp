#include "../src/algorithms.h"
#include "../src/utils.h"
#include <iostream>
#include <cassert>
#include <cmath>
#include <iomanip>
#include <sstream>

static bool approx(double a, double b, double eps = 0.000001) {
    return std::fabs(a - b) <= eps;
}

static void testManualFinalVector() {
    double m1 = calculateM1Score(scoreVolumeTersedia(1500, 500, 2500),
                                 scoreIndeksKualitas(80, 40, 90),
                                 scoreKontinuitas(18, 0, 24));
    double m2 = calculateM2Score(scoreKebutuhanAir(3000, 1000, 5000),
                                 scoreDefisitKebutuhan(hitungDefisit(3000, 1000), 0, 2000),
                                 scoreJarakDistribusi(6, 1, 11));
    double s = 0.50 * m1 + 0.50 * m2;
    assert(approx(m1, 66.75));
    assert(approx(m2, 65.00));
    assert(approx(s, 65.875));

    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << s;
    assert(out.str() == "65.88");
    std::cout << "[PASS] formula akhir manual: M1=66.75, M2=65.00, S=65.875 -> 65.88\n";
}

static void testTieComparator() {
    Candidate a; a.id="B"; a.m1=70; a.m2=70; a.s=70;
    Candidate b; b.id="A"; b.m1=70; b.m2=70; b.s=70;
    assert(isBetterRanking(b, a));
    assert(!isBetterRanking(a, b));

    Candidate c; c.id="A"; c.m1=80; c.m2=60; c.s=70;
    assert(isBetterRanking(c, b));
    std::cout << "[PASS] tie-break S desc -> M1 desc -> ID asc\n";
}

static void testAllValidRangeOnRealDataset() {
    LoadResult r = loadCsvToList("data/dataset_synthetic.csv");
    assert(r.error.empty());
    calculateScores(r.head);
    for (Node* cur = r.head; cur != nullptr; cur = cur->next) {
        const Candidate& c = cur->data;
        assert(c.m1 >= 0.0 && c.m1 <= 100.0);
        assert(c.m2 >= 0.0 && c.m2 <= 100.0);
        assert(c.s >= 0.0 && c.s <= 100.0);
        assert(approx(c.s, 0.50*c.m1 + 0.50*c.m2));
    }
    clearList(r.head);
    std::cout << "[PASS] 30 record VALID: skor 0-100 dan S=0.50M1+0.50M2\n";
}

int main() {
    std::cout << "== Test Formula & Ranking K04 ==\n";
    testManualFinalVector();
    testTieComparator();
    testAllValidRangeOnRealDataset();
    std::cout << "ALL FORMULA TESTS PASSED\n";
    return 0;
}
