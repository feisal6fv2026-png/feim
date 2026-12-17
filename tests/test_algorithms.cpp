#include "../src/algorithms.h"
#include "../src/utils.h"
#include <iostream>
#include <cassert>
#include <cmath>

static Candidate mk(const std::string& id, const std::string& nama, double vol, double qual, double kont, double keb, double jar) {
    Candidate c; c.id=id; c.nama=nama; c.volumeTersedia=vol; c.indeksKualitas=qual; c.kontinuitas=kont; c.kebutuhan=keb; c.jarak=jar;
    return validateCandidate(c);
}

static void testEmpty() {
    Node* head = nullptr;
    Candidate arr[10];
    int n=0;
    buildRanking(head, arr, n);
    assert(n==0);
    assert(linearSearchById(head, "X")==nullptr);
    std::cout << "[PASS] empty data\n";
}

static void testSingle() {
    Node* head=nullptr;
    head = insertBack(head, mk("A1","Satu",1000,80,12,900,2));
    Candidate arr[10]; int n=0;
    buildRanking(head, arr, n);
    assert(n==1);
    assert(arr[0].id=="A1");
    assert(std::fabs(arr[0].s - 50.0) < 0.01); // max==min -> 50
    clearList(head);
    std::cout << "[PASS] single element (max==min => 50)\n";
}

static void testReverseOrderSort() {
    Node* head=nullptr;
    // designed so S increases by id order A(low) .. E(high)
    head = insertBack(head, mk("A","N1",500,40,5,1000,10));   // worst
    head = insertBack(head, mk("B","N2",1000,60,10,2000,8));
    head = insertBack(head, mk("C","N3",1500,70,15,3000,6));
    head = insertBack(head, mk("D","N4",2000,80,20,4000,4));
    head = insertBack(head, mk("E","N5",2500,90,24,4500,2));  // best
    Candidate arr[10]; int n=0;
    buildRanking(head, arr, n);
    assert(n==5);
    assert(arr[0].id=="E");
    assert(arr[4].id=="A");
    // ensure descending
    for(int i=0;i<n-1;i++) assert(arr[i].s >= arr[i+1].s);
    clearList(head);
    std::cout << "[PASS] reverse-order input sorted desc\n";
}

static void testTieBreak() {
    Node* head=nullptr;
    // two identical records -> tie on S and M1 => ID asc
    head = insertBack(head, mk("K04-07","T7",2000,70,12,2500,5));
    head = insertBack(head, mk("K04-06","T6",2000,70,12,2500,5));
    // a clearly better one
    head = insertBack(head, mk("K04-09","T9",4000,95,24,4500,0.5));
    Candidate arr[10]; int n=0;
    buildRanking(head, arr, n);
    assert(n==3);
    assert(arr[0].id=="K04-09");
    // tie between 06 and 07: same S/M1 -> ID asc
    assert(arr[1].id=="K04-06");
    assert(arr[2].id=="K04-07");
    clearList(head);
    std::cout << "[PASS] tie-break (S desc, M1 desc, ID asc)\n";
}

static void testSearch() {
    Node* head=nullptr;
    head = insertBack(head, mk("K04-01","Titik_1",1000,80,10,900,1));
    head = insertBack(head, mk("K04-02","Titik_2",1100,70,11,1200,2));
    Node* f = linearSearchById(head, "K04-02");
    assert(f!=nullptr && f->data.nama=="Titik_2");
    Node* nf = linearSearchById(head, "K04-99");
    assert(nf==nullptr);
    Node* byName = linearSearchByNama(head, "Titik_1");
    assert(byName!=nullptr && byName->data.id=="K04-01");
    Node* byNameNF = linearSearchByNama(head, "TidakAda");
    assert(byNameNF==nullptr);
    clearList(head);
    std::cout << "[PASS] linear search found/not-found (ID & nama)\n";
}

static void testWithRealCsv() {
    LoadResult r = loadCsvToList("data/dataset_synthetic.csv");
    assert(r.error.empty());
    assert(r.loaded==30);
    Candidate arr[100]; int n=0;
    buildRanking(r.head, arr, n);
    assert(n==30);
    for(int i=0;i<n-1;i++) {
        bool ok = (arr[i].s > arr[i+1].s) ||
                  (arr[i].s == arr[i+1].s && arr[i].m1 > arr[i+1].m1) ||
                  (arr[i].s == arr[i+1].s && arr[i].m1 == arr[i+1].m1 && arr[i].id < arr[i+1].id) ||
                  (arr[i].s == arr[i+1].s && arr[i].m1 == arr[i+1].m1 && arr[i].id == arr[i+1].id);
        assert(ok);
    }
    // search known id
    Node* f = linearSearchById(r.head, "K04-01");
    assert(f!=nullptr);
    assert(linearSearchById(r.head, "K04-99")==nullptr);
    clearList(r.head);
    std::cout << "[PASS] real CSV 30 records sorted + search\n";
}

int main(){
    std::cout<<"== Test Algorithms K04 ==\n";
    testEmpty();
    testSingle();
    testReverseOrderSort();
    testTieBreak();
    testSearch();
    testWithRealCsv();
    std::cout<<"ALL TESTS PASSED\n";
    return 0;
}
