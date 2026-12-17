#include "../src/linked_list.h"
#include "../src/utils.h"
#include <iostream>
#include <cassert>
#include <fstream>
#include <cstdio>

static Candidate makeC(const std::string& id, const std::string& nama, double vol, double qual, double kont, double keb, double jar) {
    Candidate c;
    c.id = id; c.nama = nama;
    c.volumeTersedia = vol; c.indeksKualitas = qual; c.kontinuitas = kont;
    c.kebutuhan = keb; c.jarak = jar;
    return validateCandidate(c);
}

static void testEmpty() {
    Node* head = nullptr;
    assert(countNodes(head) == 0);
    assert(findById(head, "X") == nullptr);
    bool deleted = false;
    head = deleteById(head, "X", deleted);
    assert(deleted == false);
    assert(head == nullptr);
    std::cout << "[PASS] empty list\n";
}

static void testSingle() {
    Node* head = nullptr;
    head = insertBack(head, makeC("A1","Satu",100,80,10,120,1.0));
    assert(countNodes(head) == 1);
    assert(findById(head, "A1") != nullptr);
    bool updated = updateById(head, "A1", makeC("A1","SatuUbah",200,70,12,120,2.0));
    assert(updated);
    assert(findById(head, "A1")->data.nama == "SatuUbah");
    bool deleted = false;
    head = deleteById(head, "A1", deleted);
    assert(deleted && head == nullptr && countNodes(head) == 0);
    std::cout << "[PASS] single node insert/update/delete\n";
}

static void testManyAndPositions() {
    Node* head = nullptr;
    head = insertBack(head, makeC("A","N1",100,80,10,100,1));
    head = insertBack(head, makeC("B","N2",100,80,10,100,2));
    head = insertBack(head, makeC("C","N3",100,80,10,100,3));
    head = insertBack(head, makeC("D","N4",100,80,10,100,4));
    assert(countNodes(head) == 4);
    // delete middle
    bool del=false; head = deleteById(head, "B", del);
    assert(del && countNodes(head) == 3 && findById(head, "B") == nullptr);
    // delete head
    head = deleteById(head, "A", del);
    assert(del && countNodes(head) == 2 && head != nullptr && head->data.id == "C");
    // delete tail
    head = deleteById(head, "D", del);
    assert(del && countNodes(head) == 1 && head->data.id == "C");
    // delete last remaining
    head = deleteById(head, "C", del);
    assert(del && head == nullptr && countNodes(head) == 0);
    std::cout << "[PASS] many nodes + delete head/middle/tail/all\n";
}

static void testDuplicateAndNotFound() {
    Node* head = nullptr;
    head = insertBack(head, makeC("X1","N1",100,80,10,100,1));
    // duplicate check via idExists
    assert(idExists(head, "X1") == true);
    assert(idExists(head, "X2") == false);
    // not found update/delete
    bool up = updateById(head, "NOPE", makeC("NOPE","N",1,1,1,1,1));
    assert(up == false);
    bool del=false; head = deleteById(head, "NOPE", del);
    assert(del == false);
    assert(countNodes(head) == 1);
    clearList(head);
    std::cout << "[PASS] duplicate detect + not found\n";
}

static void testLoadCsv() {
    LoadResult r = loadCsvToList("data/dataset_synthetic.csv");
    if (!r.error.empty()) {
        std::cerr << "[FAIL] load csv: " << r.error << "\n";
        std::exit(1);
    }
    assert(r.loaded == 30);
    assert(countNodes(r.head) == 30);
    Node* n1 = findById(r.head, "K04-01");
    assert(n1 != nullptr);
    assert(n1->data.status == Status::VALID);
    clearList(r.head);
    assert(r.head == nullptr);
    std::cout << "[PASS] load CSV 30 rows valid\n";
}

static void testBadCsvLine() {
    const std::string path = "/tmp/bad_k04.csv";
    {
        std::ofstream out(path);
        out << "id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed\n";
        out << "K04-01,Titik_1,100,80,10,100,1,VALID,SYNTHETIC,42\n";
        out << "K04-02,Titik_2,abc,80,10,100,1,VALID,SYNTHETIC,42\n"; // bad
    }
    LoadResult r = loadCsvToList(path);
    assert(!r.error.empty());
    assert(r.head == nullptr);
    assert(r.loaded == 0);
    std::cout << "[PASS] bad CSV line reported, no partial load (" << r.error << ")\n";
    std::remove(path.c_str());
}

static void testDuplicateCsv() {
    const std::string path = "/tmp/dup_k04.csv";
    {
        std::ofstream out(path);
        out << "id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed\n";
        out << "K04-01,Titik_1,100,80,10,100,1,VALID,SYNTHETIC,42\n";
        out << "K04-01,Titik_2,100,80,10,100,1,VALID,SYNTHETIC,42\n";
    }
    LoadResult r = loadCsvToList(path);
    assert(!r.error.empty());
    assert(r.head == nullptr);
    std::cout << "[PASS] duplicate ID CSV rejected (" << r.error << ")\n";
    std::remove(path.c_str());
}

int main() {
    std::cout << "== Test Linked List K04 ==\n";
    testEmpty();
    testSingle();
    testManyAndPositions();
    testDuplicateAndNotFound();
    testLoadCsv();
    testBadCsvLine();
    testDuplicateCsv();
    std::cout << "ALL TESTS PASSED\n";
    return 0;
}
