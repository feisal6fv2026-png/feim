#include "../src/algorithms.h"
#include "../src/io.h"
#include "../src/stack.h"
#include "../src/utils.h"
#include <iostream>
#include <cassert>
#include <cmath>
#include <string>
#include <cstdio>

static bool approx(double a, double b, double eps = 0.00001) {
    return std::fabs(a - b) <= eps;
}

static void testLoad30AndScores() {
    LoadResult r = loadCsvToList("data/dataset_synthetic.csv");
    assert(r.error.empty());
    assert(r.loaded == 30);
    calculateScores(r.head);

    Node* cur = r.head;
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        assert(c.status == Status::VALID);
        assert(approx(c.s, 0.50*c.m1 + 0.50*c.m2, 0.00001));
        assert(c.m1 >= 0.0 && c.m1 <= 100.0);
        assert(c.m2 >= 0.0 && c.m2 <= 100.0);
        cur = cur->next;
    }

    Candidate ranked[100];
    int n = collectValidToArray(r.head, ranked, 100);
    assert(n == 30);
    selectionSortRanking(ranked, n);
    for (int i = 0; i < n - 1; i++) {
        bool ok = (ranked[i].s > ranked[i+1].s) ||
                  (ranked[i].s == ranked[i+1].s && ranked[i].m1 > ranked[i+1].m1) ||
                  (ranked[i].s == ranked[i+1].s && ranked[i].m1 == ranked[i+1].m1 && ranked[i].id < ranked[i+1].id);
        assert(ok);
    }
    clearList(r.head);
    std::cout << "[PASS] E2E: 30 record loaded, S=0.50M1+0.50M2, ranking desc\n";
}

static void testRankingExcludesNonValid() {
    Node* head = nullptr;
    Candidate a; a.id="A"; a.nama="A"; a.volumeTersedia=100; a.indeksKualitas=50; a.kontinuitas=10; a.kebutuhan=200; a.jarak=1; a.status=Status::VALID;
    Candidate b; b.id="B"; b.nama="B"; b.volumeTersedia=100; b.indeksKualitas=50; b.kontinuitas=10; b.kebutuhan=200; b.jarak=1; b.status=Status::DATA_INCOMPLETE;
    Candidate c; c.id="C"; c.nama="C"; c.volumeTersedia=-1; c.indeksKualitas=50; c.kontinuitas=10; c.kebutuhan=200; c.jarak=1; c = validateCandidate(c);
    assert(c.status == Status::INVALID);
    head = insertBack(head, a);
    head = insertBack(head, b);
    head = insertBack(head, c);
    calculateScores(head);
    Candidate ranked[10]; int n = collectValidToArray(head, ranked, 10);
    assert(n == 1);
    assert(ranked[0].id == "A");
    assert(approx(ranked[0].m1, 50.0));
    assert(approx(ranked[0].m2, 50.0));
    assert(approx(ranked[0].s, 50.0));
    clearList(head);
    std::cout << "[PASS] E2E: only VALID enters scoring/ranking\n";
}

static void testSearchAndCrudWithStack() {
    Node* head = nullptr;
    ActionStack stack; initStack(stack);

    Candidate c; c.id="X1"; c.nama="T1"; c.volumeTersedia=100; c.indeksKualitas=50; c.kontinuitas=10; c.kebutuhan=200; c.jarak=2; c.status=Status::VALID;
    head = insertBack(head, c);
    Action a; a.type=ActionType::ADD; a.after=c; a.description="ADD X1";
    assert(push(stack, a));
    assert(!isEmpty(stack));
    assert(linearSearchById(head, "X1") != nullptr);
    assert(linearSearchByNama(head, "T1") != nullptr);
    assert(linearSearchById(head, "NO") == nullptr);

    c.volumeTersedia = 500;
    c = validateCandidate(c);
    assert(updateById(head, "X1", c));
    Action u; u.type=ActionType::UPDATE; u.before=a.after; u.after=c; u.description="UPDATE X1";
    assert(push(stack, u));

    bool deleted=false;
    head = deleteById(head, "X1", deleted);
    assert(deleted);
    assert(linearSearchById(head, "X1") == nullptr);

    Action popped;
    assert(pop(stack, popped));
    assert(popped.type == ActionType::UPDATE);
    // undo delete via stack
    assert(pop(stack, popped));
    assert(popped.type == ActionType::ADD);
    head = insertBack(head, popped.after);
    assert(linearSearchById(head, "X1") != nullptr);

    clearList(head);
    std::cout << "[PASS] E2E: CRUD + linear search + LIFO stack undo\n";
}

static void testSaveCsvRoundTrip() {
    const std::string path = "/tmp/k04_saved_test.csv";
    Node* head = nullptr;
    Candidate c; c.id="S1"; c.nama="Satu"; c.volumeTersedia=100; c.indeksKualitas=50; c.kontinuitas=10; c.kebutuhan=200; c.jarak=2; c.status=Status::VALID;
    head = insertBack(head, c);
    std::string err;
    assert(saveCsv(path, head, err));
    clearList(head);

    LoadResult r = loadCsvToList(path);
    assert(r.error.empty());
    assert(r.loaded == 1);
    assert(r.head->data.id == "S1");
    assert(approx(r.head->data.volumeTersedia, 100.0));
    clearList(r.head);
    std::remove(path.c_str());
    std::cout << "[PASS] E2E: save CSV + load CSV round-trip\n";
}

static void testInputParsers() {
    int v = -1;
    assert(parseMenuInt("  12  ", v) && v == 12);
    assert(!parseMenuInt("", v));
    assert(!parseMenuInt("abc", v));
    assert(!parseMenuInt("12x", v));
    double d = -1;
    assert(parseMenuDouble(" 3.5 ", d) && approx(d, 3.5));
    assert(!parseMenuDouble("nan", d));
    assert(!parseMenuDouble("3x", d));
    std::cout << "[PASS] safe input parsing (non-angka/kosong/ekstra)\n";
}

int main() {
    std::cout << "== Test Integration K04 ==\n";
    testLoad30AndScores();
    testRankingExcludesNonValid();
    testSearchAndCrudWithStack();
    testSaveCsvRoundTrip();
    testInputParsers();
    std::cout << "ALL INTEGRATION TESTS PASSED\n";
    return 0;
}
